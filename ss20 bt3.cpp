#include <stdio.h>

typedef struct {
    char name[50];
    int age;
    char phoneNumber[20];
} Student;

int main() {
    Student students[5];
    int i;
    for (i = 0; i < 5; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);
        printf("Ten: ");
        scanf("%49s", students[i].name);
        printf("Tuoi: ");
        scanf("%d", &students[i].age);
        printf("So dien thoai: ");
        scanf("%14s", students[i].phoneNumber);
    }
    for (i = 0; i < 5; i++) {
        printf("SV %d: Ten=%s, Tuoi=%d, SDT=%s\n", 
               i + 1, students[i].name, students[i].age, students[i].phoneNumber);
    }
    return 0;
}
