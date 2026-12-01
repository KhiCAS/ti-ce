// showsteps(problem): the steps of a derivative, an integral, a limit, a sum, an equation... as a
// textbook writes them (FlowCE's steps.cc, by tommyb3ll, GPL 3), shown on their own screen (mi_steps_view), then the
// answer. The problem is not evaluated before (quoted argument).
// KhiCAS: the gen members and one-argument symb_* that steps.cc uses, and French step titles.
#ifdef WITH_STEPS // (TI: the normal variant)
#include "giac/giacPCH.h"
extern "C" { volatile unsigned char focus_phase; } // (FlowCE's focus.cc: a timing probe the steps set)
// FlowCE's answer.cc helpers used by the steps: the identity here (the order of a sum's terms, a
// limit simplified first: cosmetic)
giac::gen positive_first(const giac::gen & g){ return g; }
giac::gen limit_simp(const giac::gen & g){ return g; }

// showsteps (KhiCAS): the titles of the steps of FlowCE (steps.cc) in French, by their English text
#ifdef FRANCAIS
#include <string.h>
static const char * const steps_fr[][2]={
  {"(1) s in terms of t","(1) s en fonction de t"},
  {"(2) t in terms of s","(2) t en fonction de s"},
  {"(3) Replace t with t(s)","(3) Remplacer t par t(s)"},
  {"1 to the infinity","1 puissance infini"},
  {"A fraction for each factor","Une fraction par facteur"},
  {"A geometric sequence with r > 1","Une suite geometrique avec r > 1"},
  {"A geometric sequence with |r| < 1","Une suite geometrique avec |r| < 1"},
  {"A geometric series","Une serie geometrique"},
  {"A known series at a number","Une serie connue en un nombre"},
  {"A log of a number <= 0: not a solution","Le log d'un nombre <= 0 : pas une solution"},
  {"A log of a product: ln(a*b) = ln(a)+ln(b)","Log d'un produit : ln(a*b) = ln(a)+ln(b)"},
  {"A perfect square","Un carre parfait"},
  {"A point of one is on the other: same line","Un point de l'une est sur l'autre : meme droite"},
  {"A power of a positive base is never <= 0: no solution","Une puissance d'une base positive n'est jamais <= 0 : pas de solution"},
  {"A quadratic in the power: substitute","Du second degre en la puissance : changement de variable"},
  {"A rational root: divide by its factor","Une racine rationnelle : diviser par son facteur"},
  {"A square is never negative: no real solution","Un carre n'est jamais negatif : pas de solution reelle"},
  {"A sum of geometric series: each one apart","Une somme de series geometriques : chacune a part"},
  {"Add it and subtract it","L'ajouter et le retrancher"},
  {"Add the equations","Additionner les equations"},
  {"Add the fractions: a common denominator","Additionner les fractions : un denominateur commun"},
  {"Add the polynomials","Additionner les polynomes"},
  {"Add their values","Additionner leurs valeurs"},
  {"Add to both sides","Ajouter aux deux membres"},
  {"All solutions: add n periods (n an integer)","Toutes les solutions : ajouter n periodes (n entier)"},
  {"Alternating series test: the size decreases to 0","Critere des series alternees : la valeur absolue decroit vers 0"},
  {"Always true: every number is a solution","Toujours vrai : tout nombre est solution"},
  {"Always true: infinitely many (the same line)","Toujours vrai : une infinite (la meme droite)"},
  {"Always true: infinitely many solutions","Toujours vrai : une infinite de solutions"},
  {"An absolute value is never negative","Une valeur absolue n'est jamais negative"},
  {"An excluded value: not a solution","Une valeur interdite : pas une solution"},
  {"Angle between the vectors","Angle entre les vecteurs"},
  {"Arc length","Longueur d'arc"},
  {"Arc length of a parametric curve","Longueur d'un arc parametre"},
  {"Arcsine formula","Primitive en arcsin"},
  {"Arctangent formula","Primitive en arctan"},
  {"Area between curves","Aire entre deux courbes"},
  {"Average value","Valeur moyenne"},
  {"Back to x","Retour a x"},
  {"Back to x with a right triangle","Retour a x par un triangle rectangle"},
  {"Bottom row: the quotient, then the remainder","Derniere ligne : le quotient, puis le reste"},
  {"Bring down the first coefficient","Abaisser le premier coefficient"},
  {"Cancel each pair","Simplifier chaque paire"},
  {"Cancel the common factors","Simplifier les facteurs communs"},
  {"Chain rule","Derivee d'une composee"},
  {"Chain rule: each y term's derivative times dy/dx","Derivee d'une composee : chaque terme en y derive, fois dy/dx"},
  {"Check in the equation: both sides agree","Verification dans l'equation : les deux membres sont egaux"},
  {"Check that N is orthogonal to v: N\xc2\xb7v = 0","Verifier que N est orthogonal a v : N.v = 0"},
  {"Check the other coordinates","Verifier les autres coordonnees"},
  {"Check the other coordinates: not the point","Verifier les autres coordonnees : pas le point"},
  {"Check: divisor times quotient, plus remainder","Verification : diviseur fois quotient, plus le reste"},
  {"Check: every log's argument is positive","Verification : l'argument de chaque log est positif"},
  {"Check: multiply the factors","Verification : multiplier les facteurs"},
  {"Check: not an excluded value","Verification : pas une valeur interdite"},
  {"Check: the sides differ, extraneous","Verification : les membres different, solution parasite"},
  {"Clear the fractions: multiply by the LCD","Supprimer les fractions : multiplier par le denominateur commun"},
  {"Combine the numbers","Regrouper les nombres"},
  {"Complete the square","Forme canonique"},
  {"Complete the square in","Forme canonique en"},
  {"Complex solutions","Solutions complexes"},
  {"Component by component","Composante par composante"},
  {"Compute","Calcul"},
  {"Constant multiple","Facteur constant"},
  {"Converges for every x","Converge pour tout x"},
  {"Converges when |r| < 1","Converge si |r| < 1"},
  {"Cross product: the determinant along i, j, k","Produit vectoriel : le determinant selon i, j, k"},
  {"Definition of convergence","Definition de la convergence"},
  {"Derivatives","Derivees"},
  {"Difference of cubes","Difference de deux cubes"},
  {"Difference of squares","Difference de deux carres"},
  {"Differentiate both sides: y is a function of x","Deriver les deux membres : y est une fonction de x"},
  {"Differentiate term by term","Deriver terme a terme"},
  {"Direct substitution","Remplacement direct"},
  {"Direction vectors: the numbers times t","Vecteurs directeurs : les coefficients de t"},
  {"Disk method","Methode des disques"},
  {"Distribute","Developper"},
  {"Distribute and combine like terms","Developper et regrouper les termes semblables"},
  {"Divergence test: the terms do not go to 0","Divergence grossiere : le terme general ne tend pas vers 0"},
  {"Divide all three parts","Diviser les trois membres"},
  {"Divide both sides","Diviser les deux membres"},
  {"Divide both sides by cos: sin/cos is tan","Diviser les deux membres par cos : sin/cos = tan"},
  {"Divide by a negative: the sign flips","Diviser par un nombre negatif : le sens change"},
  {"Divide by a negative: the signs flip","Diviser par un nombre negatif : les sens changent"},
  {"Divide by the highest power","Diviser par la plus haute puissance"},
  {"Divide the leading terms","Diviser les termes de plus haut degre"},
  {"Divide the quotient by the x coefficient","Diviser le quotient par le coefficient de x"},
  {"Divide to get 1 on the right","Diviser pour avoir 1 a droite"},
  {"Dividing by a term: times its reciprocal","Diviser par un terme : multiplier par son inverse"},
  {"Does not factor further","Ne se factorise pas davantage"},
  {"Dot product: multiply matching parts, add","Produit scalaire : multiplier les composantes, additionner"},
  {"Each term from the one before","Chaque terme a partir du precedent"},
  {"Each term's limit","La limite de chaque terme"},
  {"Euler's value of the p-series","La valeur d'Euler de la serie de Riemann"},
  {"Evaluate from a to b","Evaluer entre a et b"},
  {"Evaluate r'(t) at that time","Calculer r'(t) a cet instant"},
  {"Every candidate is extraneous: no solution","Tous les candidats sont parasites : pas de solution"},
  {"Every number but where the inside is 0","Tous les nombres sauf la ou l'interieur s'annule"},
  {"Every number works","Tout nombre convient"},
  {"Excluded values: no denominator can be 0","Valeurs interdites : aucun denominateur ne peut s'annuler"},
  {"Expand","Developper"},
  {"Exponential form: log_b(u) = c means u = b^c","Forme exponentielle : log_b(u) = c signifie u = b^c"},
  {"Exponential rule","Derivee d'une exponentielle"},
  {"Factor","Factoriser"},
  {"Factor a out of the x terms","Mettre a en facteur dans les termes en x"},
  {"Factor and cancel","Factoriser et simplifier"},
  {"Factor by grouping","Factoriser par regroupement"},
  {"Factor out dy/dx","Mettre dy/dx en facteur"},
  {"Factor out the fastest term","Mettre en facteur le terme preponderant"},
  {"Factor out the greatest common factor","Mettre en facteur le plus grand facteur commun"},
  {"Factor out x","Mettre x en facteur"},
  {"Factor the denominator","Factoriser le denominateur"},
  {"Factor the top and the bottom","Factoriser le numerateur et le denominateur"},
  {"Find t and T from two, check the third","Trouver t et T avec deux, verifier la troisieme"},
  {"First case","Premier cas"},
  {"For every t: the constant from one t, then checked","Pour tout t : la constante avec un t, puis verifiee"},
  {"For this term","Pour ce terme"},
  {"Fundamental theorem of calculus","Theoreme fondamental de l'analyse"},
  {"Geometric series with |r| < 1","Serie geometrique de raison |r| < 1"},
  {"Geometric series with |r| >= 1: diverges","Serie geometrique de raison |r| >= 1 : diverge"},
  {"Group the like factors","Regrouper les facteurs semblables"},
  {"Group the x terms","Regrouper les termes en x"},
  {"Growth rates, the slowest first","Croissances comparees, la plus lente d'abord"},
  {"Half the x coefficient, squared","La moitie du coefficient de x, au carre"},
  {"Identify a, b and c","Identifier a, b et c"},
  {"Improper integral: a limit","Integrale impropre : une limite"},
  {"Indeterminate form","Forme indeterminee"},
  {"Infinite unless x is the center","Infinie sauf si x est le centre"},
  {"Integral of 1/x","Primitive de 1/x"},
  {"Integral of a constant","Primitive d'une constante"},
  {"Integral test: same behavior as the integral","Comparaison serie-integrale : meme nature que l'integrale"},
  {"Integrate each component, a constant each","Integrer chaque composante, une constante chacune"},
  {"Integrate term by term","Integrer terme a terme"},
  {"Integration by parts","Integration par parties"},
  {"Intersection (not at the same time: t and T)","Intersection (pas au meme instant : t et T)"},
  {"Isolate the square","Isoler le carre"},
  {"Its coefficient","Son coefficient"},
  {"Its limit","Sa limite"},
  {"Keep where it is negative","Garder la ou c'est negatif"},
  {"Keep where it is negative or 0","Garder la ou c'est negatif ou nul"},
  {"Keep where it is positive","Garder la ou c'est positif"},
  {"Keep where it is positive or 0","Garder la ou c'est positif ou nul"},
  {"Known derivative","Derivee usuelle"},
  {"Known integral","Primitive usuelle"},
  {"Known series","Serie connue"},
  {"Known series, written out","Serie connue, developpee"},
  {"L'Hopital's rule","Regle de L'Hopital"},
  {"Less than k: between -k and k","Inferieur a k : entre -k et k"},
  {"Less the terms before the series starts","Moins les termes avant le debut de la serie"},
  {"Let g be the other factor: its polynomial first","Soit g l'autre facteur : son polynome d'abord"},
  {"Limit 0 for every x: converges for all x","Limite 0 pour tout x : converge pour tout x"},
  {"Limit comparison with the p-series","Comparaison avec une serie de Riemann"},
  {"Limit comparison: 0, and the p-series converges","Comparaison par la limite : 0, et la serie de Riemann converge"},
  {"Limit comparison: infinity, the p-series diverges","Comparaison par la limite : infini, la serie de Riemann diverge"},
  {"Limit laws","Operations sur les limites"},
  {"Limit of a continuous function","Limite d'une fonction continue"},
  {"Limits: the times at the endpoints","Bornes : les instants aux extremites"},
  {"Log of a quotient","Log d'un quotient"},
  {"Logarithm formula","Primitive en logarithme"},
  {"Long division","Division euclidienne"},
  {"Magnitude: square root of the sum of squares","Norme : racine carree de la somme des carres"},
  {"Match the coefficients of each power of x","Identifier les coefficients de chaque puissance de x"},
  {"More than k: below -k or above k","Superieur a k : en dessous de -k ou au-dessus de k"},
  {"Move every term to one side","Tout passer dans un membre"},
  {"Move the logs to one side","Passer les logs dans un membre"},
  {"Multiply back and subtract","Multiplier et soustraire"},
  {"Multiply both sides by the LCD","Multiplier les deux membres par le denominateur commun"},
  {"Multiply both sides by the common denominator","Multiplier les deux membres par le denominateur commun"},
  {"Multiply both sides by the denominator","Multiplier les deux membres par le denominateur"},
  {"Multiply by c, add down the column","Multiplier par c, ajouter dans la colonne"},
  {"Multiply by the conjugate","Multiplier par la quantite conjuguee"},
  {"Multiply each component by the number","Multiplier chaque composante par le nombre"},
  {"Multiply each term","Multiplier chaque terme"},
  {"Multiply so that a variable drops out","Multiplier pour eliminer une inconnue"},
  {"Multiply the series, up to that degree","Multiplier les series, jusqu'a ce degre"},
  {"N = u - P: the part of u orthogonal to v","N = u - P : la partie de u orthogonale a v"},
  {"Never true: no solution","Jamais vrai : pas de solution"},
  {"Never true: no solution (the lines are parallel)","Jamais vrai : pas de solution (droites paralleles)"},
  {"No elementary antiderivative: the decimal value","Pas de primitive elementaire : la valeur approchee"},
  {"No interval works: no solution","Aucun intervalle ne convient : pas de solution"},
  {"No real roots: does not factor","Pas de racine reelle : ne se factorise pas"},
  {"No real solution from this factor","Pas de solution reelle pour ce facteur"},
  {"No solution: they do not meet","Pas de solution : pas d'intersection"},
  {"No term with that power: coefficient 0","Pas de terme de cette puissance : coefficient 0"},
  {"No time t: the point is not on the curve","Pas d'instant t : le point n'est pas sur la courbe"},
  {"No whole numbers: roots by the formula","Pas de racines entieres : racines par la formule"},
  {"Not a limit: the surface has no points past it","Pas une limite : la surface n'a pas de point au-dela"},
  {"Not defined","Non defini"},
  {"Not on the other: parallel, different lines","Pas sur l'autre : droites paralleles distinctes"},
  {"Not parallel, they do not meet: skew","Pas paralleles, ne se coupent pas : non coplanaires"},
  {"Not scalar multiples: not parallel","Non colineaires : pas paralleles"},
  {"Not true for every t: no such constant","Pas vrai pour tout t : pas de telle constante"},
  {"On an axis of the unit circle","Sur un axe du cercle trigonometrique"},
  {"One fraction","Une seule fraction"},
  {"Only 0 has absolute value 0","Seul 0 a une valeur absolue nulle"},
  {"Only the first term is not 0","Seul le premier terme est non nul"},
  {"Only this part of it is traced","Seule cette partie est parcourue"},
  {"Oscillates between -1 and 1: no limit","Oscille entre -1 et 1 : pas de limite"},
  {"Partial fractions","Decomposition en elements simples"},
  {"Partial sum","Somme partielle"},
  {"Partial sum: the middle terms cancel","Somme partielle : les termes intermediaires s'eliminent"},
  {"Perfect square trinomial","Identite remarquable"},
  {"Pick values: an example","Choisir des valeurs : un exemple"},
  {"Power rule","Derivee d'une puissance"},
  {"Power rule of logs","Log d'une puissance"},
  {"Product rule","Derivee d'un produit"},
  {"Product rule of logs","Log d'un produit"},
  {"Put in a root of the denominator","Remplacer par une racine du denominateur"},
  {"Put it back","Remplacer"},
  {"Put it in the equation","Le remplacer dans l'equation"},
  {"Put it into an equation","Reporter dans une equation"},
  {"Put the center in","Remplacer par le centre"},
  {"Put the curve into the equation","Remplacer la courbe dans l'equation"},
  {"Put the number in for x","Remplacer x par le nombre"},
  {"Put the series together","Rassembler les series"},
  {"Put the values in","Remplacer par les valeurs"},
  {"Pythagorean identity","cos^2+sin^2=1"},
  {"Quadratic form: substitute u","Forme du second degre : poser u"},
  {"Quadratic formula","Formule des racines du trinome"},
  {"Quotient rule","Derivee d'un quotient"},
  {"Quotient rule of logs","Log d'un quotient"},
  {"Radius of convergence: 0","Rayon de convergence : 0"},
  {"Radius of convergence: infinite","Rayon de convergence : infini"},
  {"Ratio above 1: the terms grow without bound","Rapport > 1 : les termes croissent sans limite"},
  {"Ratio below 1: the terms go to 0","Rapport < 1 : les termes tendent vers 0"},
  {"Ratio of consecutive terms","Rapport de deux termes consecutifs"},
  {"Ratio test: L < 1, the series converges","Critere de d'Alembert : L < 1, la serie converge"},
  {"Ratio test: L > 1, the series diverges","Critere de d'Alembert : L > 1, la serie diverge"},
  {"Ratio test: above 1, the series diverges","Critere de d'Alembert : > 1, la serie diverge"},
  {"Ratio test: below 1, the series converges","Regle de d'Alembert : inferieur a 1, la serie converge"},
  {"Ratio test: converges where the limit is below 1","Critere de d'Alembert : converge la ou la limite est < 1"},
  {"Ratio test: the next term, the index + 1 put in","Critere de d'Alembert : le terme suivant, l'indice + 1"},
  {"Rearrange the terms","Reordonner les termes"},
  {"Replace x by the inside","Remplacer x par l'interieur"},
  {"Root test: below 1, the series converges","Regle de Cauchy : inferieur a 1, la serie converge"},
  {"Rules of exponents: the form","Regles des puissances : la forme"},
  {"SOAP: Same, Opposite, Always Positive","Signes : meme, oppose, toujours positif"},
  {"Same base: the arguments are equal","Meme base : les arguments sont egaux"},
  {"Same base: the exponents are equal","Meme base : les exposants sont egaux"},
  {"Scalar multiples: the lines are parallel","Colineaires : les droites sont paralleles"},
  {"Scalar projection","Projection scalaire"},
  {"Second case","Second cas"},
  {"Set one variable equal to t","Poser une variable egale a t"},
  {"Set the components equal","Egaler les composantes"},
  {"Shell method","Methode des tubes"},
  {"Sign on that side","Signe de ce cote"},
  {"Sign on the interval","Signe sur l'intervalle"},
  {"Simplify","Simplifier"},
  {"Simplify each term: the rules of exponents","Simplifier chaque terme : regles des puissances"},
  {"Simplify the term first","Simplifier d'abord le terme"},
  {"So","Donc"},
  {"Solve","Resoudre"},
  {"Solve each","Resoudre chacune"},
  {"Solve for the other","Resoudre en l'autre"},
  {"Solve for the unknowns","Resoudre en les inconnues"},
  {"Solve for x","Resoudre en x"},
  {"Solve those together","Resoudre ensemble"},
  {"Split the middle term (ac method)","Scinder le terme du milieu (methode ac)"},
  {"Split the numerator","Scinder le numerateur"},
  {"Split where the inside changes sign","Decouper la ou l'interieur change de signe"},
  {"Square both sides","Elever les deux membres au carre"},
  {"Square root of both sides","Racine carree des deux membres"},
  {"Squeeze theorem: bounded times going to 0","Theoreme des gendarmes : borne fois tendant vers 0"},
  {"Substitute","Substituer"},
  {"Substitute back","Revenir a la variable"},
  {"Substitution","Changement de variable"},
  {"Substitution t = tan(x/2)","Changement de variable t = tan(x/2)"},
  {"Subtract from both sides","Retrancher aux deux membres"},
  {"Subtract the equations","Soustraire les equations"},
  {"Sum of cubes","Somme de deux cubes"},
  {"Sum rule","Linearite (somme)"},
  {"Surface area","Aire d'une surface de revolution"},
  {"Swap the sides","Echanger les membres"},
  {"Take a pair of equations","Prendre deux equations"},
  {"Take ln of both sides","Prendre le ln des deux membres"},
  {"Take out where a denominator is 0","Retirer les points ou un denominateur est nul"},
  {"Taylor polynomial","Polynome de Taylor"},
  {"Test a number in each interval","Tester un nombre dans chaque intervalle"},
  {"The Taylor polynomial: the terms up to that degree","Le polynome de Taylor : les termes jusqu'a ce degre"},
  {"The absolute value alone, then |u| < R: -R < u < R","La valeur absolue seule, puis |u| < R : -R < u < R"},
  {"The angle: in radians, then in degrees","L'angle : en radians, puis en degres"},
  {"The angles where","Les angles ou"},
  {"The arctangent: a series integrated","L'arctangente : une serie integree"},
  {"The arctangent: a series integrated, written out","L'arctangente : une serie integree, developpee"},
  {"The base's limit, the power to infinity","La limite de la base, l'exposant vers l'infini"},
  {"The center and the radius of convergence","Le centre et le rayon de convergence"},
  {"The coefficients","Les coefficients"},
  {"The constant out of the integral","La constante sortie de l'integrale"},
  {"The constant: both sides at x = 0","La constante : les deux membres en x = 0"},
  {"The constants out of each integral","Les constantes sorties de chaque integrale"},
  {"The constants out of the limit","Les constantes sorties de la limite"},
  {"The cross product is 0: the vectors are parallel","Le produit vectoriel est nul : vecteurs colineaires"},
  {"The denominator goes to 0, the numerator does not","Le denominateur tend vers 0, pas le numerateur"},
  {"The derivative: n! times the coefficient","La derivee : n! fois le coefficient"},
  {"The direction: r'(t)","La direction : r'(t)"},
  {"The discriminant","Le discriminant"},
  {"The discriminant is 0: one solution","Discriminant nul : une solution"},
  {"The discriminant is negative: no real solution","Discriminant negatif : pas de solution reelle"},
  {"The dominant terms (growth rates)","Les termes dominants (croissances comparees)"},
  {"The dot product is 0: the vectors are orthogonal","Le produit scalaire est nul : vecteurs orthogonaux"},
  {"The dy/dx terms to one side, the rest to the other","Les termes en dy/dx d'un cote, le reste de l'autre"},
  {"The first terms cancel: the sum starts later","Les premiers termes sont nuls : la somme commence plus loin"},
  {"The function it adds up to (a known series)","La fonction somme (une serie connue)"},
  {"The geometric series, differentiated","La serie geometrique, derivee"},
  {"The geometric series, differentiated twice, halved","La serie geometrique, derivee deux fois, divisee par 2"},
  {"The geometric series, differentiated, times x","La serie geometrique, derivee, fois x"},
  {"The geometric series, differentiated, written out","La serie geometrique, derivee, developpee"},
  {"The integral comes back: solve for it","L'integrale revient : la resoudre comme une inconnue"},
  {"The k = 0 term is 0: the sum from k = 1","Le terme k = 0 est nul : la somme depuis k = 1"},
  {"The limit L","La limite L"},
  {"The line: l(t) = v t + P0","La droite : l(t) = v t + P0"},
  {"The lines intersect","Les droites se coupent"},
  {"The lowest powers decide the limit","Les plus basses puissances donnent la limite"},
  {"The one-sided limits differ: no limit","Les limites a gauche et a droite different : pas de limite"},
  {"The open interval of convergence","L'intervalle ouvert de convergence"},
  {"The pattern: a formula for the partial sums","Le motif : une formule pour les sommes partielles"},
  {"The points","Les points"},
  {"The powers with n in the exponent, together","Les puissances d'exposant en n, regroupees"},
  {"The ratio of the next term to the term","Le rapport du terme suivant au terme"},
  {"The ratio test uses the absolute value of the ratio","Le critere de d'Alembert utilise la valeur absolue du rapport"},
  {"The reference angle","L'angle de reference"},
  {"The remainder's degree is lower: done","Le degre du reste est plus petit : termine"},
  {"The same to all three parts","La meme operation sur les trois membres"},
  {"The series of 1/(1+x), integrated","La serie de 1/(1+x), integree"},
  {"The series of 1/(1+x), integrated, written out","La serie de 1/(1+x), integree, developpee"},
  {"The sign changes each term, the size does not go to 0: no limit","Le signe alterne, la valeur absolue ne tend pas vers 0 : pas de limite"},
  {"The size goes to 0, so the terms do too","La valeur absolue tend vers 0, donc les termes aussi"},
  {"The solution","La solution"},
  {"The solutions","Les solutions"},
  {"The solutions in [0, 2pi)","Les solutions dans [0, 2pi["},
  {"The term with that power","Le terme de cette puissance"},
  {"The terms approach L: L = the recurrence at L","Les termes tendent vers L : L = la recurrence en L"},
  {"The terms up to that degree","Les termes jusqu'a ce degre"},
  {"The third checks out","La troisieme est verifiee"},
  {"The third does not check out","La troisieme n'est pas verifiee"},
  {"The time t when r(t) is the point","L'instant t ou r(t) est le point"},
  {"The top's degree is not lower: divide first","Le degre du numerateur n'est pas inferieur : diviser d'abord"},
  {"The two sides, component by component","Les deux membres, composante par composante"},
  {"The vectors","Les vecteurs"},
  {"The vertex","Le sommet"},
  {"Their values at the center","Leurs valeurs au centre"},
  {"Trig identity","Formule de trigonometrie"},
  {"Trig substitution","Changement de variable trigonometrique"},
  {"True for every t: the curve lies on it","Vrai pour tout t : la courbe est dessus"},
  {"Two cases: the inside is k or -k","Deux cas : l'interieur vaut k ou -k"},
  {"Two equations in two unknowns","Deux equations a deux inconnues"},
  {"Two numbers: product c, sum b","Deux nombres : produit c, somme b"},
  {"Two solutions","Deux solutions"},
  {"Unknowns to one side, the rest to the other","Les inconnues d'un cote, le reste de l'autre"},
  {"Use the Taylor series of the top and the bottom","Developpements de Taylor du numerateur et du denominateur"},
  {"Use the initial condition","Utiliser la condition initiale"},
  {"Vector projection","Projection vectorielle"},
  {"Washer method","Methode des couronnes"},
  {"We need a point P0 and a direction vector v","Il faut un point P0 et un vecteur directeur v"},
  {"Where each part is defined","Ou chaque partie est definie"},
  {"Where it converges: |inside| < 1","Ou elle converge : |interieur| < 1"},
  {"Where it is 0 or undefined","La ou c'est nul ou non defini"},
  {"Where the constant drops out","Ou la constante disparait"},
  {"Where the curves meet","Les points d'intersection des courbes"},
  {"Which part: the values each coordinate takes","Quelle partie : les valeurs prises par chaque coordonnee"},
  {"Without the sign: the size of the terms","Sans le signe : la valeur absolue des termes"},
  {"Write both sides as powers of the same base","Ecrire les deux membres comme puissances d'une meme base"},
  {"Write c, where the divisor is 0","Ecrire c, la racine du diviseur"},
  {"Write each equation in standard form","Ecrire chaque equation sous forme standard"},
  {"Write out some partial sums: cancel what cancels","Ecrire quelques sommes partielles : simplifier"},
  {"Write out some terms","Ecrire quelques termes"},
  {"Write out the terms","Ecrire les termes"},
  {"Write the perfect square","Ecrire le carre parfait"},
  {"Write the power with e","Ecrire la puissance avec e"},
  {"Write the product as a quotient","Ecrire le produit comme un quotient"},
  {"Zero product property: each factor is 0","Produit nul : chaque facteur est nul"},
  {"cos < 0: quadrants II and III","cos < 0 : quadrants II et III"},
  {"cos > 0: quadrants I and IV","cos > 0 : quadrants I et IV"},
  {"cos(n pi) is (-1)^n","cos(n pi) = (-1)^n"},
  {"p-series: converges for p > 1, diverges for p <= 1","Serie de Riemann : converge pour p > 1, diverge pour p <= 1"},
  {"sin < 0: quadrants III and IV","sin < 0 : quadrants III et IV"},
  {"sin > 0: quadrants I and II","sin > 0 : quadrants I et II"},
  {"sin and cos are between -1 and 1: no solution","sin et cos sont entre -1 et 1 : pas de solution"},
  {"tan < 0: quadrants II and IV","tan < 0 : quadrants II et IV"},
  {"tan > 0: quadrants I and III","tan > 0 : quadrants I et III"},
  {"x = a cos t, y = b sin t: the whole ellipse","x = a cos t, y = b sin t : toute l'ellipse"},
  {"|r'(t)| = 1: an arclength parameterization","|r'(t)| = 1 : parametrage par l'abscisse curviligne"},
  {"|r'(t)| is not 1: not arclength; find one","|r'(t)| n'est pas 1 : pas par l'abscisse curviligne ; en trouver un"},
  {"|r| < 1: it converges to","|r| < 1 : elle converge vers"},
  {"|r| >= 1: the geometric series diverges","|r| >= 1 : la serie geometrique diverge"},
};
// the French title of an English one (itself if none)
const char * steps_title_fr(const char * en){
  int a=0,b=sizeof(steps_fr)/sizeof(steps_fr[0])-1;
  while (a<=b){ // (sorted: a binary search)
    const int m=(a+b)/2,c=strcmp(steps_fr[m][0],en);
    if (!c) return steps_fr[m][1];
    if (c<0) a=m+1; else b=m-1;
  }
  return en;
}
#else
const char * steps_title_fr(const char * en){ return en; } // (the English build: no French titles)
#endif

