#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Order {
    char orderID[20];
    char customerName[50];
    struct Date orderDate;
    double totalAmount;
    char status[20];
};
void inputOrders(struct Order orderList[], int *orderCount);
void displayOrders(struct Order orderList[], int orderCount);
void updateOrderStatus(struct Order orderList[], int orderCount);
void deleteOrder(struct Order orderList[], int *orderCount);
void sortOrdersByAmount(struct Order orderList[], int orderCount);
void searchOrderByID(struct Order orderList[], int orderCount);

int main() {
    struct Order orderList[100];
    int orderCount = 0;
    int choice;

    do {
        printf("\n===== MENU QUAN LY DON HANG =====\n");
        printf("1. Nhap thong tin don hang\n");
        printf("2. Hien thi don hang\n");
        printf("3. Cap nhat trang thai don hang\n");
        printf("4. Xoa don hang theo ma\n");
        printf("5. Sap xep don hang theo tong tien\n");
        printf("6. Tim kiem don hang theo ma\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: {
                inputOrders(orderList, &orderCount);
                break;
            }
            case 2: {
                displayOrders(orderList, orderCount);
                break;
            }
            case 3: {
                updateOrderStatus(orderList, orderCount);
                break;
            }
            case 4: {
                deleteOrder(orderList, &orderCount);
                break;
            }
            case 5: {
                sortOrdersByAmount(orderList, orderCount);
                break;
            }
            case 6: {
                searchOrderByID(orderList, orderCount);
                break;
            }
            case 7: {
                printf("Thoat chuong trinh...\n");
                break;
            }
            default: {
                printf("Lua chon khong hop le!\n");
            }
        }

    } while(choice != 7);

    return 0;
}
void inputOrders(struct Order orderList[], int *orderCount) {
    printf("Nhap so luong don hang: ");
    scanf("%d", orderCount);
    getchar();

    for(int i = 0; i < *orderCount; i++) {
        printf("\n--- Nhap don hang thu %d ---\n", i + 1);

        printf("Nhap ma don hang: ");
        fgets(orderList[i].orderID, sizeof(orderList[i].orderID), stdin);
        orderList[i].orderID[strcspn(orderList[i].orderID, "\n")] = 0;

        printf("Nhap ten khach hang: ");
        fgets(orderList[i].customerName, sizeof(orderList[i].customerName), stdin);
        orderList[i].customerName[strcspn(orderList[i].customerName, "\n")] = 0;

        printf("Nhap ngay dat: ");
        scanf("%d", &orderList[i].orderDate.day);
        printf("Nhap thang dat: ");
        scanf("%d", &orderList[i].orderDate.month);
        printf("Nhap nam dat: ");
        scanf("%d", &orderList[i].orderDate.year);
        getchar();

        printf("Nhap tong tien: ");
        scanf("%lf", &orderList[i].totalAmount);
        getchar();

        printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
        fgets(orderList[i].status, sizeof(orderList[i].status), stdin);
        orderList[i].status[strcspn(orderList[i].status, "\n")] = 0;
    }
}

void displayOrders(struct Order orderList[], int orderCount) {
    if(orderCount == 0) {
        printf("Danh sach don hang trong!\n");
        return;
    }

    for(int i = 0; i < orderCount; i++) {
        printf("\n--- Don hang thu %d ---\n", i + 1);
        printf("Ma don hang: %s\n", orderList[i].orderID);
        printf("Ten khach hang: %s\n", orderList[i].customerName);
        printf("Ngay dat: %d/%d/%d\n", orderList[i].orderDate.day,
               orderList[i].orderDate.month, orderList[i].orderDate.year);
        printf("Tong tien: %.2lf\n", orderList[i].totalAmount);
        printf("Trang thai: %s\n", orderList[i].status);
    }
}

void updateOrderStatus(struct Order orderList[], int orderCount) {
    char id[20];
    printf("Nhap ma don hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = -1;
    for(int i = 0; i < orderCount; i++) {
        if(strcmp(orderList[i].orderID, id) == 0) {
            pos = i;
            break;
        }
    }

    if(pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    printf("Nhap trang thai moi (Dang xu ly / Da giao / Huy): ");
    fgets(orderList[pos].status, sizeof(orderList[pos].status), stdin);
    orderList[pos].status[strcspn(orderList[pos].status, "\n")] = 0;
    printf("Da cap nhat trang thai!\n");
}

void deleteOrder(struct Order orderList[], int *orderCount) {
    char id[20];
    printf("Nhap ma don hang can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = -1;
    for(int i = 0; i < *orderCount; i++) {
        if(strcmp(orderList[i].orderID, id) == 0) {
            pos = i;
            break;
        }
    }

    if(pos == -1) {
        printf("Khong tim thay don hang!\n");
        return;
    }

    for(int i = pos; i < *orderCount - 1; i++) {
        orderList[i] = orderList[i + 1];
    }

    (*orderCount)--;
    printf("Da xoa don hang thanh cong!\n");
}

void sortOrdersByAmount(struct Order orderList[], int orderCount) {
    struct Order temp;
    for(int i = 0; i < orderCount - 1; i++) {
        for(int j = i + 1; j < orderCount; j++) {
            if(orderList[i].totalAmount > orderList[j].totalAmount) {
                temp = orderList[i];
                orderList[i] = orderList[j];
                orderList[j] = temp;
            }
        }
    }
    printf("Da sap xep don hang theo tong tien tang dan!\n");
}

void searchOrderByID(struct Order orderList[], int orderCount) {
    char id[20];
    printf("Nhap ma don hang can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < orderCount; i++) {
        if(strcmp(orderList[i].orderID, id) == 0) {
            printf("\n--- Thong tin don hang ---\n");
            printf("Ma don hang: %s\n", orderList[i].orderID);
            printf("Ten khach hang: %s\n", orderList[i].customerName);
            printf("Ngay dat: %d/%d/%d\n", orderList[i].orderDate.day,
                   orderList[i].orderDate.month, orderList[i].orderDate.year);
            printf("Tong tien: %.2lf\n", orderList[i].totalAmount);
            printf("Trang thai: %s\n", orderList[i].status);
            return;
        }
    }

    printf("Khong tim thay don hang!\n");
}

