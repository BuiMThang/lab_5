#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} DList;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

void initList(DList* L) {
    L->head = L->tail = NULL;
}

void printList(DList L) {
    Node* p = L.head;
    printf("DLL: ");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

void dll_insert_sorted(DList* L, int key) {
    Node* newNode = createNode(key);
    if (L->head == NULL) { 
        L->head = L->tail = newNode;
        return;
    }

    Node* p = L->head;
    while (p != NULL && p->data < key) 
        p = p->next;

    if (p != NULL && p->data == key) { 
        free(newNode);
        return;
    }

    if (p == L->head) { 
        newNode->next = L->head;
        L->head->prev = newNode;
        L->head = newNode;
    } 
    else if (p == NULL) { 
        L->tail->next = newNode;
        newNode->prev = L->tail;
        L->tail = newNode;
    } 
    else { 
        newNode->next = p;
        newNode->prev = p->prev;
        p->prev->next = newNode;
        p->prev = newNode;
    }
}

int dll_remove_key(DList* L, int key) {
    Node* p = L->head;
    while (p != NULL && p->data != key)
        p = p->next;
    if (p == NULL) return 0; 

    if (p->prev != NULL)
        p->prev->next = p->next;
    else
        L->head = p->next;

    if (p->next != NULL)
        p->next->prev = p->prev;
    else
        L->tail = p->prev;

    free(p);
    return 1;
}

int main() {
    DList L;
    initList(&L);
    int arr[] = {5, 1, 3, 3, 2, 9, 7};
    int n = sizeof(arr) / sizeof(arr[0]);
	int i;
    for (i = 0; i < n; i++) {
        dll_insert_sorted(&L, arr[i]);
    }

    printf("Danh sach sau khi chen co thu tu:\n");
    printList(L);

    dll_remove_key(&L, 3);
    printf("Sau khi xoa khoa = 3:\n");
    printList(L);

    dll_remove_key(&L, 9);
    printf("Sau khi xoa khoa = 9:\n");
    printList(L);

    return 0;
}
