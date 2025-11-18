#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Etudiant {
    int id;
    char nom[100];
    float moyenne;
    struct Etudiant *suivant;
} Etudiant;

Etudiant* ajouterTete(Etudiant *liste) {
    Etudiant *nv = malloc(sizeof(Etudiant));
    printf("ID Kairos : "); scanf("%d", &nv->id);
    printf("Nom : "); scanf("%s", nv->nom);
    printf("Moyenne : "); scanf("%f", &nv->moyenne);
    nv->suivant = liste;
    return nv;
}

void ajouterApres(Etudiant *liste) {
    int idCible;
    printf("ID après lequel ajouter : "); scanf("%d", &idCible);

    Etudiant *courant = liste;
    while (courant != NULL && courant->id != idCible) {
        courant = courant->suivant;
    }

    if (!courant) {
        printf("ID introuvable !\n");
        return;
    }
    
    Etudiant *nv = malloc(sizeof(Etudiant));
    printf("ID Kairos : "); scanf("%d", &nv->id);
    printf("Nom : "); scanf("%s", nv->nom);
    printf("Moyenne : "); scanf("%f", &nv->moyenne);

    nv->suivant = courant->suivant;
    courant->suivant = nv;
}

Etudiant* supprimerID(Etudiant *liste, int id) {
    if (!liste) return NULL;

    if (liste->id == id) {
        Etudiant *tmp = liste;
        liste = liste->suivant;
        free(tmp);
        return liste;
    }

    Etudiant *courant = liste;
    while (courant->suivant && courant->suivant->id != id) {
        courant = courant->suivant;
    }

    if (courant->suivant) {
        Etudiant *suppr = courant->suivant;
        courant->suivant = suppr->suivant;
        free(suppr);
    } else {
        printf("Étudiant non trouvé !\n");
    }

    return liste;
}

void afficherListe(Etudiant *liste) {
    if (!liste) {
        printf("Liste vide !\n"); return;
    }
    Etudiant *c = liste;
    while (c) {
        printf("ID:%d | Nom:%s | Moyenne:%.2f\n", c->id, c->nom, c->moyenne);
        c = c->suivant;
    }
}

void afficherMoyenne(Etudiant *liste) {
    if (!liste) { printf("Liste vide !\n"); return; }
    float somme = 0; int count = 0;
    Etudiant *c = liste;
    while (c) {
        somme += c->moyenne;
        count++;
        c = c->suivant;
    }
    printf("Moyenne générale : %.2f\n", somme / count);
}

Etudiant* supprimerDernier(Etudiant *liste) {
    if (!liste) return NULL;

    if (!liste->suivant) {
        free(liste);
        return NULL;
    }

    Etudiant *c = liste;
    while (c->suivant->suivant) {
        c = c->suivant;
    }

    free(c->suivant);
    c->suivant = NULL;
    return liste;
}

Etudiant* viderListe(Etudiant *liste) {
    Etudiant *tmp;
    while (liste) {
        tmp = liste;
        liste = liste->suivant;
        free(tmp);
    }
    return NULL;
}

int main() {
    Etudiant *liste = NULL;
    int choix, id;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Ajouter en tête\n");
        printf("2. Ajouter après un ID\n");
        printf("3. Supprimer par ID\n");
        printf("4. Afficher la liste\n");
        printf("5. Afficher moyenne générale\n");
        printf("6. Supprimer dernier\n");
        printf("7. Vider la liste\n");
        printf("8. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                liste = ajouterTete(liste);
                break;

            case 2:
                ajouterApres(liste);
                break;

            case 3:
                printf("ID à supprimer : "); scanf("%d", &id);
                liste = supprimerID(liste, id);
                break;

            case 4:
                afficherListe(liste);
                break;

            case 5:
                afficherMoyenne(liste);
                break;

            case 6:
                liste = supprimerDernier(liste);
                break;

            case 7:
                liste = viderListe(liste);
                printf("Liste vidée.\n");
                break;

            case 8:
                printf("Au revoir !\n");
                liste = viderListe(liste);
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choix != 8);

    return 0;
}
