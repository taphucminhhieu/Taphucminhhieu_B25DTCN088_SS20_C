#include<stdio.h>

typedef struct khaiBao{
	char name [50];
	char age ;
	char phoneNumber [14];
}khaiBao;

int main() {
	khaiBao name ;
	khaiBao age ;
	khaiBao phoneNumber ;
	printf("name: ");
	scanf("%s",&name);
	printf("age: ");
	scanf("%s",&age);
	printf("phone:  ");
	scanf("%s",&phoneNumber);
	printf("name: %s . age: %s. phone number: %s .",name, age, phoneNumber);
}
