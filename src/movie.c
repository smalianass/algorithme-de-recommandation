#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "movie.h"


struct film* create_tab_film() {
    struct film* tab_film = malloc(sizeof(struct film) * NFIL);
    if (tab_film == NULL) {
        free(tab_film);
        return NULL;
    }
    return tab_film;
}

struct film init_film() {
    struct film nv;
    nv.taille_struct = 0;
    nv.id_film = -1;
    nv.date_film = -1;
    nv.nb_prsn = 0;
    nv.longueur_titre = 0;

    nv.titre = malloc(sizeof(char) * 100);
    if (nv.titre == NULL) {
        return nv;
    }
    nv.list_prsn_id = malloc(sizeof(int) * PRSN);
    if (nv.list_prsn_id == NULL) {
        free(nv.titre);
        return nv;
    }
    nv.list_prsn_note = malloc(sizeof(int) * PRSN);
    if (nv.list_prsn_note == NULL) {
        free(nv.titre);
        free(nv.list_prsn_id);
        return nv;
    }
    nv.list_prsn_date = malloc(sizeof(char *) * PRSN);
    if (nv.list_prsn_date == NULL) {
        free(nv.titre);
        free(nv.list_prsn_id);
        free(nv.list_prsn_note);
        return nv;
    }

    for (int i = 0; i < PRSN; i++) {
        nv.list_prsn_date[i] = malloc(sizeof(char) * 11);
        if (nv.list_prsn_date[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(nv.list_prsn_date[j]);
            }
            free(nv.list_prsn_id);
            free(nv.list_prsn_note);
            free(nv.titre);
            return nv;
        }
    }
    return nv;
}


void tab_append(struct film *tab_film,int* size_tab, int id) {
    struct film nv = init_film();
    if (nv.titre == NULL || nv.list_prsn_id == NULL || nv.list_prsn_note == NULL || nv.list_prsn_date == NULL) {
        return;
    }
    nv.id_film = id;

    char filename[100];
    if (id < 10) {
        sprintf(filename,"./nf_prize_dataset/download/training_set/mv_000000%d.txt", id);
    } else if (id >= 10 && id < 100) {
        sprintf(filename, "./nf_prize_dataset/download/training_set/mv_00000%d.txt", id);
    } else if (id >= 100 && id < 1000) {
        sprintf(filename, "./nf_prize_dataset/download/training_set/mv_0000%d.txt", id);
    } else if (id >= 1000 && id < 10000) {
        sprintf(filename, "./nf_prize_dataset/download/training_set/mv_000%d.txt", id);
    } else {
        sprintf(filename, "./nf_prize_dataset/download/training_set/mv_00%d.txt", id);
    }

    FILE *in = fopen(filename, "r");
    if (in == NULL) {
        printf("Erreur lors de l'ouverture du fichier : %s", filename);
        exit(1);
    }

    char line[100];
    fgets(line,sizeof(line),in);
    while (fgets(line, sizeof(line), in) != NULL) {
        int id_prsn, rate;
        char date[11];
        sscanf(line, "%d,%d,%10s", &id_prsn, &rate, date);
        nv.list_prsn_id[nv.nb_prsn] = id_prsn;
        nv.list_prsn_note[nv.nb_prsn] = rate;
        strcpy(nv.list_prsn_date[nv.nb_prsn], date);
        nv.nb_prsn++;
    }
    fclose(in);

    FILE *in2 = fopen("./nf_prize_dataset/download/movie_titles.txt", "r");
    if (in2 == NULL) {
        printf("Erreur lors de l'ouverture du fichier movie_titles.txt");
        exit(1);
    }

    while (fgets(line, sizeof(line), in2) != NULL) {
        int date_film, id_film;
        char titre[100];
        sscanf(line, "%d,%d,%99[^\n]", &id_film, &date_film, titre);
        if (id_film == nv.id_film) {
            nv.date_film = date_film;
            strcpy(nv.titre, titre);
            nv.longueur_titre=strlen(titre);
            break;
        }
    }
    fclose(in2);
    nv.taille_struct=sizeof(nv);
    tab_film[*size_tab]=nv;
    *size_tab=*size_tab + 1;
    return;
}

