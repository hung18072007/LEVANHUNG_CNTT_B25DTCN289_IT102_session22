#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Student {
    char studentID[20];
    char fullName[50];
    struct Date birthDate;
    char address[50];
    char phoneNumber[20];
};
void inputStudentList(struct Student studentList[], int *studentCount);
void displayStudentList(struct Student studentList[], int studentCount);
void addStudent(struct Student studentList[], int *studentCount);
void deleteStudent(struct Student studentList[], int *studentCount);
void updateStudent(struct Student studentList[], int studentCount);
void sortStudentsByName(struct Student studentList[], int studentCount);
void searchStudentByID(struct Student studentList[], int studentCount);

int main() {
    struct Student studentList[100];
    int studentCount = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap danh sach sinh vien\n");
        printf("2. Hien thi danh sach sinh vien\n");
        printf("3. Them sinh vien vao cuoi danh sach\n");
        printf("4. Xoa sinh vien theo ma\n");
        printf("5. Cap nhat thong tin sinh vien theo ma\n");
        printf("6. Sap xep theo ho ten A-Z\n");
        printf("7. Tim kiem sinh vien theo ma\n");
        printf("8. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: {
                inputStudentList(studentList, &studentCount);
                break;
            }
            case 2: {
                displayStudentList(studentList, studentCount);
                break;
            }
            case 3: {
                addStudent(studentList, &studentCount);
                break;
            }
            case 4: {
                deleteStudent(studentList, &studentCount);
                break;
            }
            case 5: {
                updateStudent(studentList, studentCount);
                break;
            }
            case 6: {
                sortStudentsByName(studentList, studentCount);
                break;
            }
            case 7: {
                searchStudentByID(studentList, studentCount);
                break;
            }
            case 8: {
                printf("Thoat chuong trinh...\n");
                break;
            }
            default: {
                printf("Lua chon khong hop le!\n");
            }
        }
    } while(choice != 8);

    return 0;
}

void inputStudentList(struct Student studentList[], int *studentCount) {
    printf("Nhap so luong sinh vien: ");
    scanf("%d", studentCount);
    getchar();

    for (int i = 0; i < *studentCount; i++) {
        printf("\n--- Nhap sinh vien thu %d ---\n", i + 1);

        printf("Nhap ma sinh vien: ");
        fgets(studentList[i].studentID, sizeof(studentList[i].studentID), stdin);
        studentList[i].studentID[strcspn(studentList[i].studentID, "\n")] = 0;

        printf("Nhap ho va ten: ");
        fgets(studentList[i].fullName, sizeof(studentList[i].fullName), stdin);
        studentList[i].fullName[strcspn(studentList[i].fullName, "\n")] = 0;

        printf("Nhap ngay sinh: ");
        scanf("%d", &studentList[i].birthDate.day);
        printf("Nhap thang sinh: ");
        scanf("%d", &studentList[i].birthDate.month);
        printf("Nhap nam sinh: ");
        scanf("%d", &studentList[i].birthDate.year);
        getchar();

        printf("Nhap dia chi: ");
        fgets(studentList[i].address, sizeof(studentList[i].address), stdin);
        studentList[i].address[strcspn(studentList[i].address, "\n")] = 0;

        printf("Nhap dien thoai: ");
        fgets(studentList[i].phoneNumber, sizeof(studentList[i].phoneNumber), stdin);
        studentList[i].phoneNumber[strcspn(studentList[i].phoneNumber, "\n")] = 0;
    }
}

void displayStudentList(struct Student studentList[], int studentCount) {
    if(studentCount == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        printf("\n--- Sinh vien thu %d ---\n", i + 1);
        printf("Ma SV: %s\n", studentList[i].studentID);
        printf("Ho va ten: %s\n", studentList[i].fullName);
        printf("Ngay sinh: %d/%d/%d\n", studentList[i].birthDate.day,
               studentList[i].birthDate.month, studentList[i].birthDate.year);
        printf("Dia chi: %s\n", studentList[i].address);
        printf("Dien thoai: %s\n", studentList[i].phoneNumber);
    }
}

