/* Test 2 - pile statique */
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
    initS(&p);
    remplir();
    printf("Empiles : 10, 20, 30\n");
    afficherS(&p);
    etat();
    fin(tailleS(&p) == 3);
    return 0;
}
