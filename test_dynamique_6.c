/* Test 6 - pile dynamique */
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
static void fin(int ok) { printf("Resultat : %s\n", ok ? "OK" : "ECHEC"); }

int main(void) {
    int i;
    initialiser(&p);
    for (i = 1; i <= 1000; i++)
        empiler(&p, i);
    printf("1000 elements empiles\n");
    etat();
    fin(taille(&p) == 1000 && !estPleine(&p));
    detruire(&p);
    return 0;
}
