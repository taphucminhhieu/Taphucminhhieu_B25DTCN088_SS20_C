#include <stdio.h>
#include <string.h>
#define INITIAL_COUNT 5
#define MAX_ARRAY_SIZE 50
typedef struct {
    int id;
    char name[50];
    int age;
    char phoneNumber[15];
} Student;

void print_students(Student arr[], int count);
void insert_student(Student arr[], int *count_ptr);

int main() {
    Student students[MAX_ARRAY_SIZE];
    students[0] = (Student){101, "Nguyen Van A", 20, "0901111111"};
    students[1] = (Student){102, "Tran Thi B", 21, "0902222222"};
    students[2] = (Student){103, "Le Van C", 22, "0903333333"};
    students[3] = (Student){104, "Pham Thi D", 19, "0904444444"};
    students[4] = (Student){105, "Hoang Van E", 20, "0905555555"};

    int current_student_count = INITIAL_COUNT; 

    printf("--- Danh sach sinh vien ban dau (%d sinh vien) ---\n", current_student_count);
    print_students(students, current_student_count);

    insert_student(students, &current_student_count);

    printf("\n--- Danh sach sinh vien sau khi chen (%d sinh vien) ---\n", current_student_count);
    print_students(students, current_student_count);

    return 0;
}

void print_students(Student arr[], int count) {
    int i;
    if (count == 0) {
        printf("Mang hien tai KHONG co sinh vien nao.\n");
        return;
    }
    printf("-----------------------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("Vi tri %2d: ID=%d | Ten: %-20s | Tuoi: %d | SDT: %s\n", 
               i + 1, arr[i].id, arr[i].name, arr[i].age, arr[i].phoneNumber);
    }
    printf("-----------------------------------------------------------------\n");
}

void insert_student(Student arr[], int *count_ptr) {
    int current_count = *count_ptr; 
    int insert_pos;
    int i;

    printf("\n\n--- CHUC NANG CHEN SINH VIEN MOI ---\n");

    if (current_count >= MAX_ARRAY_SIZE) {
        printf("Loi: Mang sinh vien da day (%d phan tu). Khong the them moi.\n", MAX_ARRAY_SIZE);
        return;
    }

    printf("Tong so sinh vien hien tai: %d. Ban co the chen tu vi tri 1 den %d.\n", current_count, current_count + 1);
    printf("Nhap vi tri muon chen (1-based): ");
    if (scanf("%d", &insert_pos) != 1) {
        while(getchar() != '\n');
        printf("Loi nhap lieu vi tri.\n");
        return;
    }

    int insert_index = insert_pos - 1; 

    if (insert_index < 0 || insert_index > current_count) {
        printf("Loi: Vi tri chen khong hop le. Vi tri phai tu 1 den %d.\n", current_count + 1);
        return;
    }

    for (i = current_count; i > insert_index; i--) {
        arr[i] = arr[i - 1]; 
    }

    printf("Nhap thong tin sinh vien moi de chen vao vi tri %d:\n", insert_pos);
    

    int new_id = 101; 
    if (current_count > 0) {
        int max_id = 0;
        for (int k = 0; k < current_count; k++) {
            if (arr[k].id > max_id) {
                max_id = arr[k].id;
            }
        }
        new_id = max_id + 1;
    }

    arr[insert_index].id = new_id;
    
    while (getchar() != '\n');
    
    printf("Ten (ID tu dong la %d): ", new_id);
    scanf("%49[^\n]%*c", arr[insert_index].name);
    
    printf("Tuoi: ");
    scanf("%d", &arr[insert_index].age);
    
    printf("So dien thoai: ");
    scanf("%14s", arr[insert_index].phoneNumber);

    (*count_ptr)++; 

    printf("-> CHEN THANH CONG sinh vien ID %d vao vi tri %d.\n", new_id, insert_pos);
}
