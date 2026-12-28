/* Test 5 - pile statique */
#include <stdlib.h>
#define main menu_principal
#include "pile_statique.c"
#undef main
static PileStatique p;
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }

int main(void) {
    int ok;
    int i;
    int v;
    initS(&p);
    ok = depilerS(&p, &v);
    printf("Depiler : %s\n", ok ? "accepte" : "refuse (pile vide)");
    i = sommetS(&p, &v);
    printf("Sommet  : %s\n", i ? "accepte" : "refuse (pile vide)");
    fin(!ok && !i);
    return 0;
}
