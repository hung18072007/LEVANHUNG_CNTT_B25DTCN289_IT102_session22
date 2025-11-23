#include<stdio.h>
#include<string.h>
struct Contact{
	char name[50];
	char phoneNumber[15];
	char email[50];
};
void addPerson(struct Contact person[],int *n);
void inputPerson(struct Contact person[],int n);
void searchPerson(struct Contact person[],int n);
void deletePerson(struct Contact person[],int *n);
int main(){
	struct Contact person[100];
	int n=0;
	int choice;
	do{
		printf("|--------------MENU---------------|\n");
		printf("|1.Them lien he moi               |\n");
		printf("|2.Hien thi tat ca thong tin      |\n");
		printf("|3.Tim kiem theo ten              |\n");
		printf("|4.Xoa lien he theo ho ten        |\n");
		printf("|_________________________________|\n");
		printf("Moi ban nhap lua chon cua ban:\n");
		scanf("%d",&choice);
		getchar();
		switch(choice){
			case 1:{
				addPerson(person,&n);
				break;
			}
			case 2:{
				inputPerson(person,n);
				break;
			}
			case 3:{
				searchPerson(person,n);
				break;
			}
			case 4:{
				deletePerson(person,&n);
				break;
			}
		}
	}while (choice!=5);
}
void addPerson(struct Contact person[],int *n){
	printf("Nhap ten:\n");
	fgets(person[*n].name,sizeof(person[*n].name),stdin);
	person[*n].name[strcspn(person[*n].name,"\n")]='\0';
	printf("Nhap so dien thoai:\n");
	fgets(person[*n].phoneNumber,sizeof(person[*n].phoneNumber),stdin);
	person[*n].phoneNumber[strcspn(person[*n].phoneNumber,"\n")]='\0';
	printf("Nhap emaiL:\n");
	fgets(person[*n].email,sizeof(person[*n].email),stdin);
	person[*n].email[strcspn(person[*n].email,"\n")]='\0';
	(*n)++;
    printf("Da them lien he!\n");
}
void inputPerson(struct Contact person[],int n){
	if (n == 0) {
        printf("Khong co lien he nao!\n");
        return;
    }

    printf("\n--- Danh sach lien he ---\n");
    for(int i=0;i<n;i++){
    	printf("Thong tin lien he thu %d\n",i+1);
    	printf("Ten: %s\n", person[i].name);
        printf("SDT: %s\n", person[i].phoneNumber);
        printf("Email: %s\n", person[i].email);
	}
}
void searchPerson(struct Contact person[],int n){
	if(n==0){
		printf("Khong co lien he nao!\n");
		return;
	}
	char searchName[50];
	printf("Nhap ten can tim:\n");
	fgets(searchName,sizeof(searchName),stdin);
	searchName[strcspn(searchName,"\n")]='\0';
	for(int i=0;i<n;i++){
		if(strcmp(person[i].name,searchName)==0){
			printf("Tim thay lien he:\n");
			printf("Ten: %s\n", person[i].name);
            printf("SDT: %s\n", person[i].phoneNumber);
            printf("Email: %s\n", person[i].email);
            return;
		}
	}
	printf("Khong tim thay lien he!\n");
}
void deletePerson(struct Contact person[],int *n){
	if (*n == 0) {
        printf("Danh ba rong!\n");
        return;
    }

    char deleteName[50];
    printf("Nhap ten muon xoa: ");
    fgets(deleteName, sizeof(deleteName), stdin);
    deleteName[strcspn(deleteName, "\n")] = 0;
    for(int i=0;i<*n;i++){
    	if(strcmp(person[i].name,deleteName)==0){
    		for(int j=0;j<*n-1;j++){
    			person[j]=person[j+1];
			}
			(*n)--;
			printf("Da xoa lien he thanh cong\n");
			return;
		}
	}
	printf("khong tim thay lien he can xoa!\n");
}

