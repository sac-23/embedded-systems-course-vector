#include "student.h"

int main() {
	
	char choice;
	sll *hptr = NULL;
	loadRecords(&hptr);
	while (1){
		printf("\n\033[1;30m******** STUDENT RECORD MENU ********\na/A : Add new record\nd/D : Delete a record\ns/S : Show the list\nm/M : Modify a record\nv/V : Save records\ne/E : Exit\nt/T : Sort the list\nl/L : Delete all the records\nr/R : Reverse the list\n\nEnter your choice: \033[0m");
		scanf(" %c",&choice);
		choice &= ~(32);
		switch (choice){
		case 'A': addRecord(&hptr); break;
		case 'D': deleteRecord(&hptr); break;
		case 'S': show(hptr); break;
		case 'M': modifyRecord(&hptr); break;
		case 'V': saveRecords(hptr); break;
		case 'E': exitProcess(&hptr); break;
		case 'T': sortRecord(hptr); break;
		case 'L': deleteRecordStorage(&hptr,1); break;
		case 'R': ReverseRecordStorage(&hptr); break;
		default: printf("\033[1;33mInvalid choice\n\033[0m"); break;
		}
	}	


	return 0;
}

