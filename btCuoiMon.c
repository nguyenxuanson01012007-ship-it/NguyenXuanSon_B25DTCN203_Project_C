#include<stdio.h>
#include<string.h>
#include<stdlib.h>

typedef struct{
	int day,month,year;
}Date;

typedef struct{
	char productId[10];
	char name[50];
	char unit[10];
	int qty;
	int status;
}Product;

typedef struct {
	char transId[20];
	char productId[10];
	char type[5];
	Date date;
	int qty; 
}Transaction; 

void addProduct(Product ds[],int *n); 
int isDuplicateId(Product ds[], int n, char id[]); 
int isDuplicateName(Product ds[], int n, char name[]);                                             
void disPlayProduct(Product ds[],int n);                                  
void updateProduct(Product ds[],int n);
int duplicateProductName(Product ds[], int n, char name[], int currentIndex);                                                             
void lockIdProduct(Product ds[], int *n);                               
void delIdProduct(Product ds[], int *n);                                   
void searchProduct(Product ds[],int n);                       
void paginationProduct(Product ds[], int n);                       
void arrange(Product ds[],int n);     							
void transactions(Product ds [],int n, Transaction history[], int *sonCount);  
int confirmDateOrder(int day, int month, int year);                          
void showHistoryByProduct(Transaction history[], int sonCount);          


