#ifndef PERSONNE_H
#define PERSONNE_H
#include <stdio.h>
#include <stdlib.h>
#include "movie.h"

#define MAX_PERSONNE  2649429




typedef struct {
	int id_prsn; 
	int nb_film; 
} personne;

typedef struct{
	personne** personnes; 
} table;


void init_table(table* table); 

void changer_table(table* table,int id);

personne* obtenir_element(table* table,int id);

void free_table(table* table);

#endif

