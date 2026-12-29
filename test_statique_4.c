/* Test 4 - pile statique */
#include <stdlib.h>
#define main menu_principal
#include "pile_statique.c"
#undef main
static PileStatique p;
static void etat(void) {
    printf("Vide : %s | Pleine : %s | Taille : %d\n", estVideS(&p) ? "oui" : "non",
           estPleineS(&p) ? "oui" : "non", tailleS(&p));
}
static void remplir(void) {
    empilerS(&p, 10);
    empilerS(&p, 20);
    empilerS(&p, 30);
}
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }

int main(void) {
    int ok;
    int i;
    int v;
    initS(&p);
    remplir();
    ok = 1;
    for (i = 30; i >= 10; i -= 10) {
        ok = depilerS(&p, &v) && v == i && ok;
        printf("%d depile\n", v);
    }
    etat();
    fin(ok && estVideS(&p));
    return 0;
}
