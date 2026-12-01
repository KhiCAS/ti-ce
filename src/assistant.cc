// the assistant (-DASSISTANT, TI: the normal variant): a theme, a command, a form of its
// arguments (an expression edited in the 2D editor, a number, a variable on a line), the command
// made put on the console's edit line (from the HP Prime G2's wizard, kdisplay.cc)
#ifdef ASSISTANT
#include <string.h>
#include <stdlib.h>
#include "calc.h"
#include "console.h"
#include "menuGUI.h"
#include "main.h"
#include "mathinput.h" // last: it maps std to ustl on the calculator

bool mi_edit(char * s,int cap,bool sel); // mathinput_edit.cc
bool mi_edit_key(char * s,int cap,int key);

#ifdef FRANCAIS
#define WZ(fr,en) fr
#else
#define WZ(fr,en) en
#endif

namespace {
  // a field: its type (e: an expression, v: a variable, n: a number or a short text, m: a
  // matrix, b: the steps shown, yes or no), its label, its default value (e: "@..." the last
  // input or ... (n: if it is an integer); m: "#..." the last input if it is a matrix or ...; v: "?..." the variable of
  // the first expression or ...)
  struct wiz_field { char type; const char * lab; const char * def; };
  // a command: its description, its model (@1..@5: the fields; {...}: left out if a field in it
  // is empty), the steps proposed (a field: showsteps(...)), its fields
  struct wiz_cmd { const char * lab; const char * tpl; bool steps; wiz_field f[5]; };
  struct wiz_theme { const char * lab; const wiz_cmd * cmds; int n; };
#define WIZ_E {'e',"expression","@x^2-1"}
#define WIZ_V {'v',"variable","?x"}
#define WIZ_M {'m',WZ("matrice","matrix"),"#[[1,2],[3,4]]"}
#define WIZ_EQ(d) {'e',"equation",d}
#define WIZ_N(l,d) {'n',l,d}
#define WIZ_MIN(l) WIZ_N(l" min","-5")
#define WIZ_MAX(l) WIZ_N(l" max","5")
  const wiz_cmd wiz_algebra[]={
    {WZ("Factoriser","Factor"),"factor(@1)",true,{WIZ_E}},
    {WZ("Factoriser sur C","Factor over C"),"cfactor(@1)",false,{WIZ_E}},
    {WZ("Developper, meme denominateur","Expand, common denominator"),"normal(@1)",false,{WIZ_E}},
    {WZ("Simplifier","Simplify"),"simplify(@1)",false,{WIZ_E}},
    {WZ("Elements simples","Partial fractions"),"partfrac(@1,@2)",false,{{'e',"fraction","@1/(x^2-1)"},WIZ_V}},
    {WZ("Developper (trigonometrie)","Expand (trigonometry)"),"texpand(@1)",false,{{'e',"expression","@sin(3*x)"}}},
    {WZ("Lineariser (trigonometrie)","Linearize (trigonometry)"),"tlin(@1)",false,{{'e',"expression","@sin(x)^3"}}},
    {WZ("Valeur approchee","Approximate value"),"approx(@1)",false,{{'e',"expression","@sqrt(2)"}}},
    {WZ("Forme quadratique en carres","Quadratic form as squares"),"gauss(@1,@2)",false,{{'e',WZ("forme","form"),"x^2+2*x*y+3*y^2"},WIZ_N("variables","[x,y]")}},
  };
  const wiz_cmd wiz_solve[]={
    {WZ("Resoudre une equation","Solve an equation"),"solve(@1,@2)",true,{WIZ_EQ("@x^2=2"),WIZ_V}},
    {WZ("Resoudre dans C","Solve over C"),"csolve(@1,@2)",false,{WIZ_EQ("@x^2=-2"),WIZ_V}},
    {WZ("Resoudre un systeme","Solve a system"),"solve(@1,@2)",true,{{'e',"equations","[x+y=1,x-y=2]"},WIZ_N(WZ("inconnues","unknowns"),"[x,y]")}},
    {WZ("Systeme lineaire","Linear system"),"linsolve(@1,@2)",false,{{'e',"equations","[x+y=1,x-y=2]"},WIZ_N(WZ("inconnues","unknowns"),"[x,y]")}},
    {WZ("Solution approchee","Approximate solution"),"fsolve(@1,@2{=@3})",false,{WIZ_EQ("@cos(x)=x"),WIZ_V,WIZ_N(WZ("valeur initiale","initial value"),"")}},
    {WZ("Inequation","Inequation"),"solve(@1,@2)",false,{{'e',"inequation","@x^2-1>0"},WIZ_V}},
  };
  const wiz_cmd wiz_graph[]={
    {WZ("Graphe de fonction","Graph of a function"),"plot(@1,@2=@3..@4)",false,{{'e',"f(x) =","@x^2-1"},WIZ_V,WIZ_N("min","-5"),WIZ_N("max","5")}},
    {WZ("Courbe parametree","Parametric curve"),"plotparam([@1,@2],@3=@4..@5)",false,{{'e',"x(t) =","cos(3*t)"},{'e',"y(t) =","sin(2*t)"},{'v',"variable","?t"},WIZ_N("min","0"),WIZ_N("max","2*pi")}},
    {WZ("Courbe en polaire","Polar curve"),"plotpolar(@1,@2=@3..@4)",false,{{'e',"r(x) =","1+cos(x)"},WIZ_V,WIZ_N("min","0"),WIZ_N("max","2*pi")}},
    {WZ("Suite recurrente u(n+1)=f(u(n))","Recurrent sequence u(n+1)=f(u(n))"),"plotseq(@1,x=[@2,@3,@4],@5)",false,{{'e',"f(x) =","@cos(x)"},WIZ_N(WZ("terme initial","first term"),"0"),WIZ_N("x min","-1"),WIZ_N("x max","2"),WIZ_N(WZ("nombre de termes","terms"),"10")}},
    {WZ("Champ des tangentes y'=f(t,y)","Slope field y'=f(t,y)"),"plotfield(@1,[t=@2..@3,y=@4..@5])",false,{{'e',"f(t,y) =","t-y"},WIZ_MIN("t"),WIZ_MAX("t"),WIZ_MIN("y"),WIZ_MAX("y")}},
    {WZ("Solution de y'=f(t,y), y(t0)=y0","Solution of y'=f(t,y), y(t0)=y0"),"plotode(@1,[t=@2..@3,y],[@4,@5])",false,{{'e',"f(t,y) =","sin(t*y)"},WIZ_N("t min","-3"),WIZ_N("t max","3"),WIZ_N("t0","0"),WIZ_N("y0","1")}},
    {WZ("Tableau de variations","Table of variations"),"tabvar(@1,@2)",false,{{'e',"f(x) =","@x^3-3*x"},WIZ_V}},
  };
  const wiz_cmd wiz_limit[]={
    {WZ("Limite","Limit"),"limit(@1,@2,@3{,@4})",true,{{'e',"expression","@sin(x)/x"},WIZ_V,WIZ_N(WZ("en","at"),"0"),WIZ_N(WZ("cote (1, -1, vide)","side (1, -1, empty)"),"")}},
    {WZ("Developpement limite","Series expansion"),"taylor(@1,@2=@3,@4)",false,{{'e',"expression","@exp(x)"},WIZ_V,WIZ_N(WZ("en","at"),"0"),WIZ_N(WZ("ordre","order"),"5")}},
    {WZ("Somme","Sum"),"sum(@1,@2,@3,@4)",true,{{'e',WZ("terme general","term"),"@k^2"},{'v',WZ("indice","index"),"?k"},WIZ_N(WZ("de","from"),"1"),WIZ_N(WZ("a","to"),"n")}},
  };
  const wiz_cmd wiz_calculus[]={
    {WZ("Deriver","Derivative"),"diff(@1,@2{,@3})",true,{{'e',"expression","@x*sin(x)"},WIZ_V,WIZ_N(WZ("ordre (vide: 1)","order (empty: 1)"),"")}},
    {WZ("Primitive","Antiderivative"),"integrate(@1,@2)",true,{{'e',"expression","@x*exp(x)"},WIZ_V}},
    {WZ("Integrale","Integral"),"integrate(@1,@2,@3,@4)",true,{{'e',"expression","@x^2"},WIZ_V,WIZ_N(WZ("de","from"),"0"),WIZ_N(WZ("a","to"),"1")}},
    {WZ("Integrale (valeur approchee)","Integral (approximate)"),"approx(integrate(@1,@2,@3,@4))",false,{{'e',"expression","@exp(-x^2)"},WIZ_V,WIZ_N(WZ("de","from"),"0"),WIZ_N(WZ("a","to"),"1")}},
    {WZ("Equation differentielle","Differential equation"),"desolve([@1{,@4}],@2,@3)",true,{{'e',"equation","y''+3*y'+2*y=x"},{'v',"variable","x"},{'v',WZ("fonction","function"),"y"},WIZ_N(WZ("conditions (vide: aucune)","conditions (empty: none)"),"y(0)=1,y'(0)=0")}},
    {WZ("Valeur approchee y(t1), y'=f(t,y)","Approximate y(t1), y'=f(t,y)"),"odesolve(@1,[t,y],[@2,@3],@4)",false,{{'e',"f(t,y) =","sin(t*y)"},WIZ_N("t0","0"),WIZ_N("y(t0)","1"),WIZ_N("t1","2")}},
    {WZ("Transformee de Laplace","Laplace transform"),"laplace(@1,@2,@3)",false,{{'e',"f(t) =","@exp(-t)*sin(t)"},{'v',"variable","?t"},{'v',WZ("variable de Laplace","Laplace variable"),"s"}}},
    {WZ("Transformee de Laplace inverse","Inverse Laplace transform"),"ilaplace(@1,@2,@3)",false,{{'e',"F(s) =","1/(s^2+1)"},{'v',WZ("variable de Laplace","Laplace variable"),"?s"},{'v',"variable","t"}}},
  };
  const wiz_cmd wiz_matrix[]={
    {WZ("Creer une matrice (formule)","Make a matrix (formula)"),"matrix(@1,@2,(j,k)->@3)",false,{WIZ_N(WZ("lignes","rows"),"3"),WIZ_N(WZ("colonnes","columns"),"3"),{'e',WZ("coefficient (j,k)","entry (j,k)"),"j+k"}}},
    {WZ("Determinant","Determinant"),"det(@1)",false,{WIZ_M}},
    {WZ("Inverse","Inverse"),"inv(@1)",false,{WIZ_M}},
    {WZ("Valeurs propres","Eigenvalues"),"egvl(@1)",false,{WIZ_M}},
    {WZ("Vecteurs propres","Eigenvectors"),"egv(@1)",false,{WIZ_M}},
    {WZ("Diagonaliser (P,D)","Diagonalize (P,D)"),"jordan(@1)",false,{WIZ_M}},
    {WZ("Polynome caracteristique","Characteristic polynomial"),"charpoly(@1,@2)",false,{WIZ_M,{'v',"variable","x"}}},
    {WZ("Reduire (Gauss)","Row reduce (Gauss)"),"rref(@1)",true,{WIZ_M}},
    {WZ("Puissance n-ieme","n-th power"),"matpow(@1,@2)",false,{WIZ_M,WIZ_N(WZ("exposant n","exponent n"),"n")}},
    {WZ("Transposee","Transpose"),"tran(@1)",false,{WIZ_M}},
  };
  const wiz_cmd wiz_arith[]={
    {WZ("Facteurs premiers","Prime factors"),"ifactor(@1)",false,{WIZ_N(WZ("entier","integer"),"@360")}},
    {WZ("PGCD","GCD"),"gcd(@1,@2)",true,{WIZ_N("a","@12"),WIZ_N("b","18")}},
    {WZ("PPCM","LCM"),"lcm(@1,@2)",false,{WIZ_N("a","@12"),WIZ_N("b","18")}},
    {WZ("Bezout (u,v,d)","Bezout (u,v,d)"),"iegcd(@1,@2)",true,{WIZ_N("a","@12"),WIZ_N("b","18")}},
    {WZ("Quotient, reste","Quotient, remainder"),"[iquo(@1,@2),irem(@1,@2)]",false,{WIZ_N("a","@100"),WIZ_N("b","7")}},
    {WZ("Puissance modulaire","Modular power"),"powmod(@1,@2,@3)",false,{WIZ_N("a","2"),WIZ_N(WZ("exposant","exponent"),"100"),WIZ_N("modulo","7")}},
    {WZ("Test de primalite","Primality test"),"isprime(@1)",false,{WIZ_N(WZ("entier","integer"),"@97")}},
    {WZ("Restes chinois","Chinese remainders"),"ichinrem([@1,@2],[@3,@4])",false,{WIZ_N("a","2"),WIZ_N("p","3"),WIZ_N("b","3"),WIZ_N("q","5")}},
  };
#define WIZ_P(l,d) {'e',l,d}
  const wiz_cmd wiz_poly[]={
    {WZ("PGCD","GCD"),"gcd(@1,@2)",false,{WIZ_P("A","@x^3-1"),WIZ_P("B","x^2-1")}},
    {"Bezout U*A+V*B=D","egcd(@1,@2,@3)",false,{WIZ_P("A","@x^3-1"),WIZ_P("B","x^2-1"),WIZ_V}},
    {WZ("Quotient euclidien","Euclidean quotient"),"quo(@1,@2,@3)",false,{WIZ_P("A","@x^3+2*x+1"),WIZ_P("B","x^2-1"),WIZ_V}},
    {WZ("Reste euclidien","Euclidean remainder"),"rem(@1,@2,@3)",false,{WIZ_P("A","@x^3+2*x+1"),WIZ_P("B","x^2-1"),WIZ_V}},
    {WZ("Racines","Roots"),"solve(@1=0,@2)",true,{WIZ_P("P","@x^3-2*x+1"),WIZ_V}},
    {WZ("Racines approchees","Approximate roots"),"proot(@1)",false,{WIZ_P("P","@x^3-2*x+1")}},
    {WZ("Interpolation de Lagrange","Lagrange interpolation"),"interp(@1,@2)",false,{{'e',WZ("abscisses","abscissas"),"[1,2,3,4]"},{'e',WZ("ordonnees","ordinates"),"[0,1,3,4]"}}},
    {WZ("Resultant","Resultant"),"resultant(@1,@2,@3)",false,{WIZ_P("A","@x^2-2"),WIZ_P("B","x^2+x-1"),WIZ_V}},
  };
  const wiz_cmd wiz_proba[]={
    {WZ("Coefficient binomial","Binomial coefficient"),"comb(@1,@2)",false,{WIZ_N("n","@10"),WIZ_N("k","3")}},
    {WZ("Loi binomiale P(X=k)","Binomial law P(X=k)"),"binomial(@1,@2,@3)",false,{WIZ_N("n","10"),WIZ_N("k","3"),WIZ_N("p","0.5")}},
    {WZ("Reel aleatoire dans [a,b[","Random real in [a,b["),"rand(@1,@2)",false,{WIZ_N("a","0"),WIZ_N("b","1")}},
    {WZ("Entier aleatoire dans [a,b]","Random integer in [a,b]"),"randint(@1,@2)",false,{WIZ_N("a","1"),WIZ_N("b","6")}},
    {WZ("Matrice aleatoire","Random matrix"),"ranm(@1,@2)",false,{WIZ_N(WZ("lignes","rows"),"3"),WIZ_N(WZ("colonnes","columns"),"3")}},
    {WZ("Regression lineaire","Linear regression"),"linear_regression_plot(@1,@2)",false,{{'e',"X","[1,2,3,4,5]"},{'e',"Y","[2.1,3.9,6.2,7.8,10.1]"}}},
    {WZ("Nuage de points","Scatter plot"),"scatterplot(@1,@2)",false,{{'e',"X","[1,2,3,4,5]"},{'e',"Y","[2.1,3.9,6.2,7.8,10.1]"}}},
  };
#define WIZ_NB(t) int(sizeof(t)/sizeof(wiz_cmd))
  const wiz_theme wiz_themes[]={
    {WZ("Developper, factoriser","Expand, factor"),wiz_algebra,WIZ_NB(wiz_algebra)},
    {WZ("Resoudre","Solve"),wiz_solve,WIZ_NB(wiz_solve)},
    {WZ("Deriver, integrer","Derivatives, integrals"),wiz_calculus,WIZ_NB(wiz_calculus)},
    {WZ("Limites, sommes","Limits, sums"),wiz_limit,WIZ_NB(wiz_limit)},
    {WZ("Graphes","Graphs"),wiz_graph,WIZ_NB(wiz_graph)},
    {WZ("Matrices","Matrices"),wiz_matrix,WIZ_NB(wiz_matrix)},
    {WZ("Arithmetique","Arithmetic"),wiz_arith,WIZ_NB(wiz_arith)},
    {WZ("Polynomes","Polynomials"),wiz_poly,WIZ_NB(wiz_poly)},
    {WZ("Probabilites, stats","Probability, stats"),wiz_proba,WIZ_NB(wiz_proba)},
  };
  const int wiz_nthemes=sizeof(wiz_themes)/sizeof(wiz_theme);

