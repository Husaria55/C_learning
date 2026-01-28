#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// --- Definicje typów (zgodnie z treścią zadania) ---

typedef struct {
    float x;
    float y;
    char etykieta[5];
} punkt2dEt;

typedef struct tagPktListElement {
    struct tagPktListElement *next;
    struct tagPktListElement *prev;
    punkt2dEt punkt;
} PktListElement;

typedef struct tagIntList {
    PktListElement *head; // wskaźnik na pierwszy element listy
    PktListElement *tail; // wskaźnik na ostatni element listy
} PktList;

// --- Prototypy funkcji ---

void initList(PktList *list);
void printElement(const PktListElement* element);
void printList(const PktList* list);
void printReverseList(const PktList* list);
void pushBack(PktList *list, punkt2dEt pkt);
void minDist(PktList *list, char et[]);
void maxDist(PktList *list, char et[]);
void freeList(PktList *list);

// --- Implementacja funkcji ---

// 1. Inicjowanie listy
void initList(PktList *list) {
    if (list) {
        list->head = NULL;
        list->tail = NULL;
    }
}

// 2. Wypisuje element listy
void printElement(const PktListElement* element) {
    if (element) {
        // Format zgodny z przykładem: (1.00,1.00,A1)
        printf("(%.2f,%.2f,%s)", element->punkt.x, element->punkt.y, element->punkt.etykieta);
    }
}

// 3. Wypisuje listę od początku do końca
void printList(const PktList* list) {
    if (!list) return;
    
    PktListElement *current = list->head;
    while (current != NULL) {
        printElement(current);
        if (current->next != NULL) {
            printf(" "); // Spacja między elementami
        }
        current = current->next;
    }
    printf("\n"); // Nowa linia na koniec wypisywania listy
}

// 4. Wypisuje listę od końca do początku
void printReverseList(const PktList* list) {
    if (!list) return;

    PktListElement *current = list->tail;
    while (current != NULL) {
        printElement(current);
        if (current->prev != NULL) {
            printf(" ");
        }
        current = current->prev;
    }
    printf("\n");
}

// 5. Dodaje element na koniec listy
void pushBack(PktList *list, punkt2dEt pkt) {
    if (!list) return;

    PktListElement *newElem = (PktListElement*)malloc(sizeof(PktListElement));
    if (!newElem) {
        // Błąd alokacji pamięci - w prototypie void nie możemy zwrócić 0/1
        return; 
    }

    newElem->punkt = pkt;
    newElem->next = NULL;

    if (list->tail == NULL) {
        // Lista jest pusta
        newElem->prev = NULL;
        list->head = newElem;
        list->tail = newElem;
    } else {
        // Lista nie jest pusta
        newElem->prev = list->tail;
        list->tail->next = newElem;
        list->tail = newElem;
    }
}

// 6. Zwraca etykietę najbliższego punktu od (0,0) z listy
void minDist(PktList *list, char et[]) {
    if (!list || !list->head) {
        strcpy(et, ""); // Pusta lista
        return;
    }

    PktListElement *current = list->head;
    // Inicjalizacja minimum pierwszym elementem
    // Używamy kwadratu odległości (x*x + y*y), aby uniknąć pierwiastkowania (sqrt) przy porównaniach
    float minDistanceSq = (current->punkt.x * current->punkt.x) + (current->punkt.y * current->punkt.y);
    strcpy(et, current->punkt.etykieta);

    current = current->next;
    while (current != NULL) {
        float distSq = (current->punkt.x * current->punkt.x) + (current->punkt.y * current->punkt.y);
        if (distSq < minDistanceSq) {
            minDistanceSq = distSq;
            strcpy(et, current->punkt.etykieta);
        }
        current = current->next;
    }
}

// 7. Zwraca etykietę najdalszego punktu od (0,0) z listy
void maxDist(PktList *list, char et[]) {
    if (!list || !list->head) {
        strcpy(et, "");
        return;
    }

    PktListElement *current = list->head;
    float maxDistanceSq = (current->punkt.x * current->punkt.x) + (current->punkt.y * current->punkt.y);
    strcpy(et, current->punkt.etykieta);

    current = current->next;
    while (current != NULL) {
        float distSq = (current->punkt.x * current->punkt.x) + (current->punkt.y * current->punkt.y);
        if (distSq > maxDistanceSq) {
            maxDistanceSq = distSq;
            strcpy(et, current->punkt.etykieta);
        }
        current = current->next;
    }
}

// 8. Zwalnia (pamięć) listę
void freeList(PktList *list) {
    if (!list) return;

    PktListElement *current = list->head;
    while (current != NULL) {
        PktListElement *temp = current;
        current = current->next;
        free(temp);
    }
    // Po zwolnieniu pamięci zerujemy wskaźniki struktury listy
    list->head = NULL;
    list->tail = NULL;
}

// --- Main do testów (skopiowany z przykładów w zadaniu) ---

int main() {
    // Test 1: printList
    printf("--- Test 1 ---\n");
    PktList list1;
    initList(&list1);
    pushBack(&list1, (punkt2dEt){1.0,1.0,"A1"});
    pushBack(&list1, (punkt2dEt){2.0,2.0,"B2"});
    pushBack(&list1, (punkt2dEt){3.0,1.0,"A22"});
    pushBack(&list1, (punkt2dEt){4.0,2.0,"B222"});
    printList(&list1);
    freeList(&list1);

    // Test 2: printReverseList
    printf("\n--- Test 2 ---\n");
    initList(&list1);
    pushBack(&list1, (punkt2dEt){1.0,1.0,"A1"});
    pushBack(&list1, (punkt2dEt){2.0,2.0,"B2"});
    pushBack(&list1, (punkt2dEt){3.0,1.0,"A22"});
    pushBack(&list1, (punkt2dEt){4.0,2.0,"B222"});
    printReverseList(&list1);
    freeList(&list1);

    // Test 3: minDist
    printf("\n--- Test 3 ---\n");
    char et1[5];
    initList(&list1);
    pushBack(&list1, (punkt2dEt){1.0,1.0,"A1"});
    pushBack(&list1, (punkt2dEt){2.0,2.0,"B2"});
    pushBack(&list1, (punkt2dEt){3.0,3.0,"A22"});
    pushBack(&list1, (punkt2dEt){4.0,4.0,"B222"});
    minDist(&list1,et1);
    printf("%s\n",et1);
    freeList(&list1);

    // Test 4: maxDist
    printf("\n--- Test 4 ---\n");
    initList(&list1);
    pushBack(&list1, (punkt2dEt){1.0,1.0,"A1"});
    pushBack(&list1, (punkt2dEt){2.0,2.0,"B2"});
    pushBack(&list1, (punkt2dEt){3.0,1.0,"A22"});
    pushBack(&list1, (punkt2dEt){4.0,2.0,"B222"});
    maxDist(&list1,et1);
    printf("%s\n",et1);
    
    // Test 5: freeList & memory check visual
    printf("\n--- Test 5 (Free) ---\n");
    printList(&list1); // Powinno wypisać listę
    freeList(&list1);
    printList(&list1); // Nie powinno nic wypisać
    
    return 0;
}