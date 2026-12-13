#include "student.h"

void show(sll *ptr) {
	printf("\n------------------------------------------------------------\n");
	if (ptr == 0){
		printf("\033[1;31mNo records found\n\033[0m");
		printf("------------------------------------------------------------\n\n");
		return;
	}
	printf("Rollno\t Name\t Percentage\n");
	printf("------------------------------------------------------------\n");
	while (ptr) {
		printf("%d\t %s\t %0.2f\n",ptr->rollno,ptr->name,ptr->percentage);
		ptr = ptr->next;
	}
	printf("------------------------------------------------------------\n\n");

}
