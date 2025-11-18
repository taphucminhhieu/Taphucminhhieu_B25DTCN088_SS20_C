#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_SIZE 100
#define INITIAL_COUNT 5

typedef struct {
    int id;
    char name[50];
    float price;
} Dish;

void display_menu();
void print_dishes(Dish arr[], int count);
void add_dish(Dish arr[], int *count_ptr);
void edit_dish(Dish arr[], int count);
void delete_dish(Dish arr[], int *count_ptr);
void sort_menu(Dish arr[], int count);
void search_menu(Dish arr[], int count);

int compare_price_desc(const void *a, const void *b);
int compare_price_asc(const void *a, const void *b);
int compare_name_asc(const void *a, const void *b);
int linear_search_by_name(Dish arr[], int count, const char *search_name);
int binary_search_by_name(Dish arr[], int count, const char *search_name);


int main() {
    Dish menu[MAX_SIZE];
    int choice;
    
    menu[0] = (Dish){101, "Pho Bo", 45.0f};
    menu[1] = (Dish){102, "Bun Cha", 35.5f};
    menu[2] = (Dish){103, "Banh Mi", 20.0f};
    menu[3] = (Dish){104, "Com Tam", 40.0f};
    menu[4] = (Dish){105, "Che", 15.0f};

    int current_count = INITIAL_COUNT; 

    do {
        display_menu();
        printf("Nhap lua chon cua ban (1-7): ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = 0;
        } else {
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1: print_dishes(menu, current_count); break;
            case 2: add_dish(menu, &current_count); break;
            case 3: edit_dish(menu, current_count); break;
            case 4: delete_dish(menu, &current_count); break;
            case 5: sort_menu(menu, current_count); break;
            case 6: search_menu(menu, current_count); break;
            case 7: printf("\n--- Chuong trinh ket thuc. Tam biet! ---\n"); return 0;
            default: printf("\n[ERROR] Lua chon khong hop le. Vui long nhap lai.\n"); break;
        }
        printf("\n\n");
    } while (choice != 7);

    return 0;
}

int compare_price_desc(const void *a, const void *b) {
    Dish *dish_a = (Dish *)a;
    Dish *dish_b = (Dish *)b;
    if (dish_a->price < dish_b->price) return 1;
    if (dish_a->price > dish_b->price) return -1;
    return 0;
}

int compare_price_asc(const void *a, const void *b) {
    Dish *dish_a = (Dish *)a;
    Dish *dish_b = (Dish *)b;
    if (dish_a->price > dish_b->price) return 1;
    if (dish_a->price < dish_b->price) return -1;
    return 0;
}

int compare_name_asc(const void *a, const void *b) {
    Dish *dish_a = (Dish *)a;
    Dish *dish_b = (Dish *)b;
    return strcmp(dish_a->name, dish_b->name);
}

void display_menu() {
    printf("======================== MENU ========================\n");
    printf(" 1. In ra gia tri cac phan tu (1. member: value)   \n");
    printf(" 2. Them mot phan tu vao vi tri chi dinh           \n");
    printf(" 3. Sua mot phan tu o vi tri chi dinh              \n");
    printf(" 4. Xoa mot phan tu o vi tri chi dinh              \n");
    printf(" 5. Sap xep cac phan tu                            \n");
    printf("    a. Giam dan theo price                         \n");
    printf("    b. Tang dan theo price                         \n");
    printf(" 6. Tim kiem phan tu theo name nhap vao            \n");
    printf("    a. Tim kiem tuyen tinh                         \n");
    printf("    b. Tim kiem nhi phan                           \n");
    printf(" 7. Thoat                                          \n");
    printf("======================================================\n");
}

void print_dishes(Dish arr[], int count) {
    if (count == 0) { printf("\n[INFO] Menu hien tai dang trong.\n"); return; }
    printf("\n--- DANH SACH MON AN HIEN TAI (%d mon) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("%2d. ID: %d | Name: %-20s | Price: %.2f VND\n", i + 1, arr[i].id, arr[i].name, arr[i].price);
    }
}

void add_dish(Dish arr[], int *count_ptr) {
    if (*count_ptr >= MAX_SIZE) { printf("\n[ERROR] Menu da day.\n"); return; }
    int insert_pos;
    printf("\n[THEM MON] Nhap vi tri muon chen (1 den %d): ", *count_ptr + 1);
    if (scanf("%d", &insert_pos) != 1) { while (getchar() != '\n'); printf("[ERROR] Nhap lieu khong hop le.\n"); return; }
    int insert_index = insert_pos - 1; 
    if (insert_index < 0 || insert_index > *count_ptr) { printf("[ERROR] Vi tri chen khong hop le.\n"); return; }

    for (int i = *count_ptr; i > insert_index; i--) { arr[i] = arr[i - 1]; } 

    int new_id = 100;
    for (int i = 0; i < *count_ptr; i++) { if (arr[i].id > new_id) new_id = arr[i].id; }
    arr[insert_index].id = new_id + 1;

    printf("--- Nhap thong tin mon an moi ---\n");
    printf("ID tu dong: %d\n", arr[insert_index].id);
    printf("Name: ");
    while (getchar() != '\n');
    scanf("%49[^\n]%*c", arr[insert_index].name);
    printf("Price: ");
    scanf("%f", &arr[insert_index].price);

    (*count_ptr)++;
    printf("[SUCCESS] Da them mon %s vao vi tri %d.\n", arr[insert_index].name, insert_pos);
}

