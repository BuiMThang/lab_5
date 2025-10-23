#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct SinhVien {
    char maSV[20];
    char ten[50];
    char khoa[50];
} SinhVien;

typedef struct Node {
    SinhVien data;
    struct Node* next;
} Node;

Node* createNode(SinhVien sv) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = sv;
    p->next = NULL;
    return p;
}

void append(Node** head, SinhVien sv) {
    Node* newNode = createNode(sv);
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
    if (head == NULL) {
        printf("(Danh sach rong)\n");
        return;
    }
    printf("\nDanh sach sinh vien:\n");
    printf("%-10s %-20s %-20s\n", "MaSV", "Ten", "Khoa");
    printf("----------------------------------------------\n");
    Node* temp = head;
    while (temp != NULL) {
        printf("%-10s %-20s %-20s\n", temp->data.maSV, temp->data.ten, temp->data.khoa);
        temp = temp->next;
    }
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

void deleteByMaSV(Node** head, char* maSV) {
    if (*head == NULL) return;
    Node* temp = *head;

    if (strcmp(temp->data.maSV, maSV) == 0) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp->next != NULL && strcmp(temp->next->data.maSV, maSV) != 0)
        temp = temp->next;

    if (temp->next != NULL) {
        Node* del = temp->next;
        temp->next = del->next;
        free(del);
    } else {
        printf("Khong tim thay sinh vien co ma %s!\n", maSV);
    }
}
int main() {
    Node* head = NULL;
    SinhVien sv;
    int n;

    printf("Nhap so luong sinh vien: ");
    scanf("%d", &n);
    getchar();
	int i;
    for (i = 0; i < n; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);
        printf("Ma SV: "); gets(sv.maSV);
        printf("Ten: "); gets(sv.ten);
        printf("Khoa: "); gets(sv.khoa);
        append(&head, sv);
        printf("\n=> Danh sach sau khi them:\n");
        printList(head);
    }

    printf("\n--- Xoa phan tu dau ---\n");
    deleteHead(&head);
    printList(head);

    printf("\n--- Xoa phan tu cuoi ---\n");
    deleteTail(&head);
    printList(head);

    char maX[20];
    printf("\nNhap ma sinh vien muon xoa: ");
    gets(maX);
    deleteByMaSV(&head, maX);
    printList(head);

    return 0;
}
