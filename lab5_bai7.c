#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Item {
    char sku[20];
    char name[64];
    int qty;
    double price;
    struct Item* next;
} Item;

Item* createItem(char sku[], char name[], int qty, double price) {
    Item* p = (Item*)malloc(sizeof(Item));
    strcpy(p->sku, sku);
    strcpy(p->name, name);
    p->qty = qty;
    p->price = price;
    p->next = NULL;
    return p;
}

Item* findBySku(Item* head, char sku[]) {
    while (head) {
        if (strcmp(head->sku, sku) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

void addItem(Item** head, char sku[], char name[], int qty, double price) {
    if (findBySku(*head, sku)) {
        printf("SKU %s da ton tai!\n", sku);
        return;
    }
    Item* p = createItem(sku, name, qty, price);
    if (*head == NULL) {
        *head = p;
        return;
    }
    Item* t = *head;
    while (t->next) t = t->next;
    t->next = p;
}

void importItem(Item* head, char sku[], int amount) {
    Item* p = findBySku(head, sku);
    if (!p) {
        printf("Khong tim thay SKU %s\n", sku);
        return;
    }
    p->qty += amount;
}

void exportItem(Item* head, char sku[], int amount) {
    Item* p = findBySku(head, sku);
    if (!p) {
        printf("Khong tim thay SKU %s\n", sku);
        return;
    }
    if (p->qty < amount) {
        printf("Khong du hang de xuat!\n");
        return;
    }
    p->qty -= amount;
}

void updatePrice(Item* head, char sku[], double newPrice) {
    Item* p = findBySku(head, sku);
    if (!p) {
        printf("Khong tim thay SKU %s\n", sku);
        return;
    }
    p->price = newPrice;
}

void findByName(Item* head, char sub[]) {
    while (head) {
        if (strstr(head->name, sub))
            printf("%-10s %-20s %5d %8.2f\n", head->sku, head->name, head->qty, head->price);
        head = head->next;
    }
}

void lowStock(Item* head, int reorder_level) {
    printf("Hang co so luong <= %d:\n", reorder_level);
    while (head) {
        if (head->qty <= reorder_level)
            printf("%-10s %-20s %5d %8.2f\n", head->sku, head->name, head->qty, head->price);
        head = head->next;
    }
}

double totalValue(Item* head) {
    double total = 0;
    while (head) {
        total += head->qty * head->price;
        head = head->next;
    }
    return total;
}

Item* mergeWarehouse(Item* a, Item* b) {
    Item* result = NULL;
    while (a) {
        addItem(&result, a->sku, a->name, a->qty, a->price);
        a = a->next;
    }
    while (b) {
        Item* ex = findBySku(result, b->sku);
        if (ex)
            ex->qty += b->qty;
        else
            addItem(&result, b->sku, b->name, b->qty, b->price);
        b = b->next;
    }
    return result;
}

void printAll(Item* head) {
    printf("\n%-10s %-20s %-5s %-8s\n", "SKU", "Ten Hang", "Qty", "Price");
    while (head) {
        printf("%-10s %-20s %5d %8.2f\n", head->sku, head->name, head->qty, head->price);
        head = head->next;
    }
}

int main() {
    Item* list = NULL;
    int choice, qty, reorder;
    char sku[20], name[64], sub[64];
    double price;
    
    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Them hang moi\n");
        printf("2. Nhap kho (tang qty)\n");
        printf("3. Xuat kho (giam qty)\n");
        printf("4. Cap nhat gia\n");
        printf("5. Tim theo SKU\n");
        printf("6. Tim theo ten (substring)\n");
        printf("7. Canh bao ton kho\n");
        printf("8. Tong gia tri ton kho\n");
        printf("9. Hien tat ca hang hoa\n");
        printf("0. Thoat\n");
        printf("Chon: "); scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Nhap SKU: "); scanf("%s", sku);
            printf("Nhap ten: "); getchar(); fgets(name, sizeof(name), stdin); name[strcspn(name, "\n")] = 0;
            printf("Nhap so luong: "); scanf("%d", &qty);
            printf("Nhap don gia: "); scanf("%lf", &price);
            addItem(&list, sku, name, qty, price);
            break;
        case 2:
            printf("Nhap SKU can nhap: "); scanf("%s", sku);
            printf("Nhap so luong nhap: "); scanf("%d", &qty);
            importItem(list, sku, qty);
            break;
        case 3:
            printf("Nhap SKU can xuat: "); scanf("%s", sku);
            printf("Nhap so luong xuat: "); scanf("%d", &qty);
            exportItem(list, sku, qty);
            break;
        case 4:
            printf("Nhap SKU can cap nhat gia: "); scanf("%s", sku);
            printf("Nhap gia moi: "); scanf("%lf", &price);
            updatePrice(list, sku, price);
            break;
        case 5:
            printf("Nhap SKU can tim: "); scanf("%s", sku);
            {
                Item* p = findBySku(list, sku);
                if (p) printf("%-10s %-20s %5d %8.2f\n", p->sku, p->name, p->qty, p->price);
                else printf("Khong tim thay!\n");
            }
            break;
        case 6:
            printf("Nhap chuoi ten can tim: "); getchar(); fgets(sub, sizeof(sub), stdin); sub[strcspn(sub, "\n")] = 0;
            findByName(list, sub);
            break;
        case 7:
            printf("Nhap muc canh bao ton: "); scanf("%d", &reorder);
            lowStock(list, reorder);
            break;
        case 8:
            printf("Tong gia tri ton kho: %.2f\n", totalValue(list));
            break;
        case 9:
            printAll(list);
            break;
        case 0:
            exit(0);
        }
    }
    return 0;
}
