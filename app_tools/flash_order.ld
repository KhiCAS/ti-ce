/* Keep the prelinked runtime block first. Group allocation and Giac
   evaluation paths to reduce serial Flash cache conflicts. */
.text : {
    *KhiCAS.o(.text)
    *(.text._realloc)
    *(.text.__ZN4ustl8memblock7reserveEjb)
    *(.text._pool_give)
    *(.text.__ZN4giac3genC2ERKS0_)
    *(.text.__ZNK4giac3gen4evalEiPKNS_7contextE)
    *(.text.__ZN4giac4evalERKNS_3genEPKNS_7contextE)
    *(.text.__ZNK4giac8symbolic4evalEiPKNS_7contextE)
    *(.text.__ZN4giac7is_zeroERKNS_3genEPKNS_7contextE)
    *(.text.__ZN4giacplERKNS_3genES2_)
    *(.text.__ZN4giacmlERKNS_3genES2_)
    *(.text.__ZN4giac3genD2Ev)
}
