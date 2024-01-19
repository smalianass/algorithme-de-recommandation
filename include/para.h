#ifndef PARAMETRE_H
#define PARAMETRE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>
#include <time.h>
#include "movie.h"
#include "person.h"





void folder(char* optarg,FILE* bin,FILE* stat,FILE** file,int* c_er,int* c_te,int *time,int* c_e_e,int* c_de,int* c_b, int* c_e); 


void limite(char* optarg,FILE* bin,FILE* stat,int* c_te);  


void film_id(char* optarg,FILE* bin,FILE* stat,int* c_y); 


void garde(char* optarg,FILE* bin,FILE* stat); 


void ban(char* optarg,FILE* bin,FILE* stat); 


void min_film(char* optarg,FILE* bin,FILE* stat);





int check_option(int argc, char **argv,int *time,FILE** file,FILE* bin,FILE* stat,int* c_er,int*c_y,int* c_te, int* c_e_e,int* c_de,int* c_b,int* c_e,int* c_r);

#endif