int main(){               
	
	Product ds[100] ={
	{"DH01","Kem","Hop",62,1},
	{"DH02","My tom","Hop",64,1},
	{"DH03","Banh my","Cai",78,1},
	{"DH04","Bat lua","Hop",54,1},
	{"DH05","Thuoc la","Hop",65,1},
	{"DH06","Com hop","Hop",45,1},
	{"DH07","Banh kem","Hop",14,1},
	{"DH08","Xuc xich","Cai",34,1},
	{"DH09","Sua Chua","Hop",94,1},
	{"DH10","Sua Milo","Hop",36,1},
	};
	
	Transaction history[100];
	int sonCount = 0;
	int chose;
	char choice;
	int n=10; 
	char select,vua;	
	
	do{                               
		system("cls");
		
		disPlayProduct(ds,n);
		printf("\n");
		
		printf("\n|---------------------------------|");
		printf("\n|    Quan ly cua hang tien loi    |");
		printf("\n|---------------------------------|");
		printf("\n| 1. Them mat hang moi            |");
		printf("\n| 2. Cap nhat thong tin           |");
		printf("\n| 3. Quan ly trang thai(Khoa/Xoa) |");
		printf("\n| 4. Tra cuu                      |");
		printf("\n| 5. Danh sach(Phan trang)        |");
		printf("\n| 6. Sap xep danh sach hang hoa   |");
		printf("\n| 7. Giao dich Xuat/Nhap          |");
		printf("\n| 8. Lich su giao dich            |");
		printf("\n| 9. Thoat                        |");
		printf("\n|---------------------------------|\n");
		
		printf("\nHay nhap lua chon cua ban : ");
		scanf(" %d",&chose);  
	
		fflush(stdin);
	
		switch(chose){
			case 1 :
				addProduct(ds,&n);
				break;
			case 2 :
				updateProduct(ds,n);	
				break;
			case 3 :	
				system("cls");
				do {

					disPlayProduct(ds,n);	 
					printf("\n|--------------------------|"); 
					printf("\n|    Quan ly san pham      |");
					printf("\n|--------------------------|"); 
					printf("\n| a. Khoa san pham         |");
					printf("\n| b. Xoa san pham          |");
					printf("\n| c. Quay lai              |");
					printf("\n|--------------------------|\n");
					
					printf("\nHay nhap lua chon cua ban : ");
					scanf(" %c",&select);
					
					switch(select){
						case 'a':		
							lockIdProduct(ds,&n);
							break;			
						case 'b':
							delIdProduct(ds,&n);
							break;
						case 'c':
							printf("\nQuay lai menu chinh \n");
							break;
						default:
							printf("\nLua chon khong hop le, vui long nhap lai!\n");
							break;
					}
				}while(select != 'c');
				break;
			case 4 :
				searchProduct(ds,n);
				break;
			case 5 :
				paginationProduct(ds,n);
				break;
			case 6 :
				arrange(ds,n);
				disPlayProduct(ds,n); 
				break;
			case 7 :
				system("cls"); 
				disPlayProduct(ds,n);
				transactions(ds,n,history,&sonCount);
				break;
			case 8 :
				do {	 
					printf("\n|------------------------------|"); 
					printf("\n|       Quan ly giao dich      |");
					printf("\n|------------------------------|"); 
					printf("\n| a. Thong tin giao dich       |");
					printf("\n| b. Quay lai                  |");
					printf("\n|------------------------------|\n");
					
					printf("\nHay nhap lua chon cua ban : ");
					scanf(" %c",&vua);
					
					switch(vua){
						case 'a':
							showHistoryByProduct(history,sonCount);		
							break;		
						case 'b':
							printf("\nQuay lai menu chinh \n");
							break;
						default:
							printf("\nLua chon khong hop le, vui long nhap lai!\n");
							break;
					}
				}while(vua != 'b');
				break;
			case 9 :
				system("cls");
				printf("\n\n\n\n\n\n\n\n\t\t\t\t\t\t BAN DA THOAT CHUONG TRINH  !!!");
				exit(0);
			default:
				printf("\nLoi - Hay nhap lai !");
				break;
		}
		do{
			printf("\nBan co muon tiep tuc khong (Y/N): ");
	        scanf(" %s",&choice); 
	        if(choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n'){
	        	printf("\nLoi - Hay nhap lai !");
			}
	        if(choice == 'N' || choice == 'n'){
				printf("\nThoat chuong trinh !");
				break;
			}
		}while(choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n');
	}while(choice == 'Y' || choice == 'y'); 
}

void addProduct(Product ds[], int *n){                                                // them
	int addCount;
	char strNumber[10];

	while (1){
		printf("Nhap so luong muon them: ");
		fgets(strNumber, 10, stdin);
		strNumber[strcspn(strNumber, "\n")] = '\0';
		if(strspn(strNumber, " \t") == strlen(strNumber)){
			printf("\nKhong duoc de trong!\n");
		}else {
			addCount = atoi(strNumber);
			if(addCount < 0){
				printf("\nPhai nhap so duong!\n");
			}			
			if(addCount == 0){
				printf("\nPhai nhap vao la so!\n");			
			}
			if(addCount > 0){
				break;
			}
		}
	}
    for (int i = 0; i < addCount; i++) {
        fflush(stdin);
		do{
		    printf("Nhap ma san pham: ");
		    fgets(ds[*n].productId, 50, stdin);
		    ds[*n].productId[strcspn(ds[*n].productId, "\n")] = '\0';
		 	
		    if (strspn(ds[*n].productId, " \t") == strlen(ds[*n].productId)) {
		        printf("\nMa san pham khong duoc rong! Hay nhap lai.\n");
		        continue;
		    }
		
		    if(isDuplicateId(ds, *n, ds[*n].productId)) {
		        printf("\nMa san pham da ton tai! Hay nhap lai.\n");
		        continue;
		    }
		    
		    break; 
		
		} while (strspn(ds[*n].productId, " \t") == strlen(ds[*n].productId) || isDuplicateId(ds, *n, ds[*n].productId));

        do {
            printf("Nhap ten san pham: ");
            fgets(ds[*n].name, 50, stdin);
            ds[*n].name[strcspn(ds[*n].name, "\n")] = '\0';
            
            if (strspn(ds[*n].name, " \t") == strlen(ds[*n].name)) {
		        printf("\nTen san pham khong duoc rong! Hay nhap lai.\n");
		        continue;
		    }
			
			
		    if (isDuplicateName(ds, *n, ds[*n].name)) {
		        printf("\nTen san pham da ton tai! Hay nhap lai.\n");
		        continue;
		    }
		} while(strspn(ds[*n].name, " \t") == strlen(ds[*n].name) || isDuplicateName(ds, *n, ds[*n].name));

		do {
			printf("Don vi hang hoa (Cai/KG/Hop): ");
			fgets(ds[*n].unit, 10, stdin);
			ds[*n].unit[strcspn(ds[*n].unit, "\n")] = '\0';
			if (strlen(ds[*n].unit) == 0) {
				printf("\nMang rong, vui long nhap lai!\n");
			}else if (strcmp(ds[*n].unit, "Cai") != 0 &&strcmp(ds[*n].unit, "KG")  != 0 &&strcmp(ds[*n].unit, "Hop") != 0) 
			{
				printf("\nVui long nhap dung (Cai/KG/Hop)!\n");
			}

		} while (strlen(ds[*n].unit) == 0 ||(strcmp(ds[*n].unit, "Cai") != 0 &&strcmp(ds[*n].unit, "KG")  != 0 &&strcmp(ds[*n].unit, "Hop") != 0));

		while (1){
			printf("\nNhap so luong ton kho: ");
			fgets(strNumber, 10, stdin);
			strNumber[strcspn(strNumber, "\n")] = '\0';
			if(strspn(strNumber, " \t") == strlen(strNumber)){
				printf("\nKhong duoc de trong!\n");
			} else {
				ds[*n].qty = atoi(strNumber);
				if(ds[*n].qty < 0){
					printf("\nPhai nhap so duong!\n");
				}			
				if(ds[*n].qty == 0){
					printf("\nPhai nhap vao la so!\n");			
				}
				if(ds[*n].qty > 0){
					break;
				}
			}
		}
		fflush(stdin);

		do {
			printf("Nhap trang thai (1: Con su dung, 0: Da het han): ");
            scanf("%d", &ds[*n].status);
			if(ds[*n].status != 1 && ds[*n].status != 0){
				printf("\nChi nhap duoc status 1 hoac 0.\n");
			}
		} while (ds[*n].status != 1 && ds[*n].status != 0);
		(*n)++;
    }
    printf("\nDa them thanh cong vao danh sach\n");
}

int isDuplicateId(Product ds[], int n, char id[]){                // kt trung  id
    for(int i = 0; i < n; i++){
        if(strcmp(ds[i].productId, id) == 0 ){
            return 1;  
        }
    }
    return 0;
}

int isDuplicateName(Product ds[], int n, char name[]){          // kt trung name
  for(int i = 0; i < n; i++){
        if(strcmp(ds[i].name, name) == 0 ){
            return 1;  
        }
    }
    return 0;
}

void disPlayProduct( Product ds[],int n){                                       // hien thi

 	printf("\n");
	for(int i=0;i<101;i++){
	 	printf("-");
	}
	printf("\n| %-12s | %-30s | %-16s | %-16s | %-10s |\n","Ma hang hoa","Ten hang hoa","Don vi hang hoa","So luong ton kho"," Trang thai");
	for(int i=0;i<101;i++){
	 	printf("-");
	}
	for(int i=0;i<n;i++){
		printf("\n| %-12s | %-30s | %-16s | %-16d | %-10s |\n",
			ds[i].productId,
			ds[i].name,
			ds[i].unit,
			ds[i].qty,
			ds[i].status==1 ?"Con su dung" : "  Het han  ");
		for(int i=0;i<101;i++){
	 		printf("-");
		}
	}
	printf("\n\n");
 }

void updateProduct(Product ds[], int n){ 
	char findId[10];
	int found = 0;
	char strNumber[10];

	fflush(stdin);
	do{
		printf("Nhap ma hang can tim: ");
	    fgets(findId, 10, stdin);
	    findId[strcspn(findId, "\n")] = '\0';
		if(strspn(findId, " \t") == strlen(findId)){
            printf("\nMang rong vui long nhap lai!\n");
		}
	} while (strspn(findId, " \t") == strlen(findId));

	for (int i = 0; i < n; i++) {
		if(strcmp(ds[i].productId, findId)== 0){
			do {
                printf("Nhap ten san pham moi: ");
                fgets(ds[i].name, 50, stdin);
                ds[i].name[strcspn(ds[i].name, "\n")] = '\0';
                if(strspn(ds[i].name, " \t") == strlen(ds[i].name)){
            	    printf("\nMang rong vui long nhap lai!\n");
            	    continue;
				}
	            if (duplicateProductName(ds, n, ds[i].name, i)){
	            	printf("\nTen da bi trung hay nhap lai!\n");
	            	continue;
				}
			} while(strspn(ds[i].name, " \t") == strlen(ds[i].name) || duplicateProductName(ds, n, ds[i].name, i));
			do {
				printf("Don vi hang hoa moi (Cai/KG/Hop): ");
				fgets(ds[i].unit, 10, stdin);
				ds[i].unit[strcspn(ds[i].unit, "\n")] = '\0';
				if (strlen(ds[i].unit) == 0) {
					printf("\nMang rong, vui long nhap lai!\n");
				}else if (strcmp(ds[i].unit, "Cai") != 0 &&
					strcmp(ds[i].unit, "KG")  != 0 &&
					strcmp(ds[i].unit, "Hop") != 0) 
				{
					printf("\nVui long nhap dung (Cai/KG/Hop)!\n");
				}

			} while (
				strlen(ds[i].unit) == 0 ||
				(strcmp(ds[i].unit, "Cai") != 0 &&
				strcmp(ds[i].unit, "KG")  != 0 &&
				strcmp(ds[i].unit, "Hop") != 0));

			while (1){
				printf("So luong ton kho: ");
				fgets(strNumber, 10, stdin);
				strNumber[strcspn(strNumber, "\n")] = '\0';
				if(strspn(strNumber, " \t") == strlen(strNumber)){
					printf("\nKhong duoc de trong!\n");
				} else {
					ds[i].qty = atoi(strNumber);
					if(ds[i].qty < 0){
						printf("\nPhai nhap so duong!\n");
					}			
					if(ds[i].qty == 0){
						printf("\nPhai nhap vao la so!\n");			
					}
					if(ds[i].qty > 0){
						break;
					}
				}
			}	
			printf("\nDa cap nhat thanh cong vao danh sach\n");
			found = 1;
		}
	}
	if(!found){
		printf("\nKhong tim thay san pham!\n");
	}
}

int duplicateProductName(Product ds[], int n, char name[], int currentIndex){
    for(int i = 0; i < n; i++){
        if(i == currentIndex) {
			continue;  
		}
        if(strcmp(ds[i].name, name) == 0){
            return 1;
        }
    }
    return 0;
}

void lockIdProduct(Product ds[], int *n){                                 // khoa
	
	char lockId[10];
	int foundLock=0;
		
	fflush(stdin);
			
	do{
		
		printf("\nNhap ma san pham muon khoa: ");
		
		fgets(lockId,10,stdin);
		lockId[strcspn(lockId,"\n")]='\0';
		
		if(strspn(lockId, " \t") == strlen(lockId)){
           	printf("\nMang rong vui long nhap lai!\n");
		}
		
	} while (strspn(lockId, " \t") == strlen(lockId));
	
	for(int i=0;i<*n;i++){
		if(strcmp(ds[i].productId,lockId)==0){
			ds[i].status=0; 
			printf("\nDa khoa san pham!\n");
			foundLock = 1;
			break;
		}
	}
	if(!foundLock){
		printf("\nKhong tim thay san pham!\n");		
	}
}

void delIdProduct(Product ds[], int *n){	                     		 // xoa

	char delId[10];
	
	do{	
	
		printf("\nNhap ma san pham muon xoa: ");
		fflush(stdin); 
		fgets(delId,10,stdin);
		delId[strcspn(delId,"\n")]='\0';
		if(strspn(delId, " \t") == strlen(delId)){
           	printf("\nMang rong vui long nhap lai!\n");
		}
	} while (strspn(delId, " \t") == strlen(delId));
	
	int foundDel = 0;
	for(int i=0;i<*n;i++){
		if(strcmp(ds[i].productId,delId)==0){
			for(int j=i;j<*n-1;j++){
				ds[j]=ds[j+1];
		}
		(*n)--;
		printf("\nDa xoa san pham!\n");
		foundDel = 1;
		break;
		}
	}
	if(!foundDel){
		printf("\nKhong tim thay san pham!\n");
	}
}

void searchProduct(Product ds[],int n){  
	char search[50]; 
	int found=0;
		
	fflush(stdin); 
	do{
		printf("\nHay nhap ten san pham hoac ID de tim kiem : ");
		fgets(search,50,stdin);
		search[strcspn(search,"\n")]='\0';
		
		if(strspn(search, " \t") == strlen(search)){
           	printf("\nMang rong vui long nhap lai!\n");
		}
	} while (strspn(search, " \t") == strlen(search));
	
	
	for(int i=0;i<n;i++){
		if(strcmp(ds[i].productId,search)==0 || strcmp(ds[i].name,search)==0){
			for(int i=0;i<101;i++){
	 			printf("-");
			}
			printf("\n|                                          Tim san pham                                             |\n");
			for(int i=0;i<101;i++){
	 			printf("-");
			}
			printf("\n| %-12s | %-30s | %-16s | %-16s | %-10s |\n","Ma hang hoa","Ten hang hoa","Don vi hang hoa","So luong ton kho"," Trang thai");
			for(int i=0;i<101;i++){
	 			printf("-");
			}
			
			printf("\n| %-12s | %-30s | %-16s | %-16d | %-10s |\n",
				ds[i].productId,
				ds[i].name,
				ds[i].unit,
				ds[i].qty,ds[i].status==1 ?"Con su dung" :"  Het han  ");

			for(int i=0;i<101;i++){
 				printf("-");
			}
			found=1;
		}
	}
	if(!found){
		printf("\nKhong tim thay san pham !");
		
	printf("\n\n");
	}
}

void paginationProduct(Product ds[], int n){   // case 5

    int page = 1;
    int itemsPerPage = 5;
    int totalPages =  n / itemsPerPage + (n % itemsPerPage == 0 ? 0:1 ); 
    char choose[10];  
    char inputPage[10];

	system("cls");
    while(1){

        int start = (page - 1) * itemsPerPage;
        int end =(start + itemsPerPage > n) ? n : start + itemsPerPage;

        for(int i=0;i<101;i++){
			printf("-");
		}
        printf("\n|                                     DANH SACH PHAN TRANG                                          |\n");
        for(int i=0;i<101;i++){
			printf("-");
		}
        printf("\n| %-12s | %-30s | %-16s | %-16s | %-10s |\n","Ma hang hoa","Ten hang hoa","Don vi hang hoa","So luong ton kho"," Trang thai");
        for(int i=0;i<101;i++){
			printf("-");
		}

        for(int i=start;i<end;i++){
            printf("\n| %-12s | %-30s | %-16s | %-16d | %-10s |\n",
                ds[i].productId,
                ds[i].name,
                ds[i].unit,
                ds[i].qty,
                ds[i].status==1 ? "Con su dung" : " Het han ");
            for(int j=0;j<101;j++){
				printf("-");
			}
        }

        while(1){
            printf("\nChuyen trang (c = co / k = khong): ");

            fgets(choose, sizeof(choose), stdin);
            choose[strcspn(choose, "\n")] = '\0';

            if(strlen(choose) == 0){
                printf("Khong duoc de trong! Hay nhap lai.\n");
                continue;
            }
            if(strlen(choose) > 1){
                printf("Chi nhap 1 ky tu! Hay nhap lai.\n");
                continue;
            }

            break;
        }

        if(choose[0] == 'k' || choose[0] == 'K')
            return;

        if(choose[0] == 'c' || choose[0] == 'C'){
            
            int newPage = 0;

            while(1){
                printf("Nhap trang (1-%d): ", totalPages);

                fgets(inputPage, sizeof(inputPage), stdin);
                inputPage[strcspn(inputPage, "\n")] = '\0';

                if(strlen(inputPage) == 0){
                    printf("Khong duoc de trong! Hay nhap lai.\n");
                    continue;
                }

                int valid = 1;
                for(int i=0; inputPage[i] != '\0'; i++){
                    if(inputPage[i] < '0' || inputPage[i] > '9'){
                        valid = 0;
                        break;
                    }
                }

                if(!valid){
                    printf("Chi duoc nhap so! Hay nhap lai.\n");
                    continue;
                }

                newPage = atoi(inputPage);

                if(newPage < 1 || newPage > totalPages){
                    printf("Trang khong hop le!\n");
                    continue;
                }

                break;
            }

            page = newPage;
        } 
        else {
            printf("\nLua chon khong hop le!\n");
        }
    }
}

void arrange(Product ds[],int n){                                             // case 6

	Product temp;
	
	for(int i=0;i<n-1;i++){
		for(int j=0;j<n-1-i;j++){
			if(strcmp(ds[j].name,ds[j+1].name)>0){
				temp=ds[j];
				ds[j]=ds[j+1];
				ds[j+1]=temp;
			}
		}
	}
	printf("\nDanh sach da sap xep theo thu tu tang dan theo ten \n");
}

void transactions(Product ds [],int n, Transaction history[], int *sonCount){      // case 7

	Transaction son;
	char id[10];
	int pos=-1;
	
	do{                                   
		fflush(stdin);
		printf("\nHay nhap ma san pham muon giao dich : ");
		fgets(id,10,stdin);
		id[strcspn(id,"\n")]='\0';
		
		if(strspn(id," \t") == strlen(id)){
           	printf("\nMang rong vui long nhap lai!\n");
		}
	} while (strspn(id," \t") == strlen(id));
		
	for (int i=0;i<n;i++){
		if(strcmp(ds[i].productId,id)==0){
			pos=i;
		}
	}
	
	if(pos==-1){
		printf("\nKhong tim thay sam pham ");
		return;
	}
	
	if(ds[pos].status ==0){
		printf("\nSan pham da bi khoa vui long chon san pham khac ");
		return;
	}
	
	sprintf(son.transId, " GD%3d", *sonCount + 1);
		
	do{
		fflush(stdin);
		
		printf("\nHay nhap loai giao dich (In/Out): ");
		fgets(son.type,5,stdin);
		son.type[strcspn(son.type,"\n")]='\0';
		
		if(strcmp(son.type,"In")!=0 &&strcmp(son.type,"in")!=0 && strcmp(son.type,"Out")!=0 &&strcmp(son.type,"out")!=0 || strspn(son.type," \t")==strlen(son.type)){
			printf("Loi - Hay nhap lai !");
		}	
	}while(strcmp(son.type,"In")!=0 && strcmp(son.type,"in")!=0 && strcmp(son.type,"Out")!=0 && strcmp(son.type,"out")!=0 || strspn(son.type," \t")==strlen(son.type));
	
	 do{
           printf("\n\nHay nhap ngay giao dich : ");
           scanf("%d",&son.date.day);
           
           printf("\n\nHay nhap thang giao dich : ");
           scanf("%d",&son.date.month);
		         
           printf("\n\nHay nhap nam giao dich(>2020) : ");
           scanf("%d",&son.date.year);
           getchar();
        
     }while(confirmDateOrder(son.date.day,son.date.month,son.date.year)==0);
		
	do{
		printf("\nHay nhap so luong hang hoa : ");
		scanf("%d",&son.qty);
		if(son.qty<0){
			printf("\nLoi - Hay nhap lai !");
		}
	}while(son.qty<0);
	
	if(strcmp(son.type,"Out")==0 || strcmp(son.type,"out")==0){
		if(son.qty>ds[pos].qty){
			printf("Loi - So luong xuat vuot qua trong kho");
			return; 
		}
		ds[pos].qty -= son.qty;
	}else{
		ds[pos].qty += son.qty;
	}
	
	strcpy(son.productId, ds[pos].productId);  
    history[*sonCount] = son;
    (*sonCount)++;

    printf("\nGiao dich thanh cong\n");
    
}

int confirmDateOrder(int day, int month, int year){             // ngay thang nam

    int success = 1;
    
    if(month==1 || month==3 || month==5 || month==7 || month==8 || month==10 || month==12){
        if(day<1 || day>31){
			success=0;
		}
    }
    else if(month==4 || month==6 || month==9 || month==11){
        if(day<1 || day>30){
			success=0;
		}
    }
    else if(month==2){
        if((year%4==0 && year%100!=0) || year%400==0){
            if(day<1 || day>29) success=0;
        } else {
            if(day<1 || day>28) success=0;
        }
    } else{
		success=0;
	}
	
    if(year<2020|| year>2025){
		success=0;
	}
    if(!success){
		printf("\nNgay thang nam khong hop le!");
    }
	return success;
}

void showHistoryByProduct(Transaction history[], int sonCount){      // lich su giao dich

	char id[10];
	int found=0;	
	system("cls"); 
	fflush(stdin);
	
	do{
		printf("\nHay nhap ma san pham : ");
		fgets(id,10,stdin);
		id[strcspn(id,"\n")]='\0';
		
		if(strspn(id, " \t") == strlen(id)){
           	printf("\nMang rong vui long nhap lai!\n");
		}
	} while (strspn(id, " \t") == strlen(id));
	
	system("cls");
	
	for(int i=0;i<70;i++){
		printf("-");
	}
	printf("\n|                         Lich su giao dich                          |\n");
	for(int i=0;i<70;i++){
		printf("-");
	}
	printf("\n| %-12s | %-12s | %-5s | %-12s | %-10s |\n","Ma giao dich ","Ma San Pham","Loai","Ngay giao dich","So luong");
	
	for(int i=0;i<70;i++){
		printf("-");
	}
	for(int i = 0; i < sonCount; i++){
		if(strcmp(history[i].productId, id) == 0){
			printf("\n| %-12s  | %-12s | %-5s | %2d/%2d/%4d     | %-10d |\n",
				history[i].transId,
				history[i].productId,
				history[i].type,
				history[i].date.day,
				history[i].date.month,
				history[i].date.year,
				history[i].qty);
				
			for(int i=0;i<70;i++){
				printf("-");
	  		}
	    found = 1;
		}
	}
	if(!found){
		printf("\n\n? Khong co lich su giao dich cho ma san pham nay!");
	}
	printf("\n");	
}