  // a menu of the n items, item init selected; -1: cancelled
  int wiz_select(const char * const * items,int n,const char * title,int init){
    MenuItem mi[n];
    for (int i=0;i<n;++i)
      mi[i].text=(char *) items[i];
    Menu m;
    m.numitems=n;
    m.items=mi;
    m.height=n<11?n+1:12;
    m.scrollbar=1;
    m.scrollout=1;
    m.title=(char *) title;
    if (init>=0 && init<n){
      m.selection=init+1;
      if (init+1>=m.height)
        m.scroll=init+2-m.height;
    }
    const int r=doMenu(&m);
    if (r!=MENU_RETURN_SELECTION && r!=KEY_CTRL_EXE)
      return -1;
    return m.selection-1;
  }

  bool wiz_alnum(char c){ return (c>='a' && c<='z') || (c>='A' && c<='Z') || (c>='0' && c<='9') || c=='_'; }

  // the last input of the history; an input of a command of the assistant: its first argument
  std::string wiz_last_input(){
    std::string u;
    for (int i=Last_Line-1;i>=0 && u.empty();--i){
      if (Line[i].type!=LINE_TYPE_INPUT || !Line[i].str)
        continue;
      if (char * t=console_line_text((const char *)Line[i].str)){
        u=t;
        free(t);
      }
    }
    for (int pass=0;pass<2;++pass){ // (showsteps(diff(...)): 2 levels)
      size_t p=0;
      while (p<u.size() && wiz_alnum(u[p]))
        ++p;
      if (!p || p>=u.size() || u[p]!='(')
        break;
      const std::string name=u.substr(0,p);
      bool known=name=="showsteps";
      for (int t=0;!known && t<wiz_nthemes;++t){
        for (int c=0;!known && c<wiz_themes[t].n;++c){
          const char * tpl=wiz_themes[t].cmds[c].tpl;
          known=strncmp(tpl,name.c_str(),name.size())==0 && tpl[name.size()]=='(';
        }
      }
      if (!known)
        break;
      int depth=0;
      size_t q=p+1;
      for (;q<u.size();++q){ // the first argument: up to a comma or ) at the top
        const char c=u[q];
        if (c=='(' || c=='[' || c=='{') ++depth;
        else if (c==')' || c==']' || c=='}'){
          if (!depth) break;
          --depth;
        }
        else if (c==',' && !depth) break;
      }
      u=u.substr(p+1,q-p-1);
    }
    while (!u.empty() && (u[u.size()-1]==' ' || u[u.size()-1]==';'))
      u.erase(u.size()-1);
    {
      const size_t k=u.find(":="); // (P:=x^2+1: the value)
      if (k!=std::string::npos && k>0 && u.find_first_of("([")>k) u=u.substr(k+2,u.size()-k-2); // (uSTL: substr(o) with o>0 wraps on the eZ80, a length given)
    }
    return u;
  }