#include "steps.h"

// KhiCAS's language (kdisplay.cc: 1 French), not giac's: the wasm version sets only the first
#if defined TICE && defined FRANCAIS // (TI: one language a build)
static const int lang=1;
#elif defined TICE
static const int lang=0;
#elif defined NUMWORKS_SLOTBFR
static const int lang=1;
#elif defined NUMWORKS_SLOTBEN
static const int lang=0;
#else
extern int lang;
#endif
// the steps screen (mathinput_glue.cc)
bool mi_steps_view(const char * problem,const char * const * title,const char * const * formula,const char * const * math,const int * depth,int n,const char * answer,bool fr);

#ifndef NO_NAMESPACE_GIAC
namespace giac {
#endif // ndef NO_NAMESPACE_GIAC

  // a math line as giac prints it, its right sides' parentheses removed: diff(x^2,x)=(2*x) is
  // diff(x^2,x)=2*x (a side up to the end or a top-level comma)
  static std::string steps_unparen(const std::string & s){
    std::string r;
    const int n=s.size();
    for (int i=0;i<n;++i){
      r+=s[i];
      if (s[i]!='=' || i+1>=n || s[i+1]!='(' || (i && strchr("<>!:=",s[i-1])))
        continue;
      int d=0,j=i+1;
      for (;j<n;++j){
        if (s[j]=='(') ++d;
        else if (s[j]==')' && --d==0) break;
      }
      if (j<n && (j+1==n || s[j+1]==',')){
        r+=steps_unparen(s.substr(i+2,j-i-2));
        i=j;
      }
    }
    return r;
  }

