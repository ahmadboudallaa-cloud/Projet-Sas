#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


char mots[500][50];
int occurrences[50];
int longueurs[500];
int positions[500][100];
int nb_positions[500];
int nb_mots = 0;


void nettoyer_mot(char original[], char nettoye[]) {
    int i = 0, j = 0;
    while (original[i] != '\0') {
        if (isalpha(original[i])) {
            nettoye[j] = tolower(original[i]);
            j++;
        }
        i++;
    }
    nettoye[j] = '\0';
}

int trouver_mot(char mot[]) {
    int i;
    for (i = 0; i < nb_mots; i++) {
        if (strcmp(mots[i], mot) == 0) {
            return i;
        }
    }
    return -1;
}


void ajouter_mot(char mot[], int position) {
    int i = trouver_mot(mot);
    if (i != -1) {
        occurrences[i]++;
        positions[i][nb_positions[i]] = position;
        nb_positions[i]++;
    } else {
        strcpy(mots[nb_mots], mot);
        occurrences[nb_mots] = 1;
        longueurs[nb_mots] = strlen(mot);
        positions[nb_mots][0] = position;
        nb_positions[nb_mots] = 1;
        nb_mots++;
    }
}


void analyser_texte(char texte[]) {
    nb_mots = 0;
    int i = 0, j = 0, pos = 1;
    char mot_tmp[50];
    char mot_nettoye[50];

    while (texte[i] != '\0') {
        if (isalpha(texte[i])) {
            mot_tmp[j] = texte[i];
            j++;
        } else {
            if (j > 0) {
                mot_tmp[j] = '\0';
                nettoyer_mot(mot_tmp, mot_nettoye);
                if (strlen(mot_nettoye) > 0) {
                    ajouter_mot(mot_nettoye, pos);
                    pos++;
                }
                j = 0;
            }
        }
        i++;
    }

    if (j > 0) {
        mot_tmp[j] = '\0';
        nettoyer_mot(mot_tmp, mot_nettoye);
        if (strlen(mot_nettoye) > 0) {
            ajouter_mot(mot_nettoye, pos);
        }
    }

    printf(" Texte analysé.\n");
}

void afficher_dictionnaire() {
    int i, j;
    printf("\n Dictionnaire :\n");
    for (i = 0; i < nb_mots; i++) {
        printf("%s | Occurrences : %d | Longueur : %d | Positions : ", mots[i], occurrences[i], longueurs[i]);
        for (j = 0; j < nb_positions[i]; j++) {
            printf("%d ", positions[i][j]);
        }
        printf("\n");
    }
}

void recherche_exacte(char mot[]) {
    char net[50];
    nettoyer_mot(mot, net);
    int i = trouver_mot(net);
    if (i != -1) {
        printf("\nMot trouvé : %s | Occurrences : %d | Longueur : %d | Positions : ", mots[i], occurrences[i], longueurs[i]);
        for (int j = 0; j < nb_positions[i]; j++) {
            printf("%d ", positions[i][j]);
        }
        printf("\n");
    } else {
        printf(" Mot non trouvé.\n");
    }
}

void recherche_partielle(char fragment[]) {
    int i, trouve = 0;
    for (i = 0; i < nb_mots; i++) {
        if (strstr(mots[i], fragment)) {
            printf("%s\n", mots[i]);
            trouve = 1;
        }
    }
    if (!trouve) {
        printf("Aucun mot trouvé.\n");
    }
}

int est_palindrome(char mot[]) {
    int i = 0;
    int j = strlen(mot) - 1;
    while (i < j) {
        if (mot[i] != mot[j]) return 0;
        i++;
        j--;
    }
    return 1;
}

int sont_anagrammes(char a[], char b[]) {
    if (strlen(a) != strlen(b)) return 0;
    int i, count[26] = {0};
    for (i = 0; a[i]; i++) {
        count[a[i] - 'a']++;
        count[b[i] - 'a']--;
    }
    for (i = 0; i < 26; i++) {
        if (count[i] != 0) return 0;
    }
    return 1;
}
void echanger(int i, int j) {
    char tmp_mot[50];
    strcpy(tmp_mot, mots[i]);
    strcpy(mots[i], mots[j]);
    strcpy(mots[j], tmp_mot);

    int tmp_occ = occurrences[i];
    occurrences[i] = occurrences[j];
    occurrences[j] = tmp_occ;

    int tmp_len = longueurs[i];
    longueurs[i] = longueurs[j];
    longueurs[j] = tmp_len;

    int tmp_pos[100];
    int k;
    for (k = 0; k < 100; k++) {
        tmp_pos[k] = positions[i][k];
        positions[i][k] = positions[j][k];
        positions[j][k] = tmp_pos[k];
    }

    int tmp_nb_pos = nb_positions[i];
    nb_positions[i] = nb_positions[j];
    nb_positions[j] = tmp_nb_pos;
}

