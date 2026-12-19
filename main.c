#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int numer;
    char nazwa[61];
    char rosliny[101];
    double temperatura;
    int liczba_pomiarow;
    double *historia;
}Szklarnia;

typedef struct Node {
    Szklarnia dane;
    struct Node *next;
}Node;

void dodaj_szklarnie(void);

int main(int argc, char *argv[]){
    FILE *f = fopen(argv[1], "r");

    if (f == NULL) {
        printf("Nie udało się otworzyć pliku\n");
        return 1;
    }else{
        printf("Pięknie odpakowano plik\n");
    }

    Node *head = malloc(sizeof(Node));
    if(head == NULL){
        return 0;
    }
    if (fscanf(f, "%d", &head->dane.numer) != 1) {
        printf("Gówno a nie pliki\n");
    }
    fscanf(f, "%d", &head->dane.numer);//jeszcze sprawdzanie trzeba zrobić
    fscanf(f, "%s", head->dane.nazwa);
    fscanf(f, "%s", head->dane.rosliny);
    fscanf(f, "%lf", &head->dane.temperatura);
    head->next = NULL;
    /*
    Node* p = head;
    Node *tail;
    while(p->next != NULL){
        p = p->next;
    }
    tail = p;//ostatni
    Node* nowyNode = malloc(sizeof(Node));
    if (nowyNode == NULL) {
        return;
    }

    p->next = nowyNode;//wypełnia pustego NULLA nowym Nodem  
    */
    printf("%d", head->dane.numer);
    
    free(head);
    fclose(f);
}

void dodaj_szklarnie(void){
    printf("Podaj unikalny numer szklarni:");//tutaj trzeba zrobić sprawdzenie tej unikalności
    // scanf()
}

