#ifndef FILM_H
#define FILM_H
#include <stdio.h>
#include <stdlib.h>

#define PRSN 480189
#define NFIL 20//17770


struct film {
    size_t taille_struct; 
    int id_film; 
    int date_film; 
    int nb_prsn; 
    size_t longueur_titre; 
    char* titre; 
    int* list_prsn_id; 
    int* list_prsn_note;  
    char** list_prsn_date;
};



struct film* create_tab_film();

struct film init_film();

void tab_append(struct film* tab, int* nb_film, int id);

void tab_free(struct film* tab_film, int size_tab);




void save_struct(struct film* tab_film, int size_tab, FILE* out);


struct film* film_construit(int id, FILE* in);

#endif



