#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "movie.h"
#include "person.h"
#include "stat.h"

void stati(FILE* temporaire, FILE* out, int* c_y) {
    if (temporaire == NULL || out == NULL) {
        perror("Erreur de fichier d'entrée/sortie");
        exit(EXIT_FAILURE);
    }

    fprintf(out, "=====================================================================================================================\n");
    fprintf(out, " Titre                                                                                      Moyenne  \n");
    fprintf(out, "=====================================================================================================================\n");

    for (int i = 1; i < NFIL; i++) {
        struct film* nouveau_film = film_construit(i, temporaire);

        if (nouveau_film != NULL) {
            float moyenne = 0.0;
            int compt = 0;
            float stock = 0.0;

            if (*c_y && i != *c_y) {
                tab_free(nouveau_film, 1);
                continue;
            }

            for (int j = 0; j < nouveau_film->nb_prsn; j++) {
                if (nouveau_film->list_prsn_id[j] > 0) {
                    stock += nouveau_film->list_prsn_note[j];
                    compt++;
                }
            }

            if (compt > 0) {
                moyenne = stock / compt;
                fprintf(out, " %-45s                                              %-23.5f \n", nouveau_film->titre, moyenne);
            }

            tab_free(nouveau_film, 1);
        }
    }

    fprintf(out, "=====================================================================================================================\n");
}

