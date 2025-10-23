#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int x) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = x;
    p->next = NULL;
    return p;
}

void append(Node** head, int x) {
    Node* newNode = createNode(x);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
void deleteHead(Node** head) {
    if (*head == NULL) return;
    Node* temp = *head;
    *head = (*head)->next;
    free(temp);
}

void deleteTail(Node** head) {
    if (*head == NULL) return;
    if ((*head)->next == NULL) { 
        free(*head);
        *head = NULL;
        return;
    }
    Node* temp = *head;
    while (temp->next->next != NULL)
        temp = temp->next;
    free(temp->next);
    temp->next = NULL;
}

void deleteValue(Node** head, int x) {
    if (*head == NULL) return;
    Node* temp = *head;

    if (temp->data == x) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp->next != NULL && temp->next->data != x)
        temp = temp->next;

    if (temp->next != NULL) { 
        Node* del = temp->next;
        temp->next = del->next;
        free(del);
    } else {
        printf("Khong tim thay gia tri %d trong danh sach!\n", x);
    }
}
int main() {
    Node* head = NULL;
    int x;

    printf("Nhap day so nguyen (nhap -1 de ket thuc):\n");
    while (1) {
        scanf("%d", &x);
        if (x == -1) break;
        append(&head, x);
    }

    printf("\nDanh sach vua nhap: ");
    printList(head);
    printf("\nXoa phan tu dau:\n");
    deleteHead(&head);
    printList(head);
    printf("\nXoa phan tu cuoi:\n");
    deleteTail(&head);
    printList(head);
    printf("\nNhap gia tri x muon xoa: ");
    scanf("%d", &x);
    deleteValue(&head, x);
    printList(head);

    return 0;
}
