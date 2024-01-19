#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/date.h"
#include "../include/note.h"

#define LONGUEUR_MAX_LIGNE 300

float* moynote(const char* nm) {
    char line[LONGUEUR_MAX_LIGNE];
    float* t = malloc(2* sizeof(float));
    FILE* input = fopen(nm, "r");

    if (input == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nm);
        exit(EXIT_FAILURE);
    }

    float s = 0;
    float n = 0;

    while (fgets(line, sizeof(line), input) != NULL) {
        int id;
        char nom[1000];
        int note;

        if (sscanf(line, "%d,%d,%[^\n]", &id, &note, nom) == 3) {
            n = n + 1;
            s = s + note;
        }
    }

    fclose(input);
    float p = (n != 0) ? s / n : 0.0;
    t[0] = n;
    t[1] = p;

    return t;
}
float variance(const char* fich){
   char line[LONGUEUR_MAX_LIGNE];
   FILE* input = fopen(fich, "r");

    if (input == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", fich);
        exit(EXIT_FAILURE);
    }
    float e;
    float s=0;
    float* a=moynote(fich);
    while (fgets(line, sizeof(line), input) != NULL) {
        int id;
        char nom[1000];
        int note;
        if (sscanf(line, "%d,%d,%[^\n]", &id, &note, nom) == 3) {
             s=s+((note-a[1])*(note-a[1]));
        }
     }
     fclose(input);
     e=s/a[0];
     free(a);
     return e;
    }
     
int compardate(date dat1, date dat2) {
    if (dat1.annee > dat2.annee) {
        return 1;
    } else if (dat1.annee < dat2.annee) {
        return 0;
    } else {
        if (dat1.mois > dat2.mois) {
            return 1;
        } else if (dat1.mois < dat2.mois) {
            return 0;
        } else {
            return (dat1.jour >= dat2.jour);
        }
    }
}

date* remplirdate(const char* u, const char* v) {
    int jour, mois, annee;
    date* dat = malloc(2 * sizeof(date));

    sscanf(u, "%d-%d-%d", &annee, &mois, &jour);
    dat[0].jour = jour;
    dat[0].mois = mois;
    dat[0].annee = annee;

    sscanf(v, "%d-%d-%d", &annee, &mois, &jour);
    dat[1].jour = jour;
    dat[1].mois = mois;
    dat[1].annee = annee;

    return dat;
}

void libererNoteArray(note* array, int size) {
    for (int i = 0; i < size; i++) {
        free(array[i].date);
    }
    free(array);
}

int nbrremplirnote(const char* datez, int idd) {
    char line[LONGUEUR_MAX_LIGNE];
    int z = 0;
    char buffer[58];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", idd);
    FILE* input = fopen(buffer, "r");

    if (input == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", buffer);
        exit(EXIT_FAILURE);
    }

    int id;
    int note;
    char datee[11];

    // Compte du nombre de films correspondant à la date
    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){;
          date* chef = remplirdate(datee, datez);
          int a = compardate(chef[0], chef[1]);
          if (a == 1) {
            z = z + 1;
        }
       }
    }
    fclose(input);

    return z;
}

note* remplirnote(const char* datez, int idd) {
    int z;
    char buffer[58];
    z = nbrremplirnote(datez, idd);
    note* filmeee = calloc(z, sizeof(note));
    char line[LONGUEUR_MAX_LIGNE];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", idd);
    FILE* input = fopen(buffer, "r");
    int id;
    int note;
    char datee[11];
        int i=0;
        while (fgets(line, sizeof(line), input) != NULL) {
            if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){;
              date* chef = remplirdate(datee, datez);
              int a = compardate(chef[0], chef[1]);
              if (a == 1) {
                filmeee[i].id = id;
                filmeee[i].note = note;
                filmeee[i].date = strdup(datee);
                i=i+1;
            }
          }
        }
    

    fclose(input);

    return filmeee;
}
int nbrrnote(int idd1, int idd2, int idd) {
    char line[LONGUEUR_MAX_LIGNE];
    int z = 0;
    char buffer[58];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", idd);
    FILE* input = fopen(buffer, "r");

    if (input == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", buffer);
        exit(EXIT_FAILURE);
    }

    int id;
    int note;
    char datee[11];

    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
            if(id==idd1 || id==idd2){
                 z=z+1;
            }
        }
    }
    fclose(input);
    return z;
}

