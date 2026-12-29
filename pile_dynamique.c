#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Maillon {
    int valeur;
    struct Maillon *suivant;
} Maillon;
typedef struct {
    Maillon *sommet; /* NULL si la pile est vide */
    int taille;      /* nombre d'elements */
} Pile;
/* Cree une pile vide. O(1) */
void initialiser(Pile *p) { p->sommet = NULL; p->taille = 0; }
int estVide(const Pile *p) { return p->sommet == NULL; }
/* Pas de capacite fixe : seul un echec de malloc empeche d'empiler. */
int estPleine(const Pile *p) { (void)p; return 0; }
int taille(const Pile *p) { return p->taille; }
/* Ajoute un maillon en tete. O(1) */
int empiler(Pile *p, int x) {
    Maillon *m = malloc(sizeof *m);
    if (m == NULL) return 0;
    m->valeur = x;
    m->suivant = p->sommet;
    p->sommet = m;
    p->taille++;
    return 1;
}
/* Retire le sommet et libere le maillon. O(1) */
int depiler(Pile *p, int *x) {
    Maillon *m = p->sommet;
    if (m == NULL) return 0;
    *x = m->valeur;
    p->sommet = m->suivant;
    free(m);
    p->taille--;
    return 1;
}
/* Lit le sommet sans le retirer. O(1) */
int sommet(const Pile *p, int *x) {
    if (estVide(p)) return 0;
    *x = p->sommet->valeur;
    return 1;
}
/* Parcourt la pile du sommet a la base. O(n) */
void afficher(const Pile *p) {
    const Maillon *m;
    if (estVide(p)) { printf("Pile vide\n"); return; }
    printf("Sommet -> ");
    for (m = p->sommet; m != NULL; m = m->suivant) printf("%d ", m->valeur);
    printf("\n");
}
/* Libere tous les maillons. O(n) */
void detruire(Pile *p) {
    int x;
    while (depiler(p, &x)) { }
}
/* Retourne 1 si l'expression est bien parenthesee, 0 sinon. */
int verifier(const char *expr) {
    Pile p;
    int ok = 1, x;
    initialiser(&p);
    for (; *expr != '\0' && ok; expr++) {
        char c = *expr;
        if (c == '(' || c == '[' || c == '{')
        ok = empiler(&p, c);
        else if (c == ')' || c == ']' || c == '}') {
            char attendu = (c == ')') ? '(' : (c == ']') ? '[' : '{';
            ok = depiler(&p, &x) && x == attendu;
        }
    }
    if (!estVide(&p)) ok = 0;
    detruire(&p);
    return ok;
}
/* Lit une ligne. 1 : ok ; 0 : fin d'entree ; -1 : ligne trop longue. */
static int lireLigne(char *buf, int n) {
    int c, coupee = 0;
    if (fgets(buf, n, stdin) == NULL) return 0;
    if (strchr(buf, '\n') == NULL)
    while ((c = getchar()) != '\n' && c != EOF) coupee = 1;
    buf[strcspn(buf, "\n")] = '\0';
    return coupee ? -1 : 1;
}
static int lireEntier(const char *message, int *v) {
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
int main(void) {
    Pile p;
    int choix, v, r;
    char expr[256];
    initialiser(&p);
    for (;;) {
        printf("\n1.Empiler 2.Depiler 3.Sommet 4.Vide/Pleine ?\n");
        printf("5.Taille 6.Afficher 7.Parentheses 0.Quitter\n");
        if (!lireEntier("Choix : ", &choix) || choix == 0) break;
        switch (choix) {
            case 1:
            if (lireEntier("Valeur : ", &v))
            printf(empiler(&p, v) ? "Element empile\n" : "Memoire insuffisante\n");
            break;
            case 2:
            if (depiler(&p, &v)) printf("%d depile\n", v); else printf("Pile vide\n");
            break;
            case 3:
            if (sommet(&p, &v)) printf("Sommet : %d\n", v); else printf("Pile vide\n");
            break;
            case 4:
            printf("Vide : %s\nPleine : %s\n", estVide(&p) ? "oui" : "non",
            estPleine(&p) ? "oui" : "non");
            break;
            case 5: printf("Taille : %d\n", taille(&p)); break;
            case 6: afficher(&p); break;
            case 7:
            printf("Expression : ");
            r = lireLigne(expr, sizeof expr);
            if (r == -1) printf("Expression trop longue\n");
            else if (r == 1) printf(verifier(expr) ? "Valide\n" : "Invalide\n");
            break;
            default: printf("Choix invalide\n");
        }
    }
    detruire(&p);
    return 0;
}