void edit_dish(Dish arr[], int count) {
    if (count == 0) { printf("\n[INFO] Menu trong, khong the sua.\n"); return; }
    int edit_pos;
    printf("\n[SUA MON] Nhap vi tri mon an muon sua (1 den %d): ", count);
    if (scanf("%d", &edit_pos) != 1) { while (getchar() != '\n'); printf("[ERROR] Nhap lieu khong hop le.\n"); return; }

    int edit_index = edit_pos - 1;
    if (edit_index < 0 || edit_index >= count) { printf("[ERROR] Vi tri sua khong hop le.\n"); return; }

    printf("--- Mon an hien tai o vi tri %d ---\n", edit_pos);
    printf("ID: %d | Name: %s | Price: %.2f\n", arr[edit_index].id, arr[edit_index].name, arr[edit_index].price);
    
    printf("[SUA] Nhap Name moi (Hien tai: %s): ", arr[edit_index].name);
    while (getchar() != '\n'); 
    scanf("%49[^\n]%*c", arr[edit_index].name);

    printf("[SUA] Nhap Price moi (Hien tai: %.2f): ", arr[edit_index].price);
    scanf("%f", &arr[edit_index].price);

    printf("[SUCCESS] Da cap nhat mon an o vi tri %d.\n", edit_pos);
}

void delete_dish(Dish arr[], int *count_ptr) {
    if (*count_ptr == 0) { printf("\n[INFO] Menu trong, khong the xoa.\n"); return; }
    int delete_pos;
    printf("\n[XOA MON] Nhap vi tri mon an muon xoa (1 den %d): ", *count_ptr);
    if (scanf("%d", &delete_pos) != 1) { while (getchar() != '\n'); printf("[ERROR] Nhap lieu khong hop le.\n"); return; }

    int delete_index = delete_pos - 1;
    if (delete_index < 0 || delete_index >= *count_ptr) { printf("[ERROR] Vi tri xoa khong hop le.\n"); return; }
    
    char deleted_name[50];
    strcpy(deleted_name, arr[delete_index].name);

    for (int i = delete_index; i < *count_ptr - 1; i++) { arr[i] = arr[i + 1]; }

    (*count_ptr)--;
    printf("[SUCCESS] Da xoa mon '%s' o vi tri %d.\n", deleted_name, delete_pos);
}

void sort_menu(Dish arr[], int count) {
    if (count < 2) { printf("\n[INFO] Can it nhat 2 mon de sap xep.\n"); return; }
    
    char sub_choice;
    printf("\n--- CHUC NANG SAP XEP ---\n");
    printf("a. Giam dan theo price\n");
    printf("b. Tang dan theo price\n");
    printf("Nhap lua chon (a/b): ");
    scanf(" %c", &sub_choice); 

    switch (sub_choice) {
        case 'a': qsort(arr, count, sizeof(Dish), compare_price_desc); printf("[SUCCESS] Da sap xep GIAM DAN theo Price.\n"); print_dishes(arr, count); break;
        case 'b': qsort(arr, count, sizeof(Dish), compare_price_asc); printf("[SUCCESS] Da sap xep TANG DAN theo Price.\n"); print_dishes(arr, count); break;
        default: printf("[ERROR] Lua chon khong hop le.\n"); break;
    }
}

void search_menu(Dish arr[], int count) {
    if (count == 0) { printf("\n[INFO] Menu trong, khong the tim kiem.\n"); return; }
    
    char sub_choice;
    char search_name[50];
    int found_index = -1;

    printf("\n--- CHUC NANG TIM KIEM THEO NAME ---\n");
    printf("Nhap Name mon an can tim: ");
    while (getchar() != '\n');
    scanf("%49[^\n]%*c", search_name);

    printf("a. Tim kiem tuyen tinh\n");
    printf("b. Tim kiem nhi phan\n");
    printf("Nhap lua chon (a/b): ");
    scanf(" %c", &sub_choice); 

    switch (sub_choice) {
        case 'a': found_index = linear_search_by_name(arr, count, search_name); printf("[INFO] Su dung TIM KIEM TUYEN TINH.\n"); break;
        case 'b': 
            qsort(arr, count, sizeof(Dish), compare_name_asc);
            found_index = binary_search_by_name(arr, count, search_name);
            printf("[INFO] Su dung TIM KIEM NHI PHAN.\n");
            break;
        default: printf("[ERROR] Lua chon khong hop le.\n"); return;
    }

    if (found_index != -1) {
        printf("\n[KET QUA] Tim thay mon '%s' o vi tri %d (ID: %d, Price: %.2f)\n", arr[found_index].name, found_index + 1, arr[found_index].id, arr[found_index].price);
    } else {
        printf("\n[KET QUA] Khong tim thay mon an co Name: %s\n", search_name);
    }
}

int linear_search_by_name(Dish arr[], int count, const char *search_name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(arr[i].name, search_name) == 0) { return i; }
    }
    return -1;
}

int binary_search_by_name(Dish arr[], int count, const char *search_name) {
    int left = 0;
    int right = count - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(arr[mid].name, search_name);

        if (cmp == 0) { return mid; } 
        else if (cmp < 0) { left = mid + 1; } 
        else { right = mid - 1; }
    }
    return -1;
}
