/* Test 3 - pile dynamique */
#include <stdio.h>
#include <stdlib.h>
#define main menu_principal
#include "pile_dynamique.c"
#undef main
static Pile p;
static void etat(void) {
    printf("Vide : %s | Pleine : %s | Taille : %d\n", estVide(&p) ? "oui" : "non",
           estPleine(&p) ? "oui" : "non", taille(&p));
}
static void remplir(void) {
    empiler(&p, 10);
    empiler(&p, 20);
    empiler(&p, 30);
}
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }

int main(void) {
    int ok;
    int v;
    initialiser(&p);
    remplir();
    ok = sommet(&p, &v);
    printf("Sommet : %d\n", v);
    etat();
    fin(ok && v == 30 && taille(&p) == 3);
    detruire(&p);
    return 0;
}