  // the variable of expression s (a name not followed by "("): x, t, y, z, n, u, k or the first one
  std::string wiz_var(const std::string & s){
    static const char * const pref[]={"x","t","y","z","n","u","k",0};
    std::string best;
    int br=100;
    for (size_t i=0;i<s.size();){
      if (!wiz_alnum(s[i]) || (s[i]>='0' && s[i]<='9')){
        // (a number: its digits, its exponent letter e)
        if (s[i]>='0' && s[i]<='9'){
          while (i<s.size() && (wiz_alnum(s[i]) || s[i]=='.')) ++i;
        }
        else
          ++i;
        continue;
      }
      size_t j=i;
      while (j<s.size() && wiz_alnum(s[j])) ++j;
      const std::string n=s.substr(i,j-i);
      i=j;
      if ((j<s.size() && s[j]=='(') || n=="pi" || n=="e" || n=="i" || n=="inf" || n=="infinity")
        continue;
      int r=50;
      for (int k=0;pref[k];++k)
        if (n==pref[k]) r=k;
      if (r<br){ br=r; best=n; }
    }
    return best;
  }

  // the command of model tpl with values v (@1..@9; {...} left out if a field in it is empty)
  std::string wiz_make(const char * tpl,const std::string * v,int n){
    std::string r,grp;
    bool in=false,ok=true;
    for (const char * p=tpl;*p;++p){
      if (*p=='{'){ in=true; ok=true; grp.clear(); continue; }
      if (*p=='}'){ in=false; if (ok) r+=grp; continue; }
      std::string add(1,*p);
      if (*p=='@' && p[1]>='1' && p[1]<='9'){
        const int k=p[1]-'1';
        ++p;
        add=k<n?v[k]:"";
        if (add.empty()) ok=false;
      }
      if (in) grp+=add; else r+=add;
    }
    return r;
  }

