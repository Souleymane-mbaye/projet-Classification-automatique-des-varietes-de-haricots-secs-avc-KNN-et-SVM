#include <stdio.h>
#include <string.h>
#define MAX 100                   /* capacite de la pile statique */
/* ================= STRUCTURES ================= */
/* elements : tableau de taille fixe qui contient les valeurs
 * sommet   : indice du dernier element empile (-1 si la pile est vide) */
typedef struct {
    int elements[MAX];
    int sommet;          /* indice du sommet, -1 si vide */
} PileStatique;
/* ================= PILE STATIQUE ================= */
/* Les quatre fonctions ci-dessous sont en O(1). */
/* Cree une pile vide. */
void initS(PileStatique *p)                         { p->sommet = -1; }
/* Retourne 1 si la pile ne contient aucun element. */
int estVideS(const PileStatique *p) { return p->sommet == -1; }
/* Retourne 1 si le tableau est sature (plus aucune case libre). */
int estPleineS(const PileStatique *p){ return p->sommet == MAX - 1; }
/* Nombre d'elements : indice du sommet + 1, sans parcourir le tableau. */
int tailleS(const PileStatique *p)    { return p->sommet + 1; }
/* EMPILER (push), O(1) : on avance le sommet puis on range la valeur.
 * Retourne 1 si succes, 0 si la pile est pleine (debordement). */
int empilerS(PileStatique *p, int v) {
    if (estPleineS(p)) return 0;              /* debordement */
    p->elements[++p->sommet] = v;
    return 1;
}
/* DEPILER (pop), O(1) : on lit la valeur du sommet puis on recule.
 * Retourne 1 si succes, 0 si la pile est vide. */
int depilerS(PileStatique *p, int *v) {
    if (estVideS(p)) return 0;
    *v = p->elements[p->sommet--];
    return 1;
}
/* SOMMET (peek), O(1) : lit la valeur du sommet SANS la retirer.
 * Retourne 1 si succes, 0 si la pile est vide. */
int sommetS(const PileStatique *p, int *v) {
    if (estVideS(p)) return 0;
    *v = p->elements[p->sommet];
    return 1;
}
/* AFFICHER, O(n) : parcourt la pile du sommet vers la base. */
void afficherS(const PileStatique *p) {
    int i;
    if (estVideS(p)) { printf("Pile vide\n"); return; }
    printf("Sommet -> ");
    for (i = p->sommet; i >= 0; i--) printf("%d ", p->elements[i]);
    printf("\n");
}
/* ================= TESTS AUTOMATIQUES ================= */
/* Affiche OK ou ECHEC pour chaque test. Retourne le nombre d'echecs. */
static int echecs = 0;
static void verifier(int numero, const char *libelle, int condition) {
    printf("Test %2d - %-38s %s\n", numero, libelle, condition ? "OK" : "ECHEC");
    if (!condition) echecs++;
}
int testsAutomatiques(void) {
    PileStatique p;
    int v, i;
    echecs = 0;
    printf("\n===== TESTS AUTOMATIQUES =====\n");
    initS(&p);
    verifier(1, "pile neuve vide",                                    estVideS(&p));
    verifier(2, "taille initiale = 0",                                tailleS(&p) == 0);
    empilerS(&p, 10); empilerS(&p, 20); empilerS(&p, 30);
    verifier(3, "taille apres 3 empilements = 3",      tailleS(&p) == 3);
    verifier(4,     "sommet = 30",                                    sommetS(&p, &v) && v == 30);
    verifier(5,     "sommet ne retire rien (taille 3)",               tailleS(&p) == 3);
    verifier(6, "depiler donne 30 (LIFO)",                            depilerS(&p, &v) && v == 30);
    verifier(7, "depiler donne 20 (LIFO)",                            depilerS(&p, &v) && v == 20);
    verifier(8, "depiler donne 10 (LIFO)",                            depilerS(&p, &v) && v == 10);
    verifier(9, "pile vide apres 3 depilements",                      estVideS(&p));
    verifier(10, "depiler une pile vide refuse",                      depilerS(&p, &v) == 0);
    verifier(11, "sommet d'une pile vide refuse",                     sommetS(&p, &v) == 0);
    for (i = 1; i <= MAX; i++) empilerS(&p, i);
    verifier(12, "pile pleine apres MAX empilements", estPleineS(&p));
    verifier(13, "taille = MAX",                       tailleS(&p) == MAX);
    verifier(14, "empiler dans une pile pleine refuse",empilerS(&p, 999) == 0);
    verifier(15, "sommet = MAX apres refus",           sommetS(&p, &v) && v == MAX);
    initS(&p);
    verifier(16, "reinitialisation : pile vide",                      estVideS(&p));
    if (echecs == 0) printf("Tous les tests sont reussis.\n");
    else             printf("%d test(s) en echec.\n", echecs);
    return echecs;
}
/* ================= APPLICATION ================= */
/* Lit une ligne ; quitte proprement en fin d'entree.
 * Retourne 1 si ok, 0 en fin d'entree, -1 si la ligne est trop longue. */
