#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct tagDateName{
  char date[9];
  char name[20];
} dateName;

int compareDates(const void *a, const void *b);
int compareDates(const void *a, const void *b){
    const dateName *d1 = (const dateName *)a;
    const dateName *d2 = (const dateName *)b;
    return strcmp(d1->date, d2->date);
}

int sortNames(dateName names[], int n);
int sortNames(dateName names[], int n){
    qsort(names, n, sizeof(names[0]), compareDates);
    for(int i = 0; i < n; i++) {
        if (strlen(names[i].date) != 8 || names[i].date[0] == '\0') {
            return 0; // Incorrect or missing date
        }
        printf("%s (%.2s.%.2s.%.4s)\n", names[i].name, names[i].date+6, names[i].date+4, names[i].date);
    }
    return 1; // Success
}


int main(){
    dateName dn[]={{"19701212","Jan"},{"19500925","Maria"},{"19890506","Adam"},{"20060308","Karol"}};
    sortNames(dn,4);
    return 0;
}