  // field i of model tpl optional: its @i+1 in a group {...} (or not in the model)
  bool wiz_optional(const char * tpl,int i){
    bool in=false;
    for (const char * p=tpl;*p;++p){
      if (*p=='{') in=true;
      else if (*p=='}') in=false;
      else if (*p=='@' && p[1]=='1'+i) return in;
    }
    return true;
  }

  // value s of a field of type t: brackets balanced, a name for a variable (n, v: may be empty)
  bool wiz_check(char t,const std::string & s){
    if (s.empty())
      return t=='n' || t=='v';
    const char * msg=0;
    if (t=='v'){
      bool ok=!(s[0]>='0' && s[0]<='9');
      for (size_t i=0;i<s.size();++i)
        ok=ok && wiz_alnum(s[i]);
      if (!ok) msg=WZ("Un nom de variable est attendu","A variable name is expected");
    }
    else {
      int d=0;
      for (size_t i=0;i<s.size() && d>=0;++i){
        const char c=s[i];
        if (c=='(' || c=='[' || c=='{') ++d;
        if (c==')' || c==']' || c=='}') --d;
      }
      if (d) msg=WZ("Parentheses non equilibrees","Unbalanced brackets");
    }
    if (!msg)
      return true;
    confirm(msg,s.size()>30?(s.substr(0,27)+"...").c_str():s.c_str());
    return false;
  }

