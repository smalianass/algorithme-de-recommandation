#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "movie.h"
#include "person.h"
#include "stat.h"
#include "para.h"
#include "parse.h"

int main(int argc, char** argv) {
    int time = 0;
    clock_t start = clock();

    FILE* file = stdout;
    FILE* bin = fopen("bin/enregistrement.bin", "rb");

    if (bin == NULL) {
        bin = fopen("bin/enregistrement.bin", "ab");
        if (bin == NULL) {
            perror("Erreur dans l'ouverture ou la création du fichier enregistrement.bin");
            exit(EXIT_FAILURE);
        }
        parser(bin);
        bin = fopen("bin/enregistrement.bin", "rb");
    }

    FILE* temporaire = fopen("bin/temporaire.bin", "wb");

    if (temporaire == NULL) {
        perror("Erreur dans l'ouverture ou la création du fichier temporaire.bin");
        exit(EXIT_FAILURE);
    }

    fclose(temporaire);

    temporaire = fopen("bin/temporaire.bin", "ab+");

    if (temporaire == NULL) {
        perror("Erreur dans l'ouverture ou la création du fichier temporaire.bin");
        exit(EXIT_FAILURE);
    }

    int c_y = 0, c_er = 0, c_te = 0, c_e_e = 0, c_de = 0, c_b = 0, c_e = 0, c_r = 0;
    check_option(argc, argv, &time, &file, bin, temporaire, &c_er, &c_y, &c_te, &c_e_e, &c_de, &c_b, &c_e, &c_r);
    temporaire = fopen("bin/temporaire.bin", "rb");
    stati(temporaire, file, &c_y);

    clock_t end = clock();

    if (time) {
        double elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("Le temps écoulé est de %f secondes.\n", elapsed_time);
    }

    fclose(file);
    fclose(temporaire);
    fclose(bin);

    return 0;
}