void addStudent(struct Student studentList[], int *studentCount) {
    int i = *studentCount;

    printf("\n--- Nhap sinh vien moi ---\n");

    printf("Nhap ma sinh vien: ");
    fgets(studentList[i].studentID, sizeof(studentList[i].studentID), stdin);
    studentList[i].studentID[strcspn(studentList[i].studentID, "\n")] = 0;

    printf("Nhap ho va ten: ");
    fgets(studentList[i].fullName, sizeof(studentList[i].fullName), stdin);
    studentList[i].fullName[strcspn(studentList[i].fullName, "\n")] = 0;

    printf("Nhap ngay sinh: ");
    scanf("%d", &studentList[i].birthDate.day);
    printf("Nhap thang sinh: ");
    scanf("%d", &studentList[i].birthDate.month);
    printf("Nhap nam sinh: ");
    scanf("%d", &studentList[i].birthDate.year);
    getchar();

    printf("Nhap dia chi: ");
    fgets(studentList[i].address, sizeof(studentList[i].address), stdin);
    studentList[i].address[strcspn(studentList[i].address, "\n")] = 0;

    printf("Nhap dien thoai: ");
    fgets(studentList[i].phoneNumber, sizeof(studentList[i].phoneNumber), stdin);
    studentList[i].phoneNumber[strcspn(studentList[i].phoneNumber, "\n")] = 0;

    (*studentCount)++;
    printf("Da them sinh vien thanh cong!\n");
}

void deleteStudent(struct Student studentList[], int *studentCount) {
    char id[20];
    printf("Nhap ma sinh vien can xoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = -1;
    for(int i = 0; i < *studentCount; i++) {
        if(strcmp(studentList[i].studentID, id) == 0) {
            pos = i;
            break;
        }
    }

    if(pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    for(int i = pos; i < *studentCount - 1; i++) {
        studentList[i] = studentList[i + 1];
    }

    (*studentCount)--;
    printf("Da xoa sinh vien thanh cong!\n");
}

void updateStudent(struct Student studentList[], int studentCount) {
    char id[20];
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int pos = -1;
    for(int i = 0; i < studentCount; i++) {
        if(strcmp(studentList[i].studentID, id) == 0) {
            pos = i;
            break;
        }
    }

    if(pos == -1) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    printf("\n--- Nhap thong tin moi ---\n");

    printf("Nhap ho va ten: ");
    fgets(studentList[pos].fullName, sizeof(studentList[pos].fullName), stdin);
    studentList[pos].fullName[strcspn(studentList[pos].fullName, "\n")] = 0;

    printf("Nhap ngay sinh: ");
    scanf("%d", &studentList[pos].birthDate.day);
    printf("Nhap thang sinh: ");
    scanf("%d", &studentList[pos].birthDate.month);
    printf("Nhap nam sinh: ");
    scanf("%d", &studentList[pos].birthDate.year);
    getchar();

    printf("Nhap dia chi: ");
    fgets(studentList[pos].address, sizeof(studentList[pos].address), stdin);
    studentList[pos].address[strcspn(studentList[pos].address, "\n")] = 0;

    printf("Nhap dien thoai: ");
    fgets(studentList[pos].phoneNumber, sizeof(studentList[pos].phoneNumber), stdin);
    studentList[pos].phoneNumber[strcspn(studentList[pos].phoneNumber, "\n")] = 0;

    printf("Da cap nhat sinh vien thanh cong!\n");
}

void sortStudentsByName(struct Student studentList[], int studentCount) {
    struct Student temp;
    for(int i = 0; i < studentCount - 1; i++) {
        for(int j = i + 1; j < studentCount; j++) {
            if(strcmp(studentList[i].fullName, studentList[j].fullName) > 0) {
                temp = studentList[i];
                studentList[i] = studentList[j];
                studentList[j] = temp;
            }
        }
    }
    printf("Da sap xep sinh vien theo ho ten A-Z!\n");
}

void searchStudentByID(struct Student studentList[], int studentCount) {
    char id[20];
    printf("Nhap ma sinh vien can tim: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    for(int i = 0; i < studentCount; i++) {
        if(strcmp(studentList[i].studentID, id) == 0) {
            printf("\n--- Thong tin sinh vien ---\n");
            printf("Ma SV: %s\n", studentList[i].studentID);
            printf("Ho va ten: %s\n", studentList[i].fullName);
            printf("Ngay sinh: %d/%d/%d\n", studentList[i].birthDate.day,
                   studentList[i].birthDate.month, studentList[i].birthDate.year);
            printf("Dia chi: %s\n", studentList[i].address);
            printf("Dien thoai: %s\n", studentList[i].phoneNumber);
            return;
        }
    }

    printf("Khong tim thay sinh vien!\n");
}