int lireLigne(char *buf, int n) {
    if (fgets(buf, n, stdin) == NULL) return 0;
    if (strchr(buf, '\n') == NULL) {        /* ligne trop longue */
        int c, coupee = 0;
        while ((c = getchar()) != '\n' && c != EOF) coupee = 1;
        if (coupee) return -1;
    }
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}
/* Demande un entier en reboucle tant que la saisie est invalide. */
int lireEntier(const char *message, int *v) {
    char buf[64], reste;
    int r;
    for (;;) {
        printf("%s", message);
        r = lireLigne(buf, sizeof buf);
        if (r == 0) return 0;
        if (r == 1 && sscanf(buf, "%d %c", v, &reste) == 1) return 1;
        printf("Saisie invalide.\n");
    }
}
void menuPile(void) {
    PileStatique s;
    int choix, v, ok;
    initS(&s);
    for (;;) {
        printf("\n--- Pile statique (capacite %d) ---\n", MAX);
        printf("1.Empiler 2.Depiler 3.Sommet 4.Vide/Pleine ?\n");
        printf("5.Taille 6.Afficher 7.Reinitialiser 0.Retour\n");
        if (!lireEntier("Choix : ", &choix) || choix == 0) break;
        switch (choix) {
            case 1:
            if (!lireEntier("Valeur : ", &v)) break;
            ok = empilerS(&s, v);
            printf(ok ? "%d empile\n" : "Impossible d'empiler %d (pile pleine)\n", v);
            break;
            case 2:
            ok = depilerS(&s, &v);
            if (ok) printf("%d depile\n", v); else printf("Pile vide\n");
            break;
            case 3:
            ok = sommetS(&s, &v);
            if (ok) printf("Sommet : %d\n", v); else printf("Pile vide\n");
            break;
            case 4:
            printf("Vide : %s\n", estVideS(&s) ? "oui" : "non");
            printf("Pleine : %s\n", estPleineS(&s) ? "oui" : "non");
            break;
            case 5:
            printf("Taille : %d\n", tailleS(&s));
            break;
            case 6:
            afficherS(&s);
            break;
            case 7:
            initS(&s);
            printf("Pile reinitialisee\n");
            break;
            default:
            printf("Choix invalide\n");
        }
    }
}
int main(void) {
    int choix;
    for (;;) {
        printf("\n===== MENU =====\n");
        printf("1. Manipuler la pile\n");
        printf("2. Lancer les tests automatiques\n0. Quitter\n");
        if (!lireEntier("Choix : ", &choix) || choix == 0) break;
        if (choix == 1) menuPile();
        else if (choix == 2) testsAutomatiques();
        else printf("Choix invalide\n");
    }
    printf("\nFin du programme.\n");
    return 0;
}