void tab_free(struct film* tab_film, int size_tab) {
    if (tab_film == NULL) {
        return;
    }

    for (int i = 0; i < size_tab; i++) {
        if (tab_film[i].titre != NULL) {
            free(tab_film[i].titre);
        }
        if (tab_film[i].list_prsn_id != NULL) {
            free(tab_film[i].list_prsn_id);
        }
        if (tab_film[i].list_prsn_note != NULL) {
            free(tab_film[i].list_prsn_note);
        }
        if (tab_film[i].list_prsn_date != NULL) {
            for (int j = 0; j < tab_film[i].nb_prsn; j++) {
                if (tab_film[i].list_prsn_date[j] != NULL) {
                    free(tab_film[i].list_prsn_date[j]);
                }
            }
            free(tab_film[i].list_prsn_date);
        }
    }
    free(tab_film);
}



void save_struct(struct film* tab_film, int size_tab, FILE* out) {
    
    if (out == NULL) {
        printf("Erreur en ouvrant le fichier de sortie");
        exit(1);
    }
    
    for (int i = 0; i < size_tab; i++) {
    	
        size_t taille_struct = sizeof(struct film);

        fwrite(&taille_struct, sizeof(size_t), 1, out);
        fwrite(&tab_film[i].id_film, sizeof(int), 1, out);
        fwrite(&tab_film[i].date_film, sizeof(int), 1, out);
        fwrite(&tab_film[i].nb_prsn, sizeof(int), 1, out);
        fwrite(&tab_film[i].longueur_titre, sizeof(size_t), 1, out);
        fwrite(tab_film[i].titre, sizeof(char), tab_film[i].longueur_titre + 1, out);
        fwrite(tab_film[i].list_prsn_id, sizeof(int), tab_film[i].nb_prsn, out);
        fwrite(tab_film[i].list_prsn_note, sizeof(int), tab_film[i].nb_prsn, out);
        for (int j = 0; j < tab_film[i].nb_prsn; j++) {
            fwrite(tab_film[i].list_prsn_date[j], sizeof(char), 10, out);

        }
    }
    
}

struct film* film_construit(int id, FILE* in) {
    if (in == NULL) {
        printf("Problème avec le fichier dans film_construit\n");
        return NULL;
    }

    struct film* nv = malloc(sizeof(struct film));
    if (nv == NULL) {
        printf("Problème d'allocation mémoire pour struct film dans film_construit\n");
        return NULL;
    }

    while (fread(&nv->taille_struct, sizeof(size_t), 1, in) == 1) {
   
        fread(&nv->id_film, sizeof(int), 1, in);
        if (nv->id_film == id) {
            fread(&nv->date_film, sizeof(int), 1, in);
            fread(&nv->nb_prsn, sizeof(int), 1, in);
            fread(&nv->longueur_titre, sizeof(size_t), 1, in);

            nv->titre = malloc(sizeof(char) * (nv->longueur_titre + 1));
            if (nv->titre == NULL) {
                printf("Problème d'allocation mémoire pour nv->titre dans film_construit\n");
                free(nv);
                return NULL;
            }

            nv->list_prsn_id = malloc(sizeof(int) * nv->nb_prsn);
            nv->list_prsn_note = malloc(sizeof(int) * nv->nb_prsn);
            nv->list_prsn_date = malloc(sizeof(char*) * nv->nb_prsn);
            if (nv->list_prsn_id == NULL || nv->list_prsn_note == NULL || nv->list_prsn_date == NULL) {
                printf("Problème d'allocation mémoire pour les listes dans film_construit\n");
                free(nv->titre);
                free(nv->list_prsn_id);
                free(nv->list_prsn_note);
                free(nv);
               
                return NULL;
            }
 
            for (int i = 0; i < nv->nb_prsn; i++) {
                nv->list_prsn_date[i] = malloc(sizeof(char) * 11);
                if (nv->list_prsn_date[i] == NULL) {
                    printf("Problème d'allocation mémoire pour nv->list_prsn_date dans film_construit\n");
                    for (int j = 0; j < i; j++) {
                        free(nv->list_prsn_date[j]);
                    }
                    free(nv->titre);
                    free(nv->list_prsn_id);
                    free(nv->list_prsn_note);
                    free(nv);
                    return NULL;
                }
            }

            fread(nv->titre, sizeof(char), nv->longueur_titre + 1, in);
            fread(nv->list_prsn_id, sizeof(int), nv->nb_prsn, in);
            fread(nv->list_prsn_note, sizeof(int), nv->nb_prsn, in);
            for (int i = 0; i < nv->nb_prsn; i++) {
                fread(nv->list_prsn_date[i], sizeof(char), 10, in);
            }

            return nv;
        } else {
            fseek(in, nv->taille_struct - sizeof(size_t), SEEK_CUR);
        }
    } 
    free(nv);
    return NULL;
}


