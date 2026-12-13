#include "student.h"

void ReverseRecordStorage(sll **ptr) {

	if (*ptr == 0){
		printf("\033[1;33mRecords storage is empty\n\n\033[0m");
		return;
	}
	
	sll *curr = *ptr, *prev = NULL, *next=NULL;
	
	while (curr){
		next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}	
	
	*ptr = prev;
	printf("\033[1;32m********** Record Storage reversed **********\n\n\033[0m");	
}

