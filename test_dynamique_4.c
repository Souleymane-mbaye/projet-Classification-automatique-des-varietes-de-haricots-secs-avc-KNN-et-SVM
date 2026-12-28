/* Test 4 - pile dynamique */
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
    int i;
    int v;
    initialiser(&p);
    remplir();
    ok = 1;
    for (i = 30; i >= 10; i -= 10) {
        ok = depiler(&p, &v) && v == i && ok;
        printf("%d depile\n", v);
    }
    etat();
    fin(ok && estVide(&p));
    detruire(&p);
    return 0;
}
