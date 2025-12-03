#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 200
#define MAX_TRANS    500
#define PAGE_SIZE    10


typedef struct {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
} Product;

typedef struct {
    char transId[20];
    char productId[10];
    char type[5];
    char date[15];
    int amount;
} Transaction;

Product products[MAX_PRODUCTS] = {
{"HD001", "Banh dau xanh", "Hop", 100, 1},
{"HD002", "Bot ngo", "Kg", 20, 0},
{"HD003", "Nem chua", "Cai", 20, 1},
{"HD004", "Pizza", "Hop", 50, 1},
{"HD005", "Banh da", "Hop", 30, 1}};
Transaction trans[MAX_TRANS];
int productCount = 0;
int transactionCount = 0;

void generateTransId(char *id) {
    sprintf(id, "T%03d", transCount + 1);
}

int findProductIndex(char *pid) {
    for (int i = 0; i < productCount; i++)
        if (strcmp(products[i].productId, pid) == 0)
            return i;
    return -1;
}

void inputString(char *label, char *str, int size) {
    do {
        printf("%s: ", label);
        fflush(stdin);
        fgets(str, size, stdin);
        str[strcspn(str, "\n")] = '\0';
    } while (strlen(str) == 0);
}


void addProduct() {
    Product p;

    printf("\n--- THEM SAN PHAM MOI ---\n");

    while (1) {
        inputString("Nhap ma hang (unique)", p.productId, 10);

        if (findProductIndex(p.productId) != -1) {
            printf(">>> MA HANG DA TON TAI! Thu lai.\n");
        } else break;
    }

    inputString("Nhap ten hang", p.name, 50);
    inputString("Nhap don vi (Cai/Kg/Hop)", p.unit, 10);

    do {
        printf("Nhap so luong >= 0: ");
        scanf("%d", &p.qty);
        getchar();
    } while (p.qty < 0);

    p.status = 1;

    products[productCount++] = p;

    printf(">>> Them san pham thanh cong!\n");
}


void updateProduct() {
    char id[10];
    printf("\n--- CAP NHAT THONG TIN ---\n");
    inputString("Nhap ID san pham", id, 10);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf(">>> KHONG TIM THAY SAN PHAM!\n");
        return;
    }

    Product *p = &products[idx];

    inputString("Nhap ten moi", p->name, 50);
    inputString("Nhap don vi moi", p->unit, 10);

    do {
        printf("Nhap so luong moi >= 0: ");
        scanf("%d", &p->qty);
        getchar();
    } while (p->qty < 0);

    printf(">>> Cap nhat thanh cong!\n");
}


void lockProduct() {
    char id[10];
    printf("\n--- KHOA SAN PHAM ---\n");
    inputString("Nhap ID san pham", id, 10);

    int idx = findProductIndex(id);
    if (idx == -1) {
        printf(">>> KHONG TIM THAY!\n");
        return;
    }

    products[idx].status = 0;

    printf(">>> San pham da duoc khoa (status = 0)\n");
}


void searchProduct() {
    char key[50];
    printf("\n--- TRA CUU SAN PHAM ---\n");

    inputString("Nhap tu khoa", key, 50);

    printf("\nKET QUA TIM KIEM:\n");

    for (int i = 0; i < productCount; i++) {
        if (strcmp(products[i].productId, key) == 0 ||
            strstr(products[i].name, key) != NULL) {

            printf("ID: %s | %s | %s | SL: %d | Status: %d\n",
                products[i].productId,
                products[i].name,
                products[i].unit,
                products[i].qty,
                products[i].status);
        }
    }
}


void listProducts() {
    printf("\n--- DANH SACH SAN PHAM (PHAN TRANG) ---\n");

    int pages = (productCount + PAGE_SIZE - 1) / PAGE_SIZE;
    int page = 1;

    while (1) {
        int start = (page - 1) * PAGE_SIZE;
        int end = start + PAGE_SIZE;
        if (end > productCount) end = productCount;

        printf("\n--- Trang %d/%d ---\n", page, pages);

        for (int i = start; i < end; i++) {
            printf("%-10s | %-20s | %-6s | SL: %-4d | %s\n",
                products[i].productId,
                products[i].name,
                products[i].unit,
                products[i].qty,
                products[i].status ? "Con su dung" : "Het han");
        }

        printf("\nNhap n = next, p = prev, q = quit: ");
        char c = getchar();
        getchar();

        if (c == 'n' && page < pages) page++;
        else if (c == 'p' && page > 1) page--;
        else if (c == 'q') break;
    }
}