  // s drawn in at most w px from x, at y on the screen (... at the end)
  void wiz_text(int x,int y,const std::string & s,int w,int fg,int bg){
    std::string t=s;
    bool cut=false;
    while (t.size()>1 && os_draw_string_medium(0,0,fg,bg,(cut?t+"...":t).c_str(),1)>w){
      t.erase(t.size()-1);
      cut=true;
    }
    os_draw_string_medium(x,y-STATUS_AREA_PX,fg,bg,(cut?t+"...":t).c_str(),0); // (its y: below the status area)
  }

  const int wiz_top=STATUS_AREA_PX+22,wiz_rowh=18; // the first field, a field's height

  // the form: its title, its fields (label, value), the command made (row n)
  void wiz_draw(const wiz_cmd & C,const wiz_field * F,const std::string * v,int n,int sel,const std::string & cmd){
    drawRectangle(0,STATUS_AREA_PX,LCD_WIDTH_PX,LCD_HEIGHT_PX-STATUS_AREA_PX,SDK_WHITE);
    wiz_text(4,STATUS_AREA_PX+2,C.lab,LCD_WIDTH_PX-8,COLOR_BLUE,SDK_WHITE);
    int vx=0;
    for (int i=0;i<n;++i){
      const int w=os_draw_string_medium(0,0,SDK_BLACK,SDK_WHITE,F[i].lab,1);
      if (w>vx) vx=w;
    }
    vx=vx+12<LCD_WIDTH_PX/2?vx+12:LCD_WIDTH_PX/2;
    for (int i=0;i<n;++i){
      const int y=wiz_top+i*wiz_rowh,bg=i==sel?COLOR_SELECTED:SDK_WHITE;
      drawRectangle(0,y,LCD_WIDTH_PX,wiz_rowh,bg);
      wiz_text(4,y+1,F[i].lab,vx-8,SDK_BLACK,bg);
      std::string val=v[i];
      if (F[i].type=='b')
        val=val.empty()?WZ("non","no"):WZ("oui","yes");
      wiz_text(vx,y+1,val,LCD_WIDTH_PX-vx-4,COLOR_BROWN,bg);
    }
    // the command made, on at most 3 lines
    int y=wiz_top+n*wiz_rowh+6;
    const int bg=sel==n?COLOR_SELECTED:SDK_WHITE;
    drawRectangle(0,y-4,LCD_WIDTH_PX,1,SDK_BLACK);
    const std::string r="> "+cmd;
    size_t a=0;
    for (int l=0;l<3 && a<r.size();++l,y+=wiz_rowh){
      size_t k=r.size()-a; // the chars of this line
      if (l<2)
        while (k>1 && os_draw_string_medium(0,0,SDK_BLACK,bg,std::string(r.c_str()+a,k).c_str(),1)>LCD_WIDTH_PX-8) --k;
      drawRectangle(0,y,LCD_WIDTH_PX,wiz_rowh,bg);
      wiz_text(4,y+1,std::string(r.c_str()+a,k),LCD_WIDTH_PX-8,SDK_BLACK,bg);
      a+=k;
    }
    Printmini(0,C58,WZ("  OK  | enter: modifier, suppr: effacer | annul ","  OK  | enter: edit, del: clear | clear: back "),4);
  }

