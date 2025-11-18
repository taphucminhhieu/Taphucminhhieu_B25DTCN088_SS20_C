#include <stdio.h>
#include <string.h> 
#define NUM_STUDENTS_TO_ENTER 5
#define MAX_ARRAY_SIZE 50

typedef struct {
    int id;
    char name[50];
    int age;
    char phoneNumber[15];
} Student;


int main() {
    Student students[MAX_ARRAY_SIZE];
    int i;

    int next_id = 1; 

    if (NUM_STUDENTS_TO_ENTER > MAX_ARRAY_SIZE) {
        printf("Loi: So luong sinh vien nhap lon hon kich thuoc mang.\n");
        return 1;
    }

    for (i = 0; i < NUM_STUDENTS_TO_ENTER; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);
        
        students[i].id = next_id;
        
        printf("Ten: ");
        scanf("%49s", students[i].name);
        
        printf("Tuoi: ");
        scanf("%d", &students[i].age);

        printf("So dien thoai: ");
        scanf("%14s", students[i].phoneNumber);
        next_id++; 
    }
    for (i = 0; i < NUM_STUDENTS_TO_ENTER; i++) {
        printf("SV %d: ID=%d, Ten=%s, Tuoi=%d, SDT=%s\n", 
               i + 1, 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].phoneNumber);
    }
    return 0;
}
