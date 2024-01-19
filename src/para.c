#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>
#include <time.h>
#include "movie.h"
#include "person.h"
#include "para.h"




void folder(char* optarg,FILE* enregistrement,FILE* temporaire,FILE** file,int* c_er,int* c_te,int *time,int* c_e_e,int* c_de,int* c_b, int* c_e){
	if (optarg == NULL) {
		printf("erreur folder");		
         	exit(1);
        }
        
    
        *file = fopen(optarg, "w");
        if (file==NULL){
        	printf("fichier inexistant");
        	exit(1);
        }
        if(!(*time)){
		if(!(*c_te) && !(*c_de) && !(*c_b) && !(*c_e_e) && !(*c_e)){
			if ( (*c_er)){
				for (int i=1;i<NFIL;i++){
					struct film* nv = film_construit(i,enregistrement);
					save_struct(nv,1,temporaire);
					tab_free(nv,1);
				}
			}
        	}
        }
        return;
}


void limite(char* optarg,FILE* enregistrement,FILE* temporaire,int* c_te){
	if (optarg == NULL){
		printf("erreur pour la limite");
        	exit(1);
        }
        
	int an=-100;
	int mois=-100;
	int jour=-100;
	sscanf(optarg, "%d-%d-%d", &an, &mois, &jour);
	if(*c_te){
        for (int i=1;i<NFIL;i++){
        	struct film* nv=film_construit(i,enregistrement);
        	
        	for (int j = 0; j < nv->nb_prsn; j++){
                	int mois_rate=-100;
                        int an_rate=-100;
                        int jour_rate=-100;
                        if (nv->list_prsn_date[j]!=NULL){
                        	
		                if(sscanf(nv->list_prsn_date[j], "%d-%d-%d", &an_rate, &mois_rate, &jour_rate)!=3){
		                	sscanf(nv->list_prsn_date[j], "%d,%d,%d", &an_rate, &mois_rate, &jour_rate);
		                }
		                if (an_rate > an){
		                    nv->list_prsn_id[j] = -1;
		                }
		                if (an_rate == an){
		                    if (mois_rate > mois) {
		                        nv->list_prsn_id[j] = -1;
		                    }else if (mois_rate==mois){
		                   	if (jour_rate > jour){
		                            nv->list_prsn_id[j] = -1;
		                           
		                         }
		                     }             
		           	 }
		        }
                }
                save_struct(nv,1,temporaire);
                tab_free(nv,1);
	   }
	}
	return;
}

void film_id(char* optarg,FILE* enregistrement,FILE* temporaire,int* c_y){
    if (optarg == NULL) {
        printf("Film inexistant");
        exit(1);
    }

   

    int film_id;
    sscanf(optarg, "%d", &film_id);
    *c_y = film_id;

    for (int i = 1; i < NFIL; i++) {
        struct film* choisis = film_construit(i, enregistrement);
        save_struct(choisis, 1, temporaire);
        tab_free(choisis,1);
    }

    

    return;
}


void garde(char* optarg,FILE* enregistrement,FILE* temporaire){
    if (optarg == NULL) {
        printf("aucune chosxe a ignorer");
        exit(1);
    }
    
    char* filename=malloc(sizeof(char)*50);
    if (sscanf(optarg, "%s", filename) != 1) {
        printf("erreur d'argument");
        exit(1);
    }
   

   int client_X;
   int compteur=0;
  
   int compt[NFIL];
   while (fscanf(enregistrement,"%d",&client_X)==1){
        compt[compteur]=client_X;
        compteur++;
	
	}
	
    for (int i=1;i<NFIL;i++){
    	
	struct film *nv=film_construit(i,enregistrement);
	for (int j = 0; j < nv->nb_prsn; j++) {
            int vip=0;
            for (int m = 0; m < compteur; m++)
            {	
		if (nv->list_prsn_id[j] == compt[m]){
			
                   	vip++; 
                   	
		 }		
	    	}	   
 	   if(vip){continue;}
 	   nv->list_prsn_id[j]=-1;
 	   	
           
            }
        
	 save_struct(nv,1,temporaire);
	 tab_free(nv,1);
	    }

   
    return;
}