  // the form of command C; 1: cmd made, 0: cancelled
  int wiz_form(const wiz_cmd & C,std::string & cmd,const std::string & last){
    wiz_field F[6];
    int n=0;
    for (;n<5 && C.f[n].type;++n)
      F[n]=C.f[n];
    if (C.steps){
      F[n].type='b';
      F[n].lab=WZ("etapes","steps");
      F[n].def="";
      ++n;
    }
    std::string v[6];
    bool auto_var[6];
    int first_e=-1;
    const bool last_matrix=last.size()>2 && last[0]=='[' && last[1]=='[';
    bool last_int=!last.empty();
    for (size_t i=0;i<last.size();++i)
      last_int=last_int && last[i]>='0' && last[i]<='9';
    for (int i=0;i<n;++i){
      const char * d=F[i].def;
      auto_var[i]=false;
      if (F[i].type=='e' && first_e<0) first_e=i;
      if (d[0]=='@') v[i]=last.empty() || last_matrix || (F[i].type=='n' && !last_int)?std::string(d+1):last; // (a number: an integer)
      else if (d[0]=='#') v[i]=last_matrix?last:std::string(d+1);
      else if (d[0]=='?'){ v[i]=d+1; auto_var[i]=true; }
      else v[i]=d;
    }
    // the variables not chosen: those of the first expression
#define WIZ_UPDATE_VARS() \
    if (first_e>=0){ \
      const std::string x=wiz_var(v[first_e]); \
      for (int i=0;i<n;++i) \
        if (auto_var[i] && !x.empty()) v[i]=x; \
    }
    WIZ_UPDATE_VARS();
    int sel=0;
    for (;;){
      cmd=wiz_make(C.tpl,v,C.steps?n-1:n);
      if (C.steps && !v[n-1].empty()) cmd="showsteps("+cmd+")";
      wiz_draw(C,F,v,n,sel,cmd);
      int key;
      ck_getkey(&key);
      if (key==KEY_CTRL_EXIT || key==KEY_CTRL_F5 || key==KEY_CTRL_QUIT)
        return 0;
      if (key==KEY_CTRL_F1 || (sel==n && key==KEY_CTRL_EXE))
        return 1;
      if (key==KEY_CTRL_UP){ sel=(sel+n)%(n+1); continue; }
      if (key==KEY_CTRL_DOWN){ sel=(sel+1)%(n+1); continue; }
      if (sel==n)
        continue;
      const char t=F[sel].type;
      if (key==KEY_CTRL_AC){ v[sel].clear(); continue; }
      if (key==KEY_CTRL_DEL){ // the field cleared; a field required: edited
        v[sel].clear();
        if (t=='b' || wiz_optional(C.tpl,sel)) continue;
        key=KEY_CTRL_EXE;
      }
      if (t=='b'){ // yes/no: switched
        if (key==KEY_CTRL_EXE || key==KEY_CTRL_LEFT || key==KEY_CTRL_RIGHT)
          v[sel]=v[sel].empty()?"1":"";
        continue;
      }
      std::string s;
      bool edited=false;
      if (key==KEY_CTRL_VARS){ // a variable: its name in the field
        const char * w=select_var();
        if (!w || !w[0] || !wiz_alnum(w[0]) || w[strlen(w)-1]=='(' || w[strlen(w)-1]==' ')
          continue; // (purge, assume, restart, cancelled)
        s=w;
        edited=true;
      }
      else {
        int first=0; // a key typed: a new value starting with it
        if (key!=KEY_CTRL_EXE){
          if (key==KEY_CTRL_LEFT || key==KEY_CTRL_RIGHT || (key>=KEY_CTRL_F1 && key<=KEY_CTRL_F6))
            continue;
          if (!(key>=32 && key<127) && !keytostring(key,0,false))
            continue;
          first=key;
        }
        if (t=='e' || t=='m'){ // an expression, a matrix: in the 2D editor
          const int cap=1024;
          char * buf=(char *)malloc(cap);
          if (!buf) continue;
          strncpy(buf,first?"":v[sel].c_str(),cap-1);
          buf[cap-1]=0;
          edited=first?mi_edit_key(buf,cap,first):mi_edit(buf,cap,false);
          s=buf;
          free(buf);
        }
        else { // a number, a variable: on a line
          if (first){
            if (first>=32 && first<127)
              s=std::string(1,char(first));
            else if (const char * a=keytostring(first,0,false))
              s=a;
          }
          else
            s=v[sel];
          edited=inputline(F[sel].lab,"",s,false)==KEY_CTRL_EXE;
        }
      }
      if (!edited || !wiz_check(t,s))
        continue;
      v[sel]=s;
      if (t=='v') auto_var[sel]=false; // (chosen)
      if (sel==first_e) WIZ_UPDATE_VARS();
      if (sel+1<n) ++sel; // the next field
    }
  }
}