void sortByName() {
    for (int i = 0; i < productCount - 1; i++)
        for (int j = i + 1; j < productCount; j++)
            if (strcmp(products[i].name, products[j].name) > 0) {
                Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }

    printf(">>> Da sap xep theo ten (A-Z)\n");
}

void sortByQty() {
    for (int i = 0; i < productCount - 1; i++)
        for (int j = i + 1; j < productCount; j++)
            if (products[i].qty > products[j].qty) {
                Product t = products[i];
                products[i] = products[j];
                products[j] = t;
            }

    printf(">>> Da sap xep theo so luong (tang dan)\n");
}


void doTransaction(char *type) {
    char pid[10];
    int amount;

    printf("\n--- %s HANG ---\n", strcmp(type, "IN") == 0 ? "NHAP" : "XUAT");
    inputString("Nhap ID san pham", pid, 10);

    int idx = findProductIndex(pid);
    if (idx == -1) {
        printf(">>> KHONG TIM THAY SAN PHAM!\n");
        return;
    }

    Product *p = &products[idx];

    if (p->status == 0) {
        printf(">>> SAN PHAM DA KHOA, KHONG THE GIAO DICH!\n");
        return;
    }

    do {
        printf("Nhap so luong > 0: ");
        scanf("%d", &amount);
        getchar();
    } while (amount <= 0);

    if (strcmp(type, "OUT") == 0 && amount > p->qty) {
        printf(">>> KHONG DU HANG DE XUAT!\n");
        return;
    }

    if (strcmp(type, "IN") == 0)
        p->qty += amount;
    else
        p->qty -= amount;

    Transaction t;
    generateTransId(t.transId);
    strcpy(t.productId, pid);
    strcpy(t.type, type);
    strcpy(t.date, "2025-01-01");
    t.amount = amount;

    trans[transCount++] = t;

    printf(">>> Giao dich thanh cong!\n");
}


void history() {
    char pid[10];
    inputString("\nNhap ID san pham de xem lich su", pid, 10);

    printf("\n--- LICH SU GIAO DICH ---\n");

    for (int i = 0; i < transCount; i++) {
        if (strcmp(trans[i].productId, pid) == 0) {
            printf("%s | %s | %s | SL: %d\n",
                trans[i].transId,
                trans[i].productId,
                strcmp(trans[i].type, "IN") == 0 ? "Nhap" : "Xuat",
                trans[i].amount);
        }
    }
}


void menu() {
    printf("\n=====================================\n");
    printf("  QUAN LY CUA HANG TIEN LOI (C) \n");
    printf("=====================================\n");
    printf("1. Them san pham\n");
    printf("2. Cap nhat san pham\n");
    printf("3. Khoa san pham\n");
    printf("4. Tra cuu san pham\n");
    printf("5. Danh sach (phan trang)\n");
    printf("6. Sap xep\n");
    printf("7. Giao dich IN/OUT\n");
    printf("8. Lich su giao dich\n");
    printf("0. Thoat\n");
    printf("=====================================\n");
}

int main() {
    int c;

    while (1) {
        menu();
        printf("Nhap lua chon: ");
        scanf("%d", &c);
        getchar();

        switch (c) {
            case 1: addProduct(); break;
            case 2: updateProduct(); break;
            case 3: lockProduct(); break;
            case 4: searchProduct(); break;
            case 5: listProducts(); break;
            case 6:
                printf("1. Sap xep theo ten\n");
                printf("2. Sap xep theo so luong\n");
                scanf("%d", &c);
                getchar();
                if (c == 1) sortByName();
                if (c == 2) sortByQty();
                break;
            case 7:
                printf("1. Nhap hang\n");
                printf("2. Xuat hang\n");
                scanf("%d", &c);
                getchar();
                if (c == 1) doTransaction("IN");
                if (c == 2) doTransaction("OUT");
                break;
            case 8: history(); break;
            case 0: printf("Thoat...\n"); return 0;
            default: printf("Lua chon sai!\n");
        }
    }
}