void ban(char* optarg,FILE* enregistrement,FILE* temporaire) {
    if (optarg == NULL) {
        printf("Problème pour les ban");
        exit(1);
    }

   
          

    int client_ignorer;
    sscanf(optarg,"%d", &client_ignorer);

    for (int i = 1; i < NFIL; i++) {
        struct film* nv = film_construit(i, enregistrement);
        if(nv==NULL){continue;}
        if (nv != NULL) {
            for (int j = 0; j < nv->nb_prsn; j++) {
                if (nv->list_prsn_id[j] == client_ignorer) {
                    nv->list_prsn_id[j] = -1;
                    nv->nb_prsn--;
                }
            }
            
            save_struct(nv, 1, temporaire);
            tab_free(nv, 1);
        }
    }

    

        
    }



         

void min_film(char* optarg,FILE* enregistrement,FILE* temporaire){
	
    if (optarg==NULL){
		printf("problème pour le minimum de film");
		exit(1);
	}	
             	
          
           
            		
    table tableau;
    init_table(&tableau);


    for (int i=1; i < NFIL ; i++) {
    	
        struct film* nv= film_construit(i, enregistrement);
        if(nv==NULL){
        	continue;
        }
        if (nv!= NULL) {
            for (int j = 0; j < nv->nb_prsn; j++) {
                int id = nv->list_prsn_id[j];
                if (id > 0 && id <= MAX_PERSONNE) {
                    changer_table(&tableau, id);
                } /*else {
                    printf("Erreur : ID de personne invalide\n");
                    exit(1);
                }*/
            }

            int min_film;
            sscanf(optarg, "%d", &min_film);

            int compteur_ignores = 0;
            for (int j = 0; j < nv->nb_prsn; j++) {
                int id = nv->list_prsn_id[j];
                if (id > 0 && id <= MAX_PERSONNE) {
                    personne* une_personne = obtenir_element(&tableau, id);
                    if (une_personne != NULL && une_personne->nb_film < min_film) {
                        nv->list_prsn_id[j] = -1;
                        compteur_ignores++;
                    }
                }
            }

            nv->nb_prsn -= compteur_ignores;
            save_struct(nv, 1, temporaire);
            tab_free(nv,1);
        }else {
            
            printf("Erreur : Film %d non trouvé\n",i);
            exit(1);
        }
    }

    free_table(&tableau);
   
}


         
int check_option(int argc, char **argv,int *time,FILE** file,FILE* enregistrement,FILE* temporaire,int* c_er,int*c_y,int* c_te, int* c_e_e,int* c_de,int* c_b,int* c_e,int* c_r){
    struct option long_opt[] = {
        {"folder", 1, NULL, 'f'},
        {"limite", 1, NULL, 'l'},
        {"film", 1, NULL, 's'},
        {"client", 2, NULL, 'c'},
        {"BAD REVIEWERS pe", 2, NULL, 'b'},
        {"elite", 2, NULL, 'e'},
        
        {"temps", 0, NULL, 't'},
        {NULL, 0, NULL, 0}  
    };
    int opt;
    int index_opt;
    
   

    while ((opt = getopt_long(argc, argv, "f:l:s:c:b:e:r:t", long_opt, &index_opt)) != -1) {
        switch (opt) {
            case 'f':
                *c_er = 1;
                
                folder(optarg,enregistrement,temporaire,file,c_er,c_te,time,c_e_e,c_de,c_b, c_e);
                break;
            case 'l':
                
                *c_te = 1;
                limite(optarg,enregistrement,temporaire,c_te);
                break;
            case 's':
                
                *c_e_e = 1;
                film_id(optarg,enregistrement,temporaire,c_y);
                break;
            case 'c':
                
                *c_de = 1;
                garde(optarg,enregistrement,temporaire);
                
                break;
            case 'b':
                
                *c_b = 1;
                ban(optarg,enregistrement,temporaire);
                
                break;
            case 'e':
                
                *c_e=1;
                min_film(optarg,enregistrement,temporaire);
                break;

            case 't':
                
                *time = 1;
                if (!(*c_te) && !(*c_b) && !(*c_e_e) && !(*c_de)) {
                    for (int i = 1; i < NFIL; i++) { // Par défaut si make -t seulement
                        struct film* nv = film_construit(i, enregistrement);
                        save_struct(nv, 1, temporaire);
                    }
                }
                break;
            default:
                break;
        }
    }

    return 0;
}






