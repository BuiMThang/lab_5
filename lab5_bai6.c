#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    char id[16];
    char name[64];
    float gpa;
    struct Student *next;
} Student;

Student* createStudent(char id[], char name[], float gpa) {
    Student* s = (Student*)malloc(sizeof(Student));
    strcpy(s->id, id);
    strcpy(s->name, name);
    s->gpa = gpa;
    s->next = NULL;
    return s;
}

int exists(Student* head, char id[]) {
    while (head) {
        if (strcmp(head->id, id) == 0) return 1;
        head = head->next;
    }
    return 0;
}

void addStudent(Student** head, char id[], char name[], float gpa) {
    if (exists(*head, id)) {
        printf("ID %s da ton tai!\n", id);
        return;
    }
    Student* s = createStudent(id, name, gpa);
    if (*head == NULL) {
        *head = s;
        return;
    }
    Student* p = *head;
    while (p->next) p = p->next;
    p->next = s;
}

void deleteStudent(Student** head, char id[]) {
    Student* p = *head, *prev = NULL;
    while (p && strcmp(p->id, id) != 0) {
        prev = p;
        p = p->next;
    }
    if (!p) {
        printf("Khong tim thay ID %s\n", id);
        return;
    }
    if (prev == NULL) *head = p->next;
    else prev->next = p->next;
    free(p);
}

void updateStudent(Student* head, char id[], char newName[], float newGpa) {
    while (head) {
        if (strcmp(head->id, id) == 0) {
            strcpy(head->name, newName);
            head->gpa = newGpa;
            return;
        }
        head = head->next;
    }
    printf("Khong tim thay ID %s\n", id);
}

Student* findById(Student* head, char id[]) {
    while (head) {
        if (strcmp(head->id, id) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

void findByGpaRange(Student* head, float minG, float maxG) {
    while (head) {
        if (head->gpa >= minG && head->gpa <= maxG)
            printf("%s\t%s\t%.2f\n", head->id, head->name, head->gpa);
        head = head->next;
    }
}

void listHighGpa(Student* head) {
    while (head) {
        if (head->gpa >= 3.2)
            printf("%s\t%s\t%.2f\n", head->id, head->name, head->gpa);
        head = head->next;
    }
}

void report(Student* head) {
    if (!head) {
        printf("Danh sach rong!\n");
        return;
    }
    int count = 0;
    float total = 0, max = head->gpa, min = head->gpa;
    Student *maxS = head, *minS = head;
    while (head) {
        total += head->gpa;
        if (head->gpa > max) { max = head->gpa; maxS = head; }
        if (head->gpa < min) { min = head->gpa; minS = head; }
        count++;
        head = head->next;
    }
    printf("Tong so SV: %d\n", count);
    printf("GPA trung binh: %.2f\n", total / count);
    printf("SV cao nhat: %s (%.2f)\n", maxS->name, maxS->gpa);
    printf("SV thap nhat: %s (%.2f)\n", minS->name, minS->gpa);
}

void printAll(Student* head) {
    printf("\n%-10s %-20s %-5s\n", "ID", "Ten", "GPA");
    while (head) {
        printf("%-10s %-20s %.2f\n", head->id, head->name, head->gpa);
        head = head->next;
    }
}

int main() {
    Student* list = NULL;
    int choice;
    char id[16], name[64];
    float gpa, g1, g2;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Them SV\n");
        printf("2. Xoa SV theo ID\n");
        printf("3. Cap nhat SV\n");
        printf("4. Tim theo ID\n");
        printf("5. Tim theo khoang GPA\n");
        printf("6. Liet ke SV GPA >= 3.2\n");
        printf("7. Bao cao\n");
        printf("8. Hien tat ca\n");
        printf("0. Thoat\n");
        printf("Chon: "); scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Nhap ID: "); scanf("%s", id);
            printf("Nhap ten: "); getchar(); fgets(name, sizeof(name), stdin); name[strcspn(name, "\n")] = 0;
            printf("Nhap GPA: "); scanf("%f", &gpa);
            addStudent(&list, id, name, gpa);
            break;
        case 2:
            printf("Nhap ID can xoa: "); scanf("%s", id);
            deleteStudent(&list, id);
            break;
        case 3:
            printf("Nhap ID can cap nhat: "); scanf("%s", id);
            printf("Nhap ten moi: "); getchar(); fgets(name, sizeof(name), stdin); name[strcspn(name, "\n")] = 0;
            printf("Nhap GPA moi: "); scanf("%f", &gpa);
            updateStudent(list, id, name, gpa);
            break;
        case 4:
            printf("Nhap ID can tim: "); scanf("%s", id);
            {
                Student* s = findById(list, id);
                if (s) printf("%s\t%s\t%.2f\n", s->id, s->name, s->gpa);
                else printf("Khong tim thay!\n");
            }
            break;
        case 5:
            printf("Nhap khoang GPA (min max): "); scanf("%f%f", &g1, &g2);
            findByGpaRange(list, g1, g2);
            break;
        case 6:
            listHighGpa(list);
            break;
        case 7:
            report(list);
            break;
        case 8:
            printAll(list);
            break;
        case 0:
            exit(0);
        }
    }
    return 0;
}
