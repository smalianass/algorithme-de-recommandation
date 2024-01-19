#include <stdio.h>
#include <stdlib.h>
#include "person.h"
#include "movie.h"



void init_table(table* tableau) {
    tableau->personnes = calloc(MAX_PERSONNE, sizeof(personne*));
    if (tableau->personnes == NULL) {
        printf("Erreur d'allocation mémoire pour init_table\n");
        exit(1);
    }
}

void changer_table(table* tableau, int id) {
    if (id > 0 && id <= MAX_PERSONNE) {
        if (tableau->personnes[id - 1] == NULL) {
            personne* new_personne = malloc(sizeof(personne));
            if (new_personne == NULL) {
                printf("Erreur d'allocation mémoire pour changer_table\n");
                exit(1);
            }
            new_personne->id_prsn = id;
            new_personne->nb_film = 1;
            tableau->personnes[id - 1] = new_personne;
        } else {
            tableau->personnes[id - 1]->nb_film++;
        }
    } else {
        printf("Erreur : ID de personne invalide dans changer_table\n");
        exit(1);
    }
}

personne* obtenir_element(table* tableau, int id) {
    if (id > 0 && id <= MAX_PERSONNE) {
        if (tableau->personnes[id - 1] == NULL) {
            printf("Erreur : ID de personne non trouvé dans obtenir_element\n");
            exit(1);
        } else {
            return tableau->personnes[id - 1];
        }
    } else {
        printf("Erreur : ID de personne invalide dans obtenir_element\n");
        exit(1);
    }
}

void free_table(table* tableau) {
    if (tableau != NULL) {
        for (int i = 0; i < MAX_PERSONNE; i++) {
            if (tableau->personnes[i] != NULL) {
                free(tableau->personnes[i]);
                tableau->personnes[i] = NULL;
            }
        }
        free(tableau->personnes);
        tableau->personnes = NULL;
    }
}


