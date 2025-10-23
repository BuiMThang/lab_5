#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

DList dll_from_array(int a[], int n) {
    DList L;
    L.head = L.tail = NULL;
    int i;
	for (i = 0; i < n; i++) {
        Node* newNode = createNode(a[i]);
        if (L.head == NULL) {
            L.head = L.tail = newNode;
        } else {
            L.tail->next = newNode;
            newNode->prev = L.tail;
            L.tail = newNode;
        }
    }
    return L;
}

int array_from_dll(DList* L, int out[], int max_out) {
    int count = 0;
    Node* temp = L->head;
    while (temp != NULL && count < max_out) {
        out[count++] = temp->data;
        temp = temp->next;
    }
    return count;
}

void printList(DList L) {
    Node* temp = L.head;
    printf("DLL: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void deleteEven(DList* L) {
    Node* temp = L->head;
    while (temp != NULL) {
        Node* next = temp->next;
        if (temp->data % 2 == 0) {
            if (temp->prev != NULL)
                temp->prev->next = temp->next;
            else
                L->head = temp->next;
            if (temp->next != NULL)
                temp->next->prev = temp->prev;
            else
                L->tail = temp->prev;
            free(temp);
        }
        temp = next;
    }
}

int main() {
    srand(time(NULL));
    int a[10];
    int i;
	for (i = 0; i < 10; i++)
        a[i] = rand() % 100;

    printf("Mang ban dau: ");
    for (i = 0; i < 10; i++)
        printf("%d ", a[i]);
    printf("\n");

    DList L = dll_from_array(a, 10);
    printList(L);

    deleteEven(&L);
    printf("Sau khi xoa phan tu chan:\n");
    printList(L);

    int out[10];
    int n_out = array_from_dll(&L, out, 10);

    printf("Mang sau khi chuyen lai: ");
    for (i = 0; i < n_out; i++)
        printf("%d ", out[i]);
    printf("\n");

    return 0;
}
