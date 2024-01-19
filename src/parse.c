#include <stdio.h>
#include <stdlib.h>
#include "movie.h"
#include "parse.h"

void parser(FILE* out) {
    if (out == NULL) {
        fprintf(stderr, "Erreur : Fichier inexistant dans parser()\n");
        exit(EXIT_FAILURE);
    }

    struct film* tab_film = create_tab_film();
    int compt = 1;
    int size_tab = 0;

    while (compt <= NFIL) {  
        tab_append(tab_film, &size_tab, compt);

        compt++;

        if (compt % 10 == 0 || compt > NFIL) {  
            
            save_struct(tab_film, size_tab, out);
            tab_free(tab_film, size_tab);

            if (compt <= NFIL) {  
                tab_film = create_tab_film();
                size_tab = 0;
            }
        }
    }

    return;
}