note* rnote(int idd1, int idd2, int idd) {
    int z;
    char buffer[58];
    z = nbrrnote(idd1, idd2, idd);
    note* filmee = calloc(z, sizeof(note));
    char line[LONGUEUR_MAX_LIGNE];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", idd);
    FILE* input = fopen(buffer, "r");
    int id;
    int note;
    char datee[11];
    int i=0;

    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
            if(id==idd1 || id==idd2){
                filmee[i].id = id;
                filmee[i].note = note;
                filmee[i].date = strdup(datee);
                i=i+1;
            }
        }
    }

    fclose(input);
    return filmee;
}
int nbrclient(int idd1,int idd) {
    char line[LONGUEUR_MAX_LIGNE];
    int z = 0;
    char buffer[58];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", idd);
    FILE* input = fopen(buffer, "r");

    if (input == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", buffer);
        exit(EXIT_FAILURE);
    }

    int id;
    int note;
    char datee[11];

    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
            if(id!=idd1){
                 z=z+1;
            }
        }
    }
    fclose(input);
    return z;
}
note* rclient(int idd1,int idd) {
    int z;
    char buffer[58];
    z = nbrclient(idd1,idd);
    note* filmmee = calloc(z, sizeof(note));
    char line[LONGUEUR_MAX_LIGNE];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", idd);
    FILE* input = fopen(buffer, "r");
    int id;
    int note;
    char datee[11];
    int i=0;

    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
            if(id!=idd1){
                filmmee[i].id = id;
                filmmee[i].note = note;
                filmmee[i].date = strdup(datee);
                i=i+1;
            }
        }
    }

    fclose(input);
    return filmmee;
}
int comptefilm(int idd){
    char line[LONGUEUR_MAX_LIGNE];
    char buffer[58];
    int z=0;
    for(int i=1;i<=17700;i++){
     sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", i);
     FILE* input = fopen(buffer, "r");
     int id;
     int note;
     char datee[11];
      while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
           if(id==idd){
              z=z+1;
           }
         }
      }
      fclose(input);
     }

    return z;
}

    
int voteclient(int nbrfilm,int min) {
    int z;
    char buffer[58];
    char line[LONGUEUR_MAX_LIGNE];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", nbrfilm);
    FILE* input = fopen(buffer, "r");
    int id;
    int note;
    char datee[11];
    int i=0;

    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
            z=comptefilm(id);
            if(z>=min){
               i=i+1;
            }
           }
         }
         fclose(input);
         return i;
}
note* rvoteclient(int nbrfilm,int min) {
    int z;
    int s;
    char buffer[58];
    z = voteclient(nbrfilm,min);
    note* filmme = calloc(z, sizeof(note));
    char line[LONGUEUR_MAX_LIGNE];
    sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", nbrfilm);
    FILE* input = fopen(buffer, "r");
    int id;
    int note;
    char datee[11];
    int i=0;

    while (fgets(line, sizeof(line), input) != NULL) {
        if(sscanf(line, "%d,%d,%[^\n]", &id, &note, datee)==3){
            s=comptefilm(id);
            if(s>=min){
                filmme[i].id = id;
                filmme[i].note = note;
                filmme[i].date = strdup(datee);
                i=i+1;
            }
           }
          }
          fclose(input);
          return filmme;
 }
 float extrdate(float idd){
   char line[LONGUEUR_MAX_LIGNE];
   float p;
   FILE* input = fopen("../nf_prize_dataset/download/movie_titles.txt", "r");
   if (input==NULL){
   	printf("erreur extrdate");
   	exit(1);
   }
     while (fgets(line, sizeof(line), input) != NULL) {
        float id;
        char nom[1000];
        float date;
      
        if (sscanf(line, "%f,%f,%[^\n]", &id, &date, nom) == 3) {
             if(id==idd){
                p=date;
                break;
              }
        }
       }
       fclose(input);
       return p;
      }
float dist(int id1,int id2){
   float t1[4];
   float t2[4];
   char buffer1[5120];
   sprintf(buffer1, "../nf_prize_dataset/download/training_set/mv_%07d.txt", id1);
   
   float* a = moynote(buffer1);
   
   float var1=variance(buffer1);
   
   float date1=extrdate(id1);
   
   t1[0]=a[0];
   t1[1]=a[1];
   t1[2]=var1;
   t1[3]=date1;
   char buffer2[5120];
   sprintf(buffer2, "../nf_prize_dataset/download/training_set/mv_%07d.txt", id2);
   
   float* aa = moynote(buffer2);
   float var2=variance(buffer2);
   float date2=extrdate(id2);
   t2[0]=aa[0];
   t2[1]=aa[1];
   t2[2]=var2;
   t2[3]=date2;
   float s=0;
   for(int i=0;i<4;i++){
      s=s+((t2[i]-t1[i])*(t2[i]-t1[i]));
   }
   float p;
   p=sqrt(s);
   return p;
  }
float iddfilmproche(float* dist){
    float r=dist[0];
    float p=0;
    for(int j=0;j<17770;j++){
       if(dist[j]<=r){
            r=dist[j];
            p=j+1;
        }
      }
      return p;
    }
float* nvdist(float* dist,int n){
    int y;
    y=17700-n;
    float* t = malloc(y* sizeof(float));
    for(int j=0;j<y;j++){
       t[j]=dist[j+n];
     }
     return t;
   }
