#include "student.h"

void sortRecord(sll *ptr) {

	if (ptr == 0){
		printf("\033[1;31mRecord storage is empty\n\033[0m");
		return;
	}
	
	char schoice;
	printf("\033[1;30mN/n : Sort with name\nP/p : Sort with percentage\nEnter choice: \033[0m");
	scanf(" %c",&schoice);
	if (schoice == 'N' || schoice == 'n'){
		sortbyName(ptr);
		printf("\033[1;32m********** Sorted by Name Successfully **********\n\n\033[-m");
	}
	else if(schoice == 'P' || schoice == 'p'){
		sortbyPercentage(ptr);
		printf("\033[1;32m********** Sorted by Percentage Successfully **********\n\n\033[0m");
	}
	else 
		printf("\033[1;31mInvalid Input\n\n\033[0m");
	
}
