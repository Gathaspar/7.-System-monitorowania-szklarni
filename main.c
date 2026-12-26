#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wynik;
int tryb;
int zalogowany;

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

void dodaj_szklarnie(Node* head, Node* tail);
void wyswietl_szklarnie(Node* head);

int main(int argc, char *argv[]){
    zalogowany = 1;
    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        printf("Nie udało się otworzyć pliku\n");
        return 1;
    }else{
        printf("Odpakowano plik\n");
    }




    Node *head = malloc(sizeof(Node));
    if(head == NULL){
        printf("Nie udało się przypisać miejsca");
        return 0;
    }
    if (fscanf(f, "%d", &head->dane.numer) != 1) {
        printf("Gówno a nie pliki\n");
    }else{
        //jeszcze sprawdzanie trzeba zrobić dla każdego z osobna
        fscanf(f, "%s", head->dane.nazwa);
        fscanf(f, "%s", head->dane.rosliny);
        fscanf(f, "%lf", &head->dane.temperatura);
        fscanf(f, "%d", &head->dane.liczba_pomiarow);
        head->dane.historia = malloc(head->dane.liczba_pomiarow * sizeof(double));
        for (int i = 0; i < head->dane.liczba_pomiarow; i++) {
            fscanf(f, "%lf", &head->dane.historia[i]);
        }
        head->next = NULL;
    }
    
    Node *tail;
    Node *p = malloc(sizeof(Node));
    if(p == NULL){
        printf("Nie udało się przypisać miejsca");
        return 0;
    }
    head->next = p;
    while(fscanf(f, "%d", &p->dane.numer) == 1){//wczytuje wszystkie dane i umieszca w nodach
        fscanf(f, "%s", p->dane.nazwa);
        fscanf(f, "%s", p->dane.rosliny);
        fscanf(f, "%lf", &p->dane.temperatura);
        fscanf(f, "%d", &p->dane.liczba_pomiarow);
        p->dane.historia = malloc(p->dane.liczba_pomiarow * sizeof(double));
        for (int i = 0; i < p->dane.liczba_pomiarow; i++) {
            fscanf(f, "%lf", &p->dane.historia[i]);
        }
        p->next = malloc(sizeof(Node));
        if (p->next == NULL) {
            return 0;
        }
        tail = p;
        p = p->next;
    }
    tail->next = NULL;//kasuje zapas nadmiaru z wczytywania
    free(p);


    do{
        printf("1 Dodaj nową szklarnię\n");
        printf("2 Wyświetl dane wszystkich szklarni\n");
        printf("3 Analiza telemetrii \n");
        printf("4 Filtrowanie odczytów \n");
        printf("5 Usuwanie błędnych odczytów \n");
        printf("6 Rozszerzanie telemetrii \n");
        printf("7 Zakończ program \n");
        scanf("%d", &tryb);
        switch (tryb){
        case 1:
            dodaj_szklarnie(head, tail);
            break;
        case 2:
            wyswietl_szklarnie(head);
            break;
        case 3:
            
            break;
        case 4:
            
            break;
        case 5:
            
            break;
        case 6:
            
            break;
        case 7:
            zalogowany = 0;//tutaj kiedyś trzeba zrobić że przy wylogowaniu skanuje wszystkie nody i nadpisuje plik, żeby te dane i zmiany nie ginęły tylko działały jak program
            break;
        default:
            printf("Błąd! Mie ma takiego trybu.\n");
            break;
        }
        while ((tryb = getchar()) != '\n' && tryb != EOF) {
        }
    } while (zalogowany == 1);
    /*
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
    free(head);
    fclose(f);
    return 0;
}

void dodaj_szklarnie(Node* head, Node* tail){
    Node *p = head->next;
    int tnumer;
    char tnazwa[61];
    char trosliny[101];
    double ttemperatura;
    int tliczba_pomiarow;
    

    printf("Podaj unikalny numer szklarni:");
    wynik = scanf("%d", &tnumer);
    while(wynik != 1 || tnumer<1){//zrób jeszcze sprawdzenie czy to int, bo po przecinku nie może być
        printf("Nieprawidłowe dane!\n");//pomija ostaniego i nie sprawdza numeru
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj unikalny numer szklarni:\n");
        wynik = scanf("%d", &tnumer);
    }
    while(p->next != NULL){
        if(p->dane.numer == tnumer){
            printf("To nie jest unikalny numer szklarni!\n");
            break;//tu zerknij jeszcze 
        }
        p = p->next;
    }

    Node* nowyNode = malloc(sizeof(Node));
    if (nowyNode == NULL) {
        return;
    }
    nowyNode->dane.numer = tnumer;

    printf("Podaj nazwę szklarni:");
    wynik = scanf("%s", tnazwa);//tutaj jakiś antyspacjo system będzie potrzebny
    while(wynik != 1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj nazwę szklarni:\n");
        wynik = scanf("%s", tnazwa);
    }
    strcpy(nowyNode->dane.nazwa, tnazwa);
    
    printf("Podaj nazwę uprawianych roślin:");
    wynik = scanf("%s", trosliny);//tutaj jakiś antyspacjo system będzie potrzebny
    while(wynik != 1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj nazwę uprawianych roślin:\n");
        wynik = scanf("%s", trosliny);
    }
    strcpy(nowyNode->dane.rosliny, trosliny);

    printf("Podaj temperaturę docelową szklarni (od 0 do 50):");
    wynik = scanf("%lf", &ttemperatura);
    while(wynik != 1 || ttemperatura<0 || ttemperatura>50){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj temperaturę docelową szklarni:\n");
        wynik = scanf("%lf", ttemperatura);
    }
    nowyNode->dane.temperatura = ttemperatura;
    
    printf("Podaj ilość pomiarów szklarni:");
    wynik = scanf("%d", &tliczba_pomiarow);
    while(wynik != 1 || tliczba_pomiarow<0){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj ilość pomiarów szklarni:\n");
        wynik = scanf("%d", tliczba_pomiarow);
    }
    nowyNode->dane.liczba_pomiarow = tliczba_pomiarow;
    
    nowyNode->dane.historia = malloc(nowyNode->dane.liczba_pomiarow * sizeof(double));
    for (int i = 0; i < tliczba_pomiarow; i++) {
        printf("Podaj pomiar:");
        wynik = scanf("%lf", &nowyNode->dane.historia[i]);
        while (wynik != 1 || nowyNode->dane.historia[i] < -30 || nowyNode->dane.historia[i] > 70) {
            printf("Nieprawidłowe dane!\n");
            while ((wynik = getchar()) != '\n' && wynik != EOF) {
            }
            printf("Podaj pomiar ponownie:");
            wynik = scanf("%lf", &nowyNode->dane.historia[i]);
        }
    }
    
    
    tail->next = nowyNode;
    nowyNode->next = NULL;
}

void wyswietl_szklarnie(Node* head){
    
    Node *p = head->next;
    printf("%d\n", head->dane.numer);
    printf("%s\n", head->dane.nazwa);
    printf("%s\n", head->dane.rosliny);
    printf("%lf\n", head->dane.temperatura);
    printf("%d\n", head->dane.liczba_pomiarow);
    for (int i = 0; i < head->dane.liczba_pomiarow; i++) {
        printf("%lf\n", head->dane.historia[i]);
    }
    
    p = head->next;
    while(p != NULL){//wyświetla wszystkie dane po kolei Node za Nodem
        printf("%d\n", p->dane.numer);
        printf("%s\n", p->dane.nazwa);
        printf("%s\n", p->dane.rosliny);
        printf("%lf\n", p->dane.temperatura);
        printf("%d\n", p->dane.liczba_pomiarow);
        for (int i = 0; i < p->dane.liczba_pomiarow; i++) {
            printf("%lf\n", p->dane.historia[i]);
        }
        p = p->next;
    }
    free(p);
}

