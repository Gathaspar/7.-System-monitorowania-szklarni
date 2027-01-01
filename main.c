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

void dodaj_szklarnie(Node* head, Node** tail);
void wyswietl_wszystkie_szklarnie(Node* head);
void wyswietl_szklarnie_num(Node* head);
void modyfikuj_szklarnie(Node* head);
void usun_szklarnie(Node** head, Node** tail);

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
    while(fscanf(f, "%d", &p->dane.numer) == 1){//zrób obsługę jednego noda, pustej listy oraz zepsutej listy!!!!!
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
    free(p);//kiedyś sprawdź czy to tu ma stać, czy wystarczy czyszczenie na samym końcu


    do{
        printf("1 Dodaj nową szklarnię\n");
        printf("2 Wyświetl dane wszystkich szklarni\n");
        printf("3 Wyszukiwanie szklarni po numerze\n");
        printf("4 Modyfikację danych szklarni z wyjątkiem jej numeru oraz dopisywanie kolejnych pomiarów\n");
        printf("5 Usuwanie szklarni o podanym numerze\n");
        printf("6 Obliczanie minimalnej, maksymalnej oraz średniej temperatury zarejestrowanej w wybranej szklarni. Uwzględnij przypadek braku pomiarów\n");
        printf("7 Filtrowanie szklarni, w których średnia zmierzona temperatura różni się od temperatury docelowej o więcej niż wartość podana przez użytkownika. Funkcja tworzy i zwraca nową strukturę danych, nie modyfikując oryginalnego rejestru. Szklarnie bez pomiarów nie są uwzględniane\n");
        printf("8 Zakończ działanie programu oraz zapisz wszystkie zmiany do pliku\n");
        scanf("%d", &tryb);
        switch (tryb){
        case 1:
            dodaj_szklarnie(head, &tail);
            break;
        case 2:
            wyswietl_wszystkie_szklarnie(head);
            break;
        case 3:
            wyswietl_szklarnie_num(head);
            break;
        case 4:
            modyfikuj_szklarnie(head);
            break;
        case 5:
            usun_szklarnie(&head, &tail);
            break;
        case 6:
            
            break;
        case 7:
            
            break;
        case 8:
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
    //tutaj trzeba zrobić zwalnianie wszystkiego, czyli zwalnianie p w pętli oraz ich historii
    fclose(f);
    return 0;
}

void dodaj_szklarnie(Node* head, Node** tail){
    Node *p = head;
    int tnumer;
    char tnazwa[61];
    char trosliny[101];
    double ttemperatura;
    int tliczba_pomiarow;
    int unikalny = 0;

    do{
        printf("Podaj unikalny numer szklarni:");
        wynik = scanf("%d", &tnumer);
        while(wynik != 1 || tnumer<1){
            printf("Nieprawidłowe dane!\n");
            while((wynik = getchar()) != '\n' && wynik != EOF) {
            }
            printf("Podaj unikalny numer szklarni:\n");
            wynik = scanf("%d", &tnumer);
        }
        unikalny = 1;
        p = head;
        while(p != NULL){
            if(p->dane.numer == tnumer){
                printf("To nie jest unikalny numer szklarni!\n");
                unikalny = 0;
                while((wynik = getchar()) != '\n' && wynik != EOF) {
                }
                break;
            }
            p = p->next;
        }
    } while (unikalny == 0);
    
    Node* nowyNode = malloc(sizeof(Node));
    if (nowyNode == NULL) {
        return;
    }
    nowyNode->dane.numer = tnumer;
    while((wynik = getchar()) != '\n' && wynik != EOF) {//czyszczenie potencjalnego przecinka
    }


    printf("Podaj nazwę szklarni:");
    wynik = scanf("%s", tnazwa);
    while(wynik != 1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj nazwę szklarni:\n");
        wynik = scanf("%s", tnazwa);
    }
    strcpy(nowyNode->dane.nazwa, tnazwa);
    while((wynik = getchar()) != '\n' && wynik != EOF) {//czyszczenie nadmiaru tekstu po spacji
    }

    
    printf("Podaj nazwę uprawianych roślin:");
    wynik = scanf("%s", trosliny);
    while(wynik != 1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {
        }
        printf("Podaj nazwę uprawianych roślin:\n");
        wynik = scanf("%s", trosliny);
    }
    strcpy(nowyNode->dane.rosliny, trosliny);
    while((wynik = getchar()) != '\n' && wynik != EOF) {//czyszczenie nadmiaru tekstu po spacji
    }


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
    while((wynik = getchar()) != '\n' && wynik != EOF) {//czyszczenie potencjalnego przecinka
    }
    

    nowyNode->dane.historia = malloc(nowyNode->dane.liczba_pomiarow * sizeof(double));//sprawdź przypadki niealokacji danych, czy potem odtegowywać resztę musisz czy co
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
    
    
    (*tail)->next = nowyNode;//nowyNode wchodzi na tail, pamiętaj żeby jeszcze sprawdzić co będzie dla pustej lub gdy head i tail to to samo, wtedy też będzie trzeba przypisać head, bo tail już przypisujesz
    nowyNode->next = NULL;//...
    *tail = nowyNode;//o tutaj <--
}

void wyswietl_wszystkie_szklarnie(Node* head){
    
    Node *p = head->next;
    printf("%d\n", head->dane.numer);
    printf("%s\n", head->dane.nazwa);
    printf("%s\n", head->dane.rosliny);
    printf("%lf\n", head->dane.temperatura);
    printf("%d\n", head->dane.liczba_pomiarow);
    for (int i = 0; i < head->dane.liczba_pomiarow; i++) {
        printf("%lf\n", head->dane.historia[i]);
    }
    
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
}

void wyswietl_szklarnie_num(Node* head){
    int num;
    printf("Podaj numer szukanej szklarni:\n");
    wynik = scanf("%d", &num);
    while(wynik != 1 || num<1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {            
        }
        printf("Podaj numer szukanej szklarni:\n");
        wynik = scanf("%d", &num);
    }
    Node *p = head;
    while(p != NULL){
        if(p->dane.numer == num){
            printf("%d\n", p->dane.numer);
            printf("%s\n", p->dane.nazwa);
            printf("%s\n", p->dane.rosliny);
            printf("%lf\n", p->dane.temperatura);
            printf("%d\n", p->dane.liczba_pomiarow);
            for (int i = 0; i < p->dane.liczba_pomiarow; i++) {
                printf("%lf\n", p->dane.historia[i]);
            }
            return;
        }
        p = p->next;
    }
    printf("Nie ma szklarni z takim numerem!\n");
}

void modyfikuj_szklarnie(Node* head){
    Node *p = head;
    int num;
    int pnum;
    int pnumValue;
    int tymlog = 1;
    char tnazwa[61];
    char trosliny[101];
    double ttemperatura;
    double tpomiar;

    printf("Podaj numer szukanej szklarni:\n");
    wynik = scanf("%d", &num);
    while(wynik != 1 || num<1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {            
        }
        printf("Podaj numer szukanej szklarni:\n");
        wynik = scanf("%d", &num);
    }
    
    while(p != NULL){
        if(p->dane.numer == num){
            do{
                printf("1 Zmień nazwę szklarni\n");
                printf("2 Zmień nazwę uprawianych roślin\n");
                printf("3 Zmień temperaturę docelową szklarni\n");
                printf("4 Dodaj pomiar do historii\n");
                printf("5 Edytuj pomiar z historii\n");
                printf("6 Usuń ostatni pomiar z historii\n");
                printf("7 Zakończ działanie programu oraz zapisz\n");
                scanf("%d", &tryb);
                switch (tryb){
                case 1:
                    printf("Podaj nową nazwę szklarni:");
                    wynik = scanf("%s", tnazwa);
                    while(wynik != 1){
                        printf("Nieprawidłowe dane!\n");
                        while((wynik = getchar()) != '\n' && wynik != EOF) {
                        }
                        printf("Podaj nową nazwę szklarni:\n");
                        wynik = scanf("%s", tnazwa);
                    }
                    strcpy(p->dane.nazwa, tnazwa);
                    break;
                case 2:
                    printf("Podaj nową nazwę uprawianych roślin:");
                    wynik = scanf("%s", trosliny);
                    while(wynik != 1){
                        printf("Nieprawidłowe dane!\n");
                        while((wynik = getchar()) != '\n' && wynik != EOF) {
                        }
                        printf("Podaj nową nazwę uprawianych roślin:\n");
                        wynik = scanf("%s", trosliny);
                    }
                    strcpy(p->dane.rosliny, trosliny);
                    break;
                case 3:
                    printf("Podaj nową temperaturę docelową szklarni (od 0 do 50):");
                    wynik = scanf("%lf", &ttemperatura);
                    while(wynik != 1 || ttemperatura<0 || ttemperatura>50){
                        printf("Nieprawidłowe dane!\n");
                        while((wynik = getchar()) != '\n' && wynik != EOF) {
                        }
                        printf("Podaj temperaturę docelową szklarni:\n");
                        wynik = scanf("%lf", ttemperatura);
                    }
                    p->dane.temperatura = ttemperatura;
                    break;
                case 4:
                    p->dane.liczba_pomiarow = p->dane.liczba_pomiarow + 1;
                    p->dane.historia = realloc(p->dane.historia, p->dane.liczba_pomiarow * sizeof(double));//sprawdzenie realoc

                    printf("Podaj nowy pomiar:");
                    wynik = scanf("%lf", &tpomiar);
                    while (wynik != 1 || tpomiar < -30 || tpomiar > 70) {
                        printf("Nieprawidłowe dane!\n");
                        while ((wynik = getchar()) != '\n' && wynik != EOF) {
                        }
                        printf("Podaj nowy pomiar ponownie:");
                        wynik = scanf("%lf", &tpomiar);
                    }
                    p->dane.historia[p->dane.liczba_pomiarow - 1] = tpomiar;
                    break;
                case 5:
                    printf("Podaj numer pomiaru do edycji:\n");
                    wynik = scanf("%d", &pnum);
                    while(wynik != 1 || pnum<1 || pnum>p->dane.liczba_pomiarow){
                        printf("Nieprawidłowe dane!\n");
                        while((wynik = getchar()) != '\n' && wynik != EOF) {       
                        }
                        printf("Podaj numer pomiaru do edycji:\n");
                        wynik = scanf("%d", &pnum);
                    }
                    printf("Podaj nową wartość tego pomiaru:\n");
                    wynik = scanf("%d", &pnumValue);
                    while(wynik != 1 || pnumValue<-30 || pnumValue > 70){
                        printf("Nieprawidłowe dane!\n");
                        while((wynik = getchar()) != '\n' && wynik != EOF) {            
                        }
                        printf("Podaj numer szukanej szklarni:\n");
                        wynik = scanf("%d", &pnumValue);
                    }
                    p->dane.historia[pnum - 1] = pnumValue;
                    break;
                case 6:
                    if(p->dane.liczba_pomiarow == 0){
                        printf("Nie ma żadnych pomiarów!\n");
                        break;
                    }else{
                        p->dane.historia[p->dane.liczba_pomiarow - 1] = 0;
                        p->dane.liczba_pomiarow = p->dane.liczba_pomiarow - 1;
                        p->dane.historia = realloc(p->dane.historia, p->dane.liczba_pomiarow * sizeof(double));//sprawdzenie realoc
                    }
                    break;
                case 7:
                    return;
                    break;
                default:
                    printf("Błąd! Mie ma takiego trybu.\n");
                    break;
                }
                while ((tryb = getchar()) != '\n' && tryb != EOF) {
                }
            } while (tymlog == 1);
        }
        p = p->next;
    }
    printf("Nie ma szklarni z takim numerem!\n");
}

void usun_szklarnie(Node** head, Node** tail){
    int num;
    printf("Podaj numer szukanej szklarni:\n");
    wynik = scanf("%d", &num);
    while(wynik != 1 || num<1){
        printf("Nieprawidłowe dane!\n");
        while((wynik = getchar()) != '\n' && wynik != EOF) {            
        }
        printf("Podaj numer szukanej szklarni:\n");
        wynik = scanf("%d", &num);
    }
    
    if (*head == NULL) {
        printf("Lista jest pusta!\n");//posprawdzaj na innych funkcjach gdzie jeszcze trzeba sprawdzić pustość listy
        return;
    }
    Node *p = *head;
    while(p->next != NULL){
        if((*head)->dane.numer == num){
            p = *head;
            *head = (*head)->next;
            free(p->dane.historia);
            return;
        }
        if((*tail)->dane.numer == num){
            while(p->next->next != NULL){
                p = p->next;
            }
            *tail = p;
            free(p->next->dane.historia);
            free(p->next);
            (*tail)->next = NULL;
            return;
        }
        if(p->next->dane.numer == num){
            Node *usun = p->next;
            p->next = p->next->next;
            free(usun->dane.historia);
            free(usun);
            return;
        }
        p = p->next;
    }
    printf("Nie ma szklarni z takim numerem!\n");
}

