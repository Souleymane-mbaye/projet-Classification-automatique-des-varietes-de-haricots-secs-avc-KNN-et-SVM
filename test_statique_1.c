/* Test 1 - pile statique */
#include <stdlib.h>
#define main menu_principal
#include "pile_statique.c"
#undef main
static PileStatique p;
static void etat(void) {
    printf("Vide : %s | Pleine : %s | Taille : %d\n", estVideS(&p) ? "oui" : "non",
           estPleineS(&p) ? "oui" : "non", tailleS(&p));
}
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }

int main(void) {
    initS(&p);
    etat();
    fin(estVideS(&p) && tailleS(&p) == 0);
    return 0;
}
