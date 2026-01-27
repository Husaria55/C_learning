/*Napisz treści funkcji obsługujących listę dwukierunkową liczb całkowitych. Typ listy->  IntList. Typ elementu listy -> IntListElement. Wybrane funkcje zwracają kod błędu. Jeśli był błąd funkcja zwraca 0. W przeciwnym wypadku (OK) funkcja zwraca 1.*/\
#include <stdio.h>
#include <stdlib.h>

typedef struct tagIntListElement {
    struct tagIntListElement *next;
    struct tagIntListElement *prev;
    int                      value;
} IntListElement;
typedef struct tagIntList {
    IntListElement *head; // wskaźnik na pierwszy element listy
    IntListElement *tail; // wskaźnik na ostatni element listy
} IntList;

// Inicjowanie listy
void initList(IntList *list);
// Wypisuje  element listy
void printElement(const IntListElement* element);
// Wypisuje listę
void printList(const IntList* list);
// Sprawdza czy lista jest posortowana, zwraca 1 gdy lista jest posortowana, 
// 0 jeśli lista nie jest posortowana lub jest pusta
int isSorted(const IntList list);
// Dodaje element o zadanej wartości (value) do listy zachowując posortowanie
void pushSort(IntList *list, int value);
// zwalnia (pamięć) listę
void freeList(IntList *list);

void initList(IntList *list){
    list->head=NULL;
    list->tail=NULL;
}

void printElement(const IntListElement* element){
    printf("%d ",element->value);
}

void printList(const IntList* list){
    IntListElement *curr;
    curr=list->head;
    while(curr!=NULL){
        printElement(curr);
        curr=curr->next;
    }
}

int isSorted(const IntList list){
    if(list.head==NULL){
        return 0;
    }
    IntListElement *curr=list.head;
    while(curr!=NULL){
        if(curr->next!=NULL){
            if(curr->value > curr->next->value){
                return 0;
            }
        }
        curr=curr->next;
    }
    return 1;
    
}

void pushSort(IntList *list, int value){
    IntListElement *elem;
    elem = (IntListElement*)malloc(sizeof(IntListElement));

    if(elem==NULL){
        return;
    }

    elem->value=value;
    elem->next=NULL;
    elem->prev=NULL;

    if(list->head==NULL){
        list->head=elem;
        list->tail=elem;
        return;
    }

    if(value <= list->head->value){
        elem->next=list->head;
        list->head->prev=elem;
        list->head=elem;
        return;
    }

    IntListElement *curr=list->head;
    while(curr!=NULL && curr->value<value){
        curr = curr->next;
    }
    if(curr==NULL){
        list->tail->next=elem;
        elem->prev=list->tail;
        list->tail=elem;
    } else {
        elem->next = curr;
        elem->prev = curr->prev;
        if(curr->prev != NULL){
            curr->prev->next = elem;
        }
        curr->prev = elem;

    }
}
void freeList(IntList *list) {
    IntListElement *curr = list->head;
    IntListElement *next;
    while (curr != NULL) {
        next = curr->next;
        free(curr);
        curr = next;
    }
    list->head = NULL;
    list->tail = NULL;
}
int main(){
    IntList list1;
    initList(&list1);
    pushSort(&list1, 81);
    pushSort(&list1, 178);
    pushSort(&list1, 1);
    pushSort(&list1, 101);
    pushSort(&list1, 339);
    printList(&list1);
    return 0;
}