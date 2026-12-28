/* Test 5 - pile dynamique */
#include <stdio.h>
#include <stdlib.h>
#define main menu_principal
#include "pile_dynamique.c"
#undef main
static Pile p;
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }

int main(void) {
    int ok;
    int v;
    initialiser(&p);
    ok = depiler(&p, &v);
    printf("Depiler : %s\n", ok ? "accepte" : "refuse (pile vide)");
    fin(!ok);
    detruire(&p);
    return 0;
}
