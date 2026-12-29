/* Test 7 - pile statique */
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
    for (i = 1; i <= MAX; i++)
        empilerS(&p, i);
    ok = empilerS(&p, 999);
    printf("Empiler 999 : %s\n", ok ? "accepte" : "refuse (pile pleine)");
    sommetS(&p, &v);
    printf("Sommet : %d\n", v);
    fin(!ok && v == MAX);
    return 0;
}