  static bool sug_blank(const std::string & s){ return s.find_first_not_of(" ")==std::string::npos; }
  // giac's own steps (gprintf, step_infolevel>0: rref, desolve...): kept by showsteps, shown when
  // FlowCE's steps have none
  struct showsteps_gp { std::string fmt; vecteur v; };
  static std::vector<showsteps_gp> * showsteps_log=0;
  static void showsteps_gprintf(unsigned special,const std::string & format,const vecteur & v,GIAC_CONTEXT){
    (void)special; (void)contextptr;
    if (showsteps_log && showsteps_log->size()<400) showsteps_log->push_back(showsteps_gp{format,v});
  }
  // step_infolevel raised, gprintf kept while showsteps runs (restored on leaving, an error too)
  struct showsteps_guard {
    const context * ctx;
    int level;
    void (*old)(unsigned,const std::string &,const vecteur &,const context *);
    std::vector<showsteps_gp> * oldlog;
    showsteps_guard(std::vector<showsteps_gp> & log,const context * c):ctx(c),level(step_infolevel(c)),old(my_gprintf),oldlog(showsteps_log){
      showsteps_log=&log;
      my_gprintf=showsteps_gprintf;
      step_infolevel(level>0?level:1,c);
    }
    ~showsteps_guard(){ step_infolevel(level,ctx); my_gprintf=old; showsteps_log=oldlog; }
  };
  // the French text of a gprintf format (itself if none)
  static std::string showsteps_fmt_fr(const std::string & f){
    static const char * const t[][2]={
      {"%gen\nReduce column %gen with pivot %gen at row %gen","%gen\nReduction de la colonne %gen, pivot %gen en ligne %gen"},
      {"Exchange row %gen and row %gen","Echange des lignes %gen et %gen"},
      {"L%gen <- (%gen)*L%gen-(%gen)*L%gen on %gen","L%gen <- (%gen)*L%gen-(%gen)*L%gen sur %gen"},
      {"End reduction %gen","Fin de la reduction %gen"},
      {"Euclide algorithm for %gen and %gen","Algorithme d'Euclide pour %gen et %gen"},
      {"gcd=%gen","pgcd=%gen"},
      {"Extended Euclide algorithm for a=%gen and b=%gen","Algorithme d'Euclide etendu pour a=%gen et b=%gen"},
      {"Bezout identity %gen*a+%gen*b=%gen","Identite de Bezout %gen*a+%gen*b=%gen"},
      {"General solution %gen","Solution generale %gen"},
      {"Homogeneous solution %gen","Solution homogene %gen"},
      {"Homogeneous solution C/%gen","Solution homogene C/%gen"},
      {"Particuliar solution %gen","Solution particuliere %gen"},
      {"Separable variables d%gen/%gen=%gen*d%gen","Variables separables d%gen/%gen=%gen*d%gen"},
      {"Linear differential equation with constant coefficients\nOrder %gen, coefficients %gen","Equation differentielle lineaire a coefficients constants\nOrdre %gen, coefficients %gen"},
      {"Linear differential equation of order 1 a*y'+b*y+c=0\na=%gen, b=%gen, c=%gen","Equation differentielle lineaire d'ordre 1 a*y'+b*y+c=0\na=%gen, b=%gen, c=%gen"},
      {"Linear differential equation of coefficients %gen\nsecond member %gen","Equation differentielle lineaire de coefficients %gen\nsecond membre %gen"},
      {"General solution %gen\nSolving initial conditions\n%gen\nunknowns %gen\nSolutions %gen","Solution generale %gen\nResolution des conditions initiales\n%gen\ninconnues %gen\nSolutions %gen"},
      {0,0}};
    for (int i=0;t[i][0];++i) if (f==t[i][0]) return t[i][1];
    return f;
  }
  // L1-(-1)*L3: L1+L3, L2-(-6)*L3: L2+6*L3 (an integer's signs)
  static std::string showsteps_signs(const std::string & s){
    std::string r;
    for (size_t i=0;i<s.size();++i){
      if ((s[i]=='-' || s[i]=='+') && s.compare(i+1,2,"(-")==0){
        size_t j=i+3;
        while (j<s.size() && isdigit((unsigned char)s[j])) ++j;
        if (j>i+3 && j<s.size() && s[j]==')'){
          r+=s[i]=='-'?'+':'-';
          const std::string n=s.substr(i+3,j-i-3);
          if (n=="1" && j+1<s.size() && s[j+1]=='*') ++j; // (1*L3: L3)
          else r+=n;
          i=j;
          continue;
        }
      }
      if (s[i]=='-' && !r.empty() && r.back()=='+'){ r.back()='-'; continue; } // (a+-5*b: a-5*b)
      r+=s[i];
    }
    return r;
  }
  // the steps of the gprintf kept: a step by line of a format, its last %gen (a matrix, an
  // expression) as its math, the others in its text; ===== title ===== a step above the others
  static void showsteps_gp_steps(const std::vector<showsteps_gp> & G,bool fr,std::vector<std::string> & T,std::vector<std::string> & M,std::vector<int> & D,GIAC_CONTEXT){
    bool header=false;
    for (const showsteps_gp & e:G){
      const std::string f=fr?showsteps_fmt_fr(e.fmt):e.fmt;
      size_t k=0; // the next gen
      int nl=0; // the lines of this gprintf kept: the next ones a part of the first (one more depth)
      for (size_t a=0;a<=f.size();){
        size_t b=f.find('\n',a);
        if (b==std::string::npos) b=f.size();
        const std::string line=f.substr(a,b-a);
        a=b+1;
        // its pieces: texts and gens
        std::vector<std::string> txt(1);
        std::vector<gen> gv;
        for (size_t p=0;p<line.size();){
          const size_t q=line.find("%gen",p);
          if (q==std::string::npos){ txt.back()+=line.substr(p,line.size()-p); break; } // (uSTL on the eZ80: substr(o) with o>0 wraps, a length given)
          txt.back()+=line.substr(p,q-p);
          gv.push_back(k<e.v.size()?e.v[k]:gen(0));
          ++k;
          txt.push_back("");
          p=q+4;
        }
        std::string title,math;
        size_t ng=gv.size();
        const bool last_math=ng && sug_blank(txt.back()) && (gv.back().type==_VECT || gv.back().type==_SYMB || gv.back().type==_FRAC);
        if (last_math){ math=gv.back().print(contextptr); --ng; }
        for (size_t i=0;i<=ng;++i){
          title+=txt[i];
          if (i<ng){
            std::string s=gv[i].print(contextptr);
            // (3)*L2: 3*L2 (a positive integer in parentheses)
            if (gv[i].type==_INT_ && gv[i].val>=0 && !title.empty() && title.back()=='(' && i+1<txt.size() && !txt[i+1].empty() && txt[i+1][0]==')'){
              title.pop_back();
              txt[i+1]=txt[i+1].substr(1,txt[i+1].size()-1);
            }
            if (gv[i].type==_INT_ && gv[i].val==1 && i+1<txt.size() && !txt[i+1].empty() && txt[i+1][0]=='*'){ // 1*L2: L2
              txt[i+1]=txt[i+1].substr(1,txt[i+1].size()-1);
              continue;
            }
            title+=s;
          }
        }
        title=showsteps_signs(title);
        // ===== Derive ... =====: a title
        bool head=false;
        size_t s0=title.find_first_not_of("= "),s1=title.find_last_not_of("= ");
        if (title.compare(0,5,"=====")==0){ head=true; title=s0==std::string::npos?"":title.substr(s0,s1-s0+1); }
        else if (s0==std::string::npos) title="";
        while (!title.empty() && (title.back()==' ' || title.back()==':')) title.pop_back();
        if (title.empty() && math.empty()) continue;
        if (head) header=true;
        T.push_back(title);
        M.push_back(math);
        D.push_back((head || !header?0:1)+(nl && !head?1:0));
        ++nl;
      }
    }
    // a row operation of rref, "L2 <- L2-4*L1 on M": M is the matrix before it; shown after the
    // operation before it (its result), the matrix alone before a column's reduction too
    std::vector<std::string> T2,M2;
    std::vector<int> D2;
    int pending=-1; // the operation waiting for its result
    for (size_t i=0;i<T.size();++i){
      std::string t=T[i];
      const bool op=!M[i].empty() && ((t.size()>3 && t.compare(t.size()-3,3," on")==0) || (t.size()>4 && t.compare(t.size()-4,4," sur")==0));
      if (op){
        t=t.substr(0,t.rfind(' '));
        if (pending>=0) M2[pending]=M[i];
        T2.push_back(t); M2.push_back(""); D2.push_back(D[i]);
        pending=T2.size()-1;
        continue;
      }
      if (pending>=0 && t.empty() && !M[i].empty()){ // (the matrix before the next column: the result of the last operation)
        M2[pending]=M[i];
        pending=-1;
        continue;
      }
      if (pending>=0 && !M[i].empty()){ // End reduction M: its result
        M2[pending]=M[i];
        M[i].clear();
      }
      pending=-1;
      T2.push_back(t); M2.push_back(M[i]); D2.push_back(D[i]);
    }
    T.swap(T2); M.swap(M2); D.swap(D2);
  }

