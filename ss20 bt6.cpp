#include <stdio.h>
#include <string.h>
#define INITIAL_COUNT 5
#define MAX_ARRAY_SIZE 50
// Ğ?nh nghia c?u trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    char phoneNumber[15];
} Student;

void print_students(Student arr[], int count);
void add_new_student(Student arr[], int *count_ptr);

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

    add_new_student(students, &current_student_count);

    printf("\n--- Danh sach sinh vien sau khi them moi (%d sinh vien) ---\n", current_student_count);
    print_students(students, current_student_count);

    return 0;
}

void print_students(Student arr[], int count) {
    int i;
    if (count == 0) {
        printf("Mang hien tai khong co sinh vien nao.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        printf("ID: %d | Ten: %s | Tuoi: %d | SDT: %s\n", 
               arr[i].id, arr[i].name, arr[i].age, arr[i].phoneNumber);
    }
}

void add_new_student(Student arr[], int *count_ptr) {
    int current_count = *count_ptr; 
    
    printf("\n\n--- CHUC NANG THEM SINH VIEN MOI ---\n");

    if (current_count >= MAX_ARRAY_SIZE) {
        printf("Loi: Mang sinh vien da day (%d phan tu). Khong the them moi.\n", MAX_ARRAY_SIZE);
        return;
    }
    

    int new_index = current_count;

   
    int new_id = (current_count > 0) ? (arr[current_count - 1].id + 1) : 101;
    arr[new_index].id = new_id;

    printf("Nhap thong tin sinh vien moi (ID tu dong la %d):\n", new_id);

    while (getchar() != '\n'); 
    
    printf("Ten: ");
    scanf("%49[^\n]%*c", arr[new_index].name);
    
    printf("Tuoi: ");
    scanf("%d", &arr[new_index].age);
    
    printf("So dien thoai: ");
    scanf("%14s", arr[new_index].phoneNumber);
    (*count_ptr)++; 
    printf("-> THEM THANH CONG sinh vien ID %d vao vi tri %d.\n", new_id, new_index + 1);
}
