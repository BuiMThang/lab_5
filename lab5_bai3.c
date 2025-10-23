#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

void append(Node** head, int value) {
    Node* newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

void printForward(Node* head) {
    Node* temp = head;
    printf("Danh sach xuoi: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void printBackward(Node* head) {
    if (head == NULL) return;
    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    printf("Danh sach nguoc: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->prev;
    }
    printf("\n");
}

void deleteHead(Node** head) {
    if (*head == NULL) return;
    Node* temp = *head;
    *head = temp->next;
    if (*head != NULL)
        (*head)->prev = NULL;
    free(temp);
}

void deleteTail(Node** head) {
    if (*head == NULL) return;
    Node* temp = *head;
    if (temp->next == NULL) {
        free(temp);
        *head = NULL;
        return;
    }
    while (temp->next != NULL)
        temp = temp->next;
    temp->prev->next = NULL;
    free(temp);
}

void deleteAt(Node** head, int k) {
    if (*head == NULL) return;
    Node* temp = *head;
    int i = 0;
    if (k == 0) {
        *head = temp->next;
        if (*head != NULL)
            (*head)->prev = NULL;
        free(temp);
        return;
    }
    while (temp != NULL && i < k) {
        temp = temp->next;
        i++;
    }
    if (temp == NULL) return;
    if (temp->next != NULL)
        temp->next->prev = temp->prev;
    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    free(temp);
}

int main() {
    Node* head = NULL;
    int n, x, i;

    printf("Nhap so phan tu n: ");
    scanf("%d", &n);

    printf("Nhap %d so nguyen:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &x);
        append(&head, x);
    }

    printForward(head);
    printBackward(head);

    printf("\n-- Xoa dau --\n");
    deleteHead(&head);
    printForward(head);

    printf("\n-- Xoa cuoi --\n");
    deleteTail(&head);
    printForward(head);

    printf("\n-- Xoa vi tri 1 --\n");
    deleteAt(&head, 1);
    printForward(head);

    return 0;
}
