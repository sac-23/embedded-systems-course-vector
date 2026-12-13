#include  "student.h"

void getValidName(char *name) {
	while (1) {
		printf("\033[1;30mEnter name: \033[0m");
		if (scanf(" %49[^\n]", name) == 1) {
			int hasChar = 0;
			for (int i = 0; name[i] != '\0'; i++) {
				if (name[i] != ' ' && name[i] != '\t') {
					hasChar = 1;
					break;
				}
			}
			if (hasChar) return;
		}
		printf("\033[1;31mName cannot be empty. Try again.\n\033[0m");
		while (getchar() != '\n');
	}
}

float getValidPercentage(void) {
	float pct;
	while (1) {
		printf("\033[1;30mEnter percentage (0.00 - 100.00): \033[0m");
		if (scanf("%f", &pct) != 1) {
			printf("\033[1;31mInvalid input. Enter a numeric value.\n\033[0m");
			while (getchar() != '\n');
			continue;
		}
		if (pct >= 0.00f && pct <= 100.00f) {
			return pct;
		}
		printf("\033[1;31mPercentage must be between 0.00 and 100.00.\n\033[0m");
	}
}


int deletebyrollno(sll** ptr, int targetrollno){

	
	if ((*ptr)->rollno == targetrollno){
		sll* temp = *ptr;
		*ptr = temp->next;
		free(temp);
		return 1;
	}	
	
	sll* curr = (*ptr)->next, *prev = *ptr;
	int flag=0;
	
	while (curr){
		if (curr->rollno == targetrollno){
			flag = 1;
			break;
		}
		prev = curr;
		curr = curr->next;	
	}
	if (!flag){
		printf("\033[1;31mUnknown rollno\n\033[0m");
		return 0;
	}
	
	prev->next = curr->next;
	free(curr);
	
	return 1;		
}	

int validrollno(int ran, int val, sll **arr) {
    int i = 0;
    while (i < ran) {
        if (arr[i]->rollno == val)
            return 1;
        i++;
    }
    return 0;
}


void sortbyRollno(sll *ptr) {
	
	sll *i = NULL, *j = NULL, temp;
	for (i=ptr; i->next != NULL; i= i->next){
		for (j= i->next; j != NULL; j=j->next){
			if (i->rollno > j->rollno){
				temp.rollno = i->rollno;
				strcpy(temp.name, i->name);
				temp.percentage = i->percentage;
					
				i->rollno = j->rollno;
				strcpy(i->name, j->name);
				i->percentage = j->percentage;
					
				j->rollno =  temp.rollno;
				strcpy(j->name, temp.name);
				j->percentage = temp.percentage;
			}
		}
	}

}


void sortbyName(sll *ptr){

	sll *i = NULL, *j = NULL, temp;
	for (i=ptr; i->next != NULL; i= i->next){
		for (j= i->next; j != NULL; j=j->next){
			if (strcmp(i->name,j->name)>0){
				temp.rollno = i->rollno;
				strcpy(temp.name, i->name);
				temp.percentage = i->percentage;
					
				i->rollno = j->rollno;
				strcpy(i->name, j->name);
				i->percentage = j->percentage;
					
				j->rollno =  temp.rollno;
				strcpy(j->name, temp.name);
				j->percentage = temp.percentage;
			}
		}
	}

}
void sortbyPercentage(sll *ptr) {

	sll *i = NULL, *j = NULL, temp;
	for (i=ptr; i->next != NULL; i= i->next){
		for (j= i->next; j != NULL; j=j->next){
			if (i->percentage < j->percentage){
				temp.rollno = i->rollno;
				strcpy(temp.name, i->name);
				temp.percentage = i->percentage;
					
				i->rollno = j->rollno;
				strcpy(i->name, j->name);
				i->percentage = j->percentage;
					
				j->rollno =  temp.rollno;
				strcpy(j->name, temp.name);
				j->percentage = temp.percentage;
			}
		}
	}

}

void updateMatchedRecord(int c, sll **marray) {
	if (c == 1) {
		printf("\nRollno\tName\tPercentage\n");
		printf("%d\t%s\t%0.2f\n", marray[0]->rollno, marray[0]->name, marray[0]->percentage);

		getValidName(marray[0]->name);
		marray[0]->percentage = getValidPercentage();
		printf("\033[1;32m********** Modified Successfully **********\n\n\033[0m");
	} 
	else if (c > 1) {
		int i = 0, mrollno;
		printf("Multiple Match found, choose rollno\n");
		printf("--------------------------------------------------------------------------------------\n");
		printf("Rollno\tName\tPercentage\n");
		printf("--------------------------------------------------------------------------------------\n");
		while (i < c) {
			printf("%d\t%s\t%0.2f\n", marray[i]->rollno, marray[i]->name, marray[i]->percentage);
			i++;
		}
		printf("--------------------------------------------------------------------------------------\n");
		printf("\nFrom the above records\nEnter rollno: ");
		scanf("%d", &mrollno);

		if (validrollno(c, mrollno, marray)) {
			i = 0;
			while (i < c) {
				if (marray[i]->rollno == mrollno)
					break;
				i++;
			}
			printf("\nRollno\tName\tPercentage\n");
			printf("%d\t%s\t%0.2f\n", marray[i]->rollno, marray[i]->name, marray[i]->percentage);

			getValidName(marray[i]->name);
			marray[i]->percentage = getValidPercentage();
			printf("\033[1;32m********** Modified Successfully **********\n\n\033[0m");
		} else {
			printf("\033[1;31mInvalid rollno\n\n\033[0m");
		}
	}
	free(marray); 
}

