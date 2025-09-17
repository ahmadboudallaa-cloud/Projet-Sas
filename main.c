#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT 2000
#define MAX_WORDS 500
#define MAX_WORD_LEN 50
#define MAX_POSITIONS 100

// Tableaux pour stocker les infos
char mots[MAX_WORDS][MAX_WORD_LEN];
int occurrences[MAX_WORDS];
int longueurs[MAX_WORDS];
int positions[MAX_WORDS][MAX_POSITIONS];
int nb_positions[MAX_WORDS];
int nb_mots = 0;

// Convertir un mot en minuscules et enlever la ponctuation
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

// Chercher si un mot existe déjà
int trouver_mot(char mot[]) {
    int i;
    for (i = 0; i < nb_mots; i++) {
        if (strcmp(mots[i], mot) == 0) {
            return i;
        }
    }
    return -1;
}

// Ajouter un mot ou incrémenter son occurrence
void ajouter_mot(char mot[], int position) {
    int index = trouver_mot(mot);
    if (index != -1) {
        occurrences[index]++;
        positions[index][nb_positions[index]] = position;
        nb_positions[index]++;
    } else {
        strcpy(mots[nb_mots], mot);
        occurrences[nb_mots] = 1;
        longueurs[nb_mots] = strlen(mot);
        positions[nb_mots][0] = position;
        nb_positions[nb_mots] = 1;
        nb_mots++;
    }
}

// Analyse du texte
void analyser_texte(char texte[]) {
    nb_mots = 0;
    int i = 0, j = 0, pos = 1;
    char mot_tmp[MAX_WORD_LEN];
    char mot_nettoye[MAX_WORD_LEN];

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

    // Dernier mot
    if (j > 0) {
        mot_tmp[j] = '\0';
        nettoyer_mot(mot_tmp, mot_nettoye);
        if (strlen(mot_nettoye) > 0) {
            ajouter_mot(mot_nettoye, pos);
        }
    }

    printf(" Texte analysé.\n");
}

// Afficher le dictionnaire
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

// Rechercher mot exact
void recherche_exacte(char mot[]) {
    char net[MAX_WORD_LEN];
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

// Rechercher mot partiel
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

// Vérifier si un mot est un palindrome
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

// Vérifier si deux mots sont anagrammes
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
void trier_mots() {
    int i, j;
    for (i = 0; i < nb_mots - 1; i++) {
        for (j = i + 1; j < nb_mots; j++) {
            if (strcmp(mots[i], mots[j]) > 0) {
                // Échanger mots
                char temp_mot[MAX_WORD_LEN];
                strcpy(temp_mot, mots[i]);
                strcpy(mots[i], mots[j]);
                strcpy(mots[j], temp_mot);

                // Échanger occurrences
                int temp_occ = occurrences[i];
                occurrences[i] = occurrences[j];
                occurrences[j] = temp_occ;

                // Échanger longueurs
                int temp_len = longueurs[i];
                longueurs[i] = longueurs[j];
                longueurs[j] = temp_len;

                // Échanger nb_positions
                int temp_nb_pos = nb_positions[i];
                nb_positions[i] = nb_positions[j];
                nb_positions[j] = temp_nb_pos;

                // Échanger positions (tableaux)
                int temp_positions[MAX_POSITIONS];
                memcpy(temp_positions, positions[i], sizeof(int) * MAX_POSITIONS);
                memcpy(positions[i], positions[j], sizeof(int) * MAX_POSITIONS);
                memcpy(positions[j], temp_positions, sizeof(int) * MAX_POSITIONS);
            }
        }
    }
}


// Afficher statistiques simples
void afficher_statistiques() {
    int i;
    int total = 0, total_longueur = 0;
    int max_occ = 0, max_len = 0, min_len = 999;
    char mot_plus_frequent[MAX_WORD_LEN];
    char mot_plus_long[MAX_WORD_LEN];
    char mot_plus_court[MAX_WORD_LEN];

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

// Analyses : palindromes, anagrammes, nuage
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

// --------- MAIN ---------
int main() {
    int choix;
    char texte[MAX_TEXT];
    char mot[MAX_WORD_LEN];

    do {
        printf("\n-*-*-*-*-*-* MENU *-*-*-*-*-*-\n");
        printf("1. Saisir texte et analyser \n");
        printf("2. Afficher dictionnaire \n");
        printf("3. Rechercher mot exact \n");
        printf("4. Rechercher mot partiel  \n");
        printf("5. Statistiques globales    \n");
        printf("6. Analyses   \n");
        printf("7. Trier mots par ordre alphabétique \n");
        printf("8. Quitter\n");

        printf("-choix : ");
        scanf("%d", &choix);
        getchar(); // Pour lire le \n

        if (choix == 1) {
            printf("Entrez le texte (max %d caractères) :\n", MAX_TEXT);
            fgets(texte, MAX_TEXT, stdin);
            analyser_texte(texte);
        } else if (choix == 2) {
            afficher_dictionnaire();
        } else if (choix == 3) {
            printf("Mot à rechercher : ");
            fgets(mot, MAX_WORD_LEN, stdin);
            mot[strcspn(mot, "\n")] = '\0';
            recherche_exacte(mot);
        } else if (choix == 4) {
            printf("Fragment à rechercher : ");
            fgets(mot, MAX_WORD_LEN, stdin);
            mot[strcspn(mot, "\n")] = '\0';
            recherche_partielle(mot);
        } else if (choix == 5) {
            afficher_statistiques();
        } else if (choix == 6) {
            analyses();
        } else if (choix == 7) {
    trier_mots();
    printf("Dictionnaire trié par ordre alphabétique.\n");
} else if (choix == 8) {
    printf(" Fin du programme.\n");
} else {
    printf("Choix invalide.\n");
}


    } while (choix != 7);





    return 0;
}
