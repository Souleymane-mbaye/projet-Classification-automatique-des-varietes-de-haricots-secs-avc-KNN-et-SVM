/* Test 8 - pile dynamique */
#include <stdio.h>
#include <stdlib.h>
#define main menu_principal
#include "pile_dynamique.c"
#undef main
static Pile p;
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }
static int essai(const char *e) {
    int r = verifier(e);
    printf("%-8s -> %s\n", e, r ? "Valide" : "Invalide");
    return r;
}

int main(void) {
    initialiser(&p);
    fin(essai("{[()]}"));
    detruire(&p);
    return 0;
}
