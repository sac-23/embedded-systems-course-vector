#include "student.h"

void saveRecords(sll *ptr){

	FILE *fp = fopen(FILENAME,"w");
	
	sll* curr=ptr;
	while (curr){
		fprintf(fp,"%d\t%s\t%0.2f\n",curr->rollno,curr->name,curr->percentage);
		curr = curr->next;
	}
	
	printf("\033[1;32m********** The Records are saved successfully **********\n\n\033[0m");
	fclose(fp);
}

void loadRecords(sll **ptr){
	
	FILE *fp = fopen(FILENAME, "r");
	if (fp==0){
		return;
	}
	sll *new = NULL, *temp = NULL;
	while (1){
		new = (sll *)malloc(sizeof(sll));
		if (fscanf(fp,"%d\t%49[^\t]\t%f",&new->rollno,new->name,&new->percentage) == EOF){
			free(new);
			break;
		}
		new->next = 0;
		if (*ptr == 0){
			*ptr = new;
			temp = new;
		}
		else {
			temp->next = new;
			temp = new;
		}
	}
	fclose(fp);
}	