int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        char* c = argv[i];

        if (strcmp(c, "-f") == 0) {
            printf("/MesExercicesC/projet-programmation-2023/src\n");
        } else if (strstr(c, "-s") != NULL) {
            int id;
            sscanf(c, "-s%d", &id);
            char buffer[5120];
            sprintf(buffer, "../nf_prize_dataset/download/training_set/mv_%07d.txt", id);
            float* a = moynote(buffer);
            float var=variance(buffer);
            printf("la moyenne:\n");
            printf("%0.2f\n", a[1]);
            printf("le nombre total de notes:\n");
            printf("%f\n", a[0]);
            printf("la variance:\n");
            printf("%f\n",var);
            free(a); // Libération de la mémoire allouée dans moynote
        } else if (strstr(c, "-l") != NULL) {
            char datt[11];
            sscanf(c, "-l%s", datt);
            for (int i = 1; i < 3; i++) {
                note* chef = remplirnote(datt, i);
                int j = 0;
                printf("%d:\n", i);
                while (chef[j].note != 0) {
                    printf("%d\n", chef[j].id);
                    printf("%d\n", chef[j].note);
                    j = j + 1;
                }
                libererNoteArray(chef, j); // Libération de la mémoire allouée dans remplirnote
            }
        } else if (strstr(c, "-c") != NULL) {
            int id1;
            int id2;
            sscanf(c, "-c%d,%d", &id1, &id2);
            for (int i = 1; i < 3; i++) {
                note* chef = rnote(id1, id2, i);
                int j = 0;
                printf("%d:\n",i);
                while (chef[j].note != 0) {
                    printf("%d\n", chef[j].note);
                    printf("%s\n",chef[j].date);
                    j = j + 1;
                }
                libererNoteArray(chef, j);
            }
        }else if (strstr(c,"-b") != 0){
               int ide;
               sscanf(c,"-b%d",&ide);
               for (int i = 1; i < 3; i++) {
                note* chef = rclient(ide,i);
                int j = 0;
                printf("%d:\n",i);
                while (chef[j].note != 0) {
                    printf("%d\n", chef[j].note);
                    j = j + 1;
                }
                libererNoteArray(chef, j);
               }
              }else if (strstr(c,"-e") != 0){
                  int min;
                  sscanf(c,"-e%d",&min);
                  for (int i =1; i <2; i++) {
                     note* chef = rvoteclient(i,min);
                     int j = 0;
                     printf("%d:\n",i);
                     while (chef[j].note != 0) {
                         printf("%d\n", chef[j].note);
                         j = j + 1;
                     }
                     libererNoteArray(chef, j);
               }
              }else if (strstr(c, "-r") != 0) {
                  char nom[100];
                  if (sscanf(c, "-r%s", nom)==1){
                     FILE* input = fopen(nom, "r");
                     if (input == NULL) {
                         fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nom);
                         exit(EXIT_FAILURE);
                     }
                     float* tab = malloc(1 * sizeof(float));
                     int y = 0;
                     char line[LONGUEUR_MAX_LIGNE];
                     while (fgets(line, sizeof(line), input) != NULL) {
                          int id = atoi(line);
                          
                          float* tabdist = malloc(17770 * sizeof(float));
                          int s = 0;
                          for (int i = 1; i <= 17770; i++) {
                          	
                             float p = dist(i, id);
                             
                             if(p>0){
                               tabdist[s] = p;
                                s = s + 1;
                               }    
                           }
                          
                           float r = iddfilmproche(tabdist);  // Correction ici
                           tab[y] = r;
                           y = y + 1;
                           free(tabdist);
                      }            
                      for (int k = 0; k < 1; k++) {
                        printf("%f\n", tab[k]);
                      }

        // Assurez-vous de libérer la mémoire allouée pour tab et tabdist
                     free(tab);
                    fclose(input);
                    }
                  }
              

    }

    return 0;
}
/// l'algorithme de recommandation utilisé dans le code est basé sur une approche de recommandation collaborative, plus précisément sur une méthode de filtrage collaboratif. La méthode de filtrage collaboratif vise à faire des recommandations en se basant sur les préférences des utilisateurs similaires. Voici comment cette méthode est implémentée dans le code :
  //l'algorithme consiste a poser un espace de dimensions 4 avec quatre vecteurs de base: la moyenne des notes ,le nombre total de note,la variance des notes, et la date du film et calculer la distance algébrique entre tous les film non vues par l'utilisateurs et chaque film aimés et stocké ces distances dans un tableau et le trier par ordre croissant afin de determiner l'idéé du film plus proche au film reference et ainsi on obtiendra un film similaire au celui déja aimés par un utilisateur
  //En résumé, l'algorithme cherche à positionner les films dans un espace multidimensionnel en fonction de leurs caractéristiques, puis mesure la proximité entre les films aimés par l'utilisateur et les films non visionnés pour recommander un film similaire. L'utilisation de la distance algébrique et du tri du tableau contribue à la précision de la recommandation en identifiant le film le plus proche.