// the assistant: a theme, a command, its form (the fields of an expression: prefill, else the last
// input); the command made in buf (cap chars); 1: a command made, 0: cancelled
int wizard_command(char * buf,int cap,const char * prefill){
  static int theme=0,cmd=0; // (the last ones chosen: selected again)
  std::string last=prefill?std::string(prefill):wiz_last_input(); // (prefill: the command line, DOWN on it)
  if (prefill){
    const size_t k=last.find(":="); // (P:=x^2+1: the value)
    if (k!=std::string::npos && k>0 && last.find_first_of("([")>k) last=last.substr(k+2,last.size()-k-2);
    while (!last.empty() && last[0]==' ') last=last.substr(1,last.size()-1);
  }
  const char * themes[wiz_nthemes];
  for (int i=0;i<wiz_nthemes;++i)
    themes[i]=wiz_themes[i].lab;
  int r=0;
  for (;;){
    drawRectangle(0,STATUS_AREA_PX,LCD_WIDTH_PX,C58,SDK_WHITE); // (a menu left: not left drawn, above the legend)
    const int t=wiz_select(themes,wiz_nthemes,"Assistant",theme);
    if (t<0)
      break;
    if (t!=theme) cmd=0;
    theme=t;
    const wiz_theme & T=wiz_themes[t];
    const char * items[T.n];
    for (int i=0;i<T.n;++i)
      items[i]=T.cmds[i].lab;
    drawRectangle(0,STATUS_AREA_PX,LCD_WIDTH_PX,C58,SDK_WHITE);
    const int c=wiz_select(items,T.n,T.lab,cmd);
    if (c<0)
      continue; // back to the themes
    cmd=c;
    std::string s;
    if (wiz_form(T.cmds[c],s,last) && int(s.size())<cap){
      strcpy(buf,s.c_str());
      r=1;
      break;
    }
  }
  set_xcas_status();
  return r;
}

// the assistant from the console (DOWN on the empty edit line; on the edit line after a number,
// a variable: prefill, that line, the value of its expression, replaced by the command): the
// command made on the edit line; 1: a command made
int console_wizard(const char * prefill){
  char buf[512];
  const int r=wizard_command(buf,sizeof(buf),prefill);
  if (r){
    if (prefill)
      Console_Clear_EditLine();
    Console_Input((const Char *)buf);
  }
  Console_Disp(1);
  return r;
}
#endif