void trier_alphabetiquement() {
    int i, j;
    for (i = 0; i < nb_mots - 1; i++) {
        for (j = i + 1; j < nb_mots; j++) {
            if (strcmp(mots[i], mots[j]) > 0) {
                echanger(i, j);
            }
        }
    }
    printf("Tri alphabétique effectué.\n");
    afficher_dictionnaire();
}

void trier_par_frequence() {
    int i, j;
    for (i = 0; i < nb_mots - 1; i++) {
        for (j = i + 1; j < nb_mots; j++) {
            if (occurrences[i] < occurrences[j]) {
                echanger(i, j);
            }
        }
    }
    printf("Tri par fréquence effectué.\n");
    afficher_dictionnaire();
}

void trier_par_longueur() {
    int i, j;
    for (i = 0; i < nb_mots - 1; i++) {
        for (j = i + 1; j < nb_mots; j++) {
            if (longueurs[i] > longueurs[j]) {
                echanger(i, j);
            }
        }
    }
    printf("Tri par longueur effectué.\n");
    afficher_dictionnaire();
}

void afficher_statistiques() {
    int i;
    int total = 0, total_longueur = 0;
    int max_occ = 0, max_len = 0, min_len = 999;
    char mot_plus_frequent[50];
    char mot_plus_long[50];
    char mot_plus_court[50];

    for (i = 0; i < nb_mots; i++) {
        total += occurrences[i];
        total_longueur += longueurs[i] * occurrences[i];

        if (occurrences[i] > max_occ) {
            max_occ = occurrences[i];
            strcpy(mot_plus_frequent, mots[i]);
        }

        if (longueurs[i] > max_len) {
            max_len = longueurs[i];
            strcpy(mot_plus_long, mots[i]);
        }

        if (longueurs[i] < min_len) {
            min_len = longueurs[i];
            strcpy(mot_plus_court, mots[i]);
        }
    }

    printf("\n Statistiques :\n");
    printf("Total de mots : %d\n", total);
    printf("Mots uniques : %d\n", nb_mots);
    printf("Longueur moyenne : %.2f\n", (float)total_longueur / total);
    printf("Mot le plus fréquent : %s (%d fois)\n", mot_plus_frequent, max_occ);
    printf("Mot le plus long : %s (%d lettres)\n", mot_plus_long, max_len);
    printf("Mot le plus court : %s (%d lettres)\n", mot_plus_court, min_len);
}

void analyses() {
    int i, j;
    printf("\n Palindromes :\n");
    for (i = 0; i < nb_mots; i++) {
        if (est_palindrome(mots[i])) {
            printf("%s\n", mots[i]);
        }
    }

    printf("\n Anagrammes :\n");
    for (i = 0; i < nb_mots; i++) {
        for (j = i + 1; j < nb_mots; j++) {
            if (sont_anagrammes(mots[i], mots[j])) {
                printf("%s ↔ %s\n", mots[i], mots[j]);
            }
        }
    }

    printf("\n️ Nuage de mots :\n");
    for (i = 0; i < nb_mots; i++) {
        printf("%-15s: ", mots[i]);
        for (j = 0; j < occurrences[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    int choix;
    char texte[2000];
    char mot[50];

    do {
        printf("\n-*-*-*-*-*-* MENU *-*-*-*-*-*-\n");
        printf("1. Saisir texte et analyser \n");
        printf("2. Afficher dictionnaire \n");
        printf("3. Rechercher mot exact \n");
        printf("4. Rechercher mot partiel  \n");
        printf("5. Statistiques globales    \n");
        printf("6. Analyses   \n");
        printf("7. Trier les mots \n");
        printf("8. Quitter\n");

        printf("-choix : ");
        scanf("%d", &choix);
        getchar(); 

        if (choix == 1) {
            printf("Entrez le texte :");
            fgets(texte, sizeof(texte), stdin);
            analyser_texte(texte);
        } else if (choix == 2) {
            afficher_dictionnaire();
        } else if (choix == 3) {
            printf("Mot à rechercher : ");
            fgets(mot, sizeof(mot), stdin);
            mot[strcspn(mot, "\n")] = '\0';
            recherche_exacte(mot);
        } else if (choix == 4) {
            printf("Fragment à rechercher : ");
            fgets(mot, sizeof(mot), stdin); 
            mot[strcspn(mot, "\n")] = '\0';
            recherche_partielle(mot);
        } else if (choix == 5) {
            afficher_statistiques();
        } else if (choix == 6) {
            analyses();
        } else if (choix == 7) {
    int tri_choix;
    printf("1. Tri alphabétique\n");
    printf("2. Tri par fréquence (décroissante)\n");
    printf("3. Tri par longueur (croissante)\n");
    printf("Votre choix : ");
    scanf("%d", &tri_choix);
    getchar(); 

    if (tri_choix == 1) {
        trier_alphabetiquement();
    } else if (tri_choix == 2) {
        trier_par_frequence();
    } else if (tri_choix == 3) {
        trier_par_longueur();
    } else {
        printf("Choix de tri invalide.\n");
    }
     }else if (choix == 8) {
    printf(" Fin du programme.\n");
} else {
    printf("Choix invalide.\n");
} 
}while (choix != 8);




     return 0;
}