  gen _showsteps(const gen & g,GIAC_CONTEXT){
    if (g.type==_STRNG && g.subtype==-1) return g;
    const bool fr=::lang==1;
    std::vector<step_t> v;
    std::vector<showsteps_gp> GP; // giac's own steps (gprintf)
    showsteps_guard guard(GP,contextptr);
    bool ok=false;
#ifndef NO_STDEXCEPT
    try {
#endif
      ok=steps_of(g,v,contextptr);
      if (!ok && g.type==_SYMB && g._SYMBptr->feuille.type!=_VECT && (g._SYMBptr->sommet==at_derive || g._SYMBptr->sommet==at_integrate)){
        // diff(f), integrate(f): in x
        v.clear();
        ok=steps_of(symbolic(g._SYMBptr->sommet,makesequence(g._SYMBptr->feuille,x__IDNT_e)),v,contextptr);
      }
#ifndef NO_STDEXCEPT
    } catch (std::runtime_error & e){
      ok=false;
    }
#endif
    GP.clear(); // (the steps of the computation itself, not of steps_of's tries)
    gen res=eval(g,1,contextptr);
    if ((!ok || v.empty()) && !GP.empty()){ // giac's steps (gprintf): rref, desolve...
      std::vector<std::string> T,M;
      std::vector<int> D;
      const int pc=python_compat(contextptr);
      python_compat(0,contextptr);
      showsteps_gp_steps(GP,fr,T,M,D,contextptr);
      const std::string P=steps_unparen(g.print(contextptr)),A=steps_unparen(res.print(contextptr));
      std::string last; // the last matrix shown: not the answer (rref: the rows divided by their pivots)
      for (size_t i=0;i<M.size();++i) if (!M[i].empty()) last=M[i];
      if (res.type==_VECT && ckmatrix(res) && !last.empty() && last[0]=='[' && last!=A){
        T.push_back(fr?"Diviser chaque ligne par son pivot":"Divide each row by its pivot");
        M.push_back(A);
        D.push_back(D.empty()?0:D.back());
      }
      python_compat(pc,contextptr);
      if (!T.empty()){
        const int n=T.size();
        std::vector<const char *> Tp(n),Fp(n,(const char *)0),Mp(n);
        for (int i=0;i<n;++i){ Tp[i]=T[i].c_str(); Mp[i]=M[i].c_str(); }
        mi_steps_view(P.c_str(),&Tp[0],&Fp[0],&Mp[0],&D[0],n,A.c_str(),fr);
        return res;
      }
    }
    if (!ok || v.empty()){
      *logptr(contextptr) << (fr?"Pas d'etapes pour ce calcul":"No steps for this problem") << '\n';
      return res;
    }
    // the steps on their own screen (mathinput_glue.cc); the history gets the result only
    const int n=v.size();
    std::vector<std::string> M(n),TS(n),FS(n);
    std::vector<const char *> T(n),F(n),Mp(n);
    std::vector<int> D(n);
    const int pc=python_compat(contextptr); // printed in giac's syntax (Python's prints a=b as equal(a,b))
    python_compat(0,contextptr);
    for (int i=0;i<n;++i){ // (steps_title, steps_formula: a buffer of theirs till the next call, copied)
      const char * t=steps_title(v[i]);
      TS[i]=t && *t?(fr?steps_title_fr(t):t):"";
      const char * f=steps_formula(v[i]);
      if (f) FS[i]=f;
      M[i]=steps_unparen(steps_math(v[i],contextptr).print(contextptr));
      D[i]=v[i].depth;
    }
    for (int i=0;i<n;++i){
      T[i]=TS[i].c_str();
      F[i]=steps_formula(v[i])?FS[i].c_str():0;
      Mp[i]=M[i].c_str();
    }
    gen a=res;
    steps_answer(v,a);
    const std::string P=steps_unparen(steps_problem(g,contextptr).print(contextptr)),A=steps_unparen(a.print(contextptr));
    python_compat(pc,contextptr);
    mi_steps_view(P.c_str(),&T[0],&F[0],&Mp[0],&D[0],n,A.c_str(),fr);
    return res;
  }
  static const char _showsteps_s []="showsteps";
  static define_unary_function_eval_quoted(__showsteps,&_showsteps,_showsteps_s);
  extern const unary_function_ptr * const at_showsteps; // (external: usual.cc refers to it)
  define_unary_function_ptr5( at_showsteps ,alias_at_showsteps,&__showsteps,_QUOTE_ARGUMENTS,true);

#ifndef NO_NAMESPACE_GIAC
} // namespace giac
#endif // ndef NO_NAMESPACE_GIAC
#endif // WITH_STEPS
