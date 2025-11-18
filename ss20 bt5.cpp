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
void edit_student_info(Student arr[], int count);

int main() {
    Student students[MAX_ARRAY_SIZE];

    students[0] = (Student){101, "Nguyen Van A", 20, "0901111111"};
    students[1] = (Student){102, "Nguyen Van B", 21, "0902222222"};
    students[2] = (Student){103, "Nguyen Van C", 22, "0903333333"};
    students[3] = (Student){104, "Nguyen Van D", 19, "0904444444"};
    students[4] = (Student){105, "Nguyen Van E", 20, "0905555555"};

    int current_student_count = INITIAL_COUNT;

    printf("--- Danh sach sinh vien ban dau (%d sinh vien) ---\n", current_student_count);
    print_students(students, current_student_count);

    edit_student_info(students, current_student_count);
    printf("\n--- Danh sach sinh vien sau khi chinh sua ---\n");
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

void edit_student_info(Student arr[], int count) {
    int search_id, i;
    int found_index = -1;

    printf("\n\n--- CHUC NANG CHINH SUA SINH VIEN ---\n");
    printf("Nhap ID sinh vien can chinh sua: ");
    if (scanf("%d", &search_id) != 1) {
        while(getchar() != '\n');
        printf("Loi nhap lieu ID.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        if (arr[i].id == search_id) {
            found_index = i;
            break;
        }
    }
    if (found_index == -1) {
        printf("-> KHONG TIM THAY sinh vien co ID: %d trong danh sach.\n", search_id);
    } else {
        printf("-> Tim thay sinh vien ID %d: Ten=%s, Tuoi=%d.\n", 
               arr[found_index].id, arr[found_index].name, arr[found_index].age);
        printf("Nhap TEN moi (hien tai: %s): ", arr[found_index].name);
        scanf("%49s", arr[found_index].name); 
        printf("Nhap TUOI moi (hien tai: %d): ", arr[found_index].age);
        if (scanf("%d", &arr[found_index].age) != 1) {
            while(getchar() != '\n'); 
            printf("Loi nhap lieu Tuoi. Thong tin Tuoi KHONG duoc cap nhat.\n");
        }

        printf("-> CHINH SUA THANH CONG cho sinh vien ID %d.\n", arr[found_index].id);
    }
}
