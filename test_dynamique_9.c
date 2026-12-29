/* Test 9 - pile dynamique */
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
    int ok;
    initialiser(&p);
    ok = !essai("([)]");
    ok = !essai("((") && ok;
    ok = !essai(")") && ok;
    fin(ok);
    detruire(&p);
    return 0;
}
