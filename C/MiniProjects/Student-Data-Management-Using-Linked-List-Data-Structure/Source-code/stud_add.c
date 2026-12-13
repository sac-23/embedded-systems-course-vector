#include "student.h"

void addRecord(sll **ptr) {

	sll *new = (sll *)malloc(sizeof(sll));
	getValidName(new->name);
	new->percentage = getValidPercentage();
	
	if (*ptr == 0){ 
		new->next = *ptr;
		new->rollno = 1;
		*ptr = new;
	}
	else { 
		sortbyRollno(*ptr);
		int rollno = 1;
		if ((*ptr)->rollno > rollno){  
			new->rollno = rollno; 
			new->next = *ptr; 
			*ptr = new;
			return;
		}
		else {
			sll* curr = (*ptr)->next, *pre = *ptr; 
			rollno++; 
			while(curr){ 
				if (curr->rollno == rollno){ 
					rollno++;
					pre = curr;
					curr = curr->next;
				}
				else { 
					break;
				}
			} 
			new->rollno = rollno; 
			new->next = pre->next;
			pre->next = new;
		}
		
	}
	printf("\033[1;32m********** Added Successfully **********\n\n\033[0m");

}
