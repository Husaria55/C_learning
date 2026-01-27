/*Napisz treści funkcji obsługujących listę jednokierunkową liczb całkowitych. Typ listy->  IntList. Typ elementu listy -> IntListElement. Wybrane funkcje zwracają kod błędu. Jeśli był błąd funkcja zwraca 0. W przeciwnym wypadku (OK) funkcja zwraca 1.

Definicje typów:

typedef struct tagIntListElement {
    struct tagIntListElement *next;
    int                        value;
} IntListElement;
typedef struct tagIntList {
    IntListElement *head; // wskaźnik na pierwszy element listy
    IntListElement *tail; // wskaźnik na ostatni element listy
    int         size;
} IntList;

Prototypy funkcji:
// Inicjowanie listy
void initList(IntList *list);
// Wypisuje  element listy
void printElement(const IntListElement* element);
// Wypisuje listę
void printList(const IntList* list);
// Dodaje element na początku listy
void pushFront(IntList *list, int value);
// Dodaje element na końcu listy
void pushBack(IntList *list, int value);
// Usuwa pierwszy element listy, jeśli lista nie jest pusta
int popFront(IntList *list);
// Usuwa ostatni element z listy
int popBack(IntList *list);
// Odwraca kolejność elementów listy
void reverse(IntList *list) ;
// wykonuje zadaną funkcję na każdym elemencie listy
void makeFunOnList(IntList *list,void(*fun)(int*));
// zwalnia (pamięć) listę
void freeList(IntList *list);*/
#include <stdio.h>
#include <stdlib.h>

typedef struct tagIntListElement {
    struct tagIntListElement *next;
    int                       value;
} IntListElement;
typedef struct tagIntList {
    IntListElement *head; // wskaźnik na pierwszy element listy
    IntListElement *tail; // wskaźnik na ostatni element listy
    int         size;
} IntList;

// Inicjowanie listy
void initList(IntList *list);
// Wypisuje  element listy
void printElement(const IntListElement* element);
// Wypisuje listę
void printList(const IntList* list);
// Dodaje element na początku listy
void pushFront(IntList *list, int value);
// Dodaje element na końcu listy
void pushBack(IntList *list, int value);
// Usuwa pierwszy element listy, jeśli lista nie jest pusta
int popFront(IntList *list);
// Usuwa ostatni element z listy
int popBack(IntList *list);
// Odwraca kolejność elementów listy
void reverse(IntList *list);
// wykonuje zadaną funkcję na każdym elemencie listy
void makeFunOnList(IntList *list,void(*fun)(int*));
// zwalnia (pamięć) listę
void freeList(IntList *list);


int main(){
    IntList lista;
    initList(&lista);
    pushFront(&lista, 10);
    pushBack(&lista, 5);
    printElement(lista.head);
    printList(&lista);
    popFront(&lista);
    popBack(&lista);
    printList(&lista);
    return 0;
}

void initList(IntList *list){
    list->head=NULL;
    list->tail=NULL;
    list->size=0;
}

void pushFront(IntList *list, int value){
    IntListElement* elem;
    elem = (IntListElement*)malloc(sizeof(IntListElement));
    if(elem==NULL){
            return;
    }
    elem->value=value;
    elem->next=list->head;
    list->size++;
    if(list->head==NULL){
        list->tail=elem;
    }
    list->head=elem;
}

void printElement(const IntListElement* element){
    printf("%d", element->value);
}

void printList(const IntList* list){
    IntListElement *curr;
    for (curr=list->head; curr!=NULL; curr=curr->next){
        printf("%d", curr->value);
    }
}

void pushBack(IntList *list, int value){
    IntListElement *elem;
    elem = (IntListElement*)malloc(sizeof(IntListElement));
    if(elem==NULL){
        return;
    }
    elem->value=value;
    elem->next=NULL;
    if(list->head==NULL){
        list->head=elem;
        list->tail=elem;
    } else{
        list->tail->next=elem;
        list->tail=elem;
    }
    list->size++;
}

int popFront(IntList *list){
    IntListElement *temp;
    if(list->head==NULL){
        return 0;
    }
    if(list->head==list->tail){
        list->tail=NULL;
    }
    temp=list->head;
    list->head=list->head->next;
    free(temp);
    list->size--;
    return 1;
}

int popBack(IntList *list){
    if(list->head==NULL){
        return 0;
    }
    if(list->head==list->tail){
        free(list->tail);
        list->head=NULL;
        list->tail=NULL;
        list->size--;
        return 1;
    }
    IntListElement *curr = list->head;
    while(curr->next!=list->tail){
        curr=curr->next;
    }
    free(list->tail);
    curr->next=NULL;
    list->tail=curr;
    list->size--;
}

void reverse(IntList *list){
    if(list->head==NULL || list->head->next==NULL){
        return;
    }
    IntListElement *prev;
    IntListElement *curr=list->head;
    IntListElement *next;
    list->tail=list->head;
    while(curr!=NULL){
        next=curr->next;
        curr->next=prev;
        prev=curr;
        curr=next;
    }
    list->head=prev;
}

void makeFunOnList(IntList *list,void(*fun)(int*)){
    if(list->head=NULL){
        return;
    }
    IntListElement *curr;
    curr=list->head;
    while(curr!=NULL){
        fun(&(curr->value));
        curr=curr->next;
    }
}

void freeList(IntList *list) {
    IntListElement *curr = list->head;
    IntListElement *next = NULL;

    while (curr != NULL) {
        next = curr->next; // Zapamiętaj następny
        free(curr);        // Usuń obecny
        curr = next;       // Przejdź dalej
    }

    // Wyzeruj strukturę listy
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}