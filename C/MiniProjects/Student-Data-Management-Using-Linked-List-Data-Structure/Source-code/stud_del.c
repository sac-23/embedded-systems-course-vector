#include "student.h"

void deleteRecord(sll **ptr){
	
	if (*ptr == 0){ 
		printf("\033[1;31mRecords storage is empty\n\033[0m");
		return;
	}
	char dchoice, dname[50];
	int drollno, c=0;
	sll **dnarray = NULL;
	printf("\033[1;30m\nR/r : Enter roll number to delete\nN/n : Enter name to delete\nEnter choice :\033[0m");
	scanf(" %c",&dchoice);
	if (dchoice  == 'N' || dchoice == 'n'){
		getValidName(dname);
		sll *temp = *ptr;
		while (temp){
			if (strcmp(dname,temp->name)==0){
				c++;
				sll **p = (sll **)realloc(dnarray, c*sizeof(sll*));
				if (p == 0){
					printf("\033[1;31mMemory rellocation failed, try  again later\n\033[0m");
					free(dnarray);
				 	return;
				}	
				dnarray = p;
				dnarray[c-1] = temp;
			}
			temp = temp->next;
		}
		if (c==0){
			printf("\033[1;31mNo Record found with name %s\n\n\033[0m",dname);
			free(dnarray);
			return ;
		}
		else if (c == 1){
			deletebyrollno(ptr,dnarray[c-1]->rollno);
			printf("\033[1;32m********** Deleted Successfully **********\n\n\033[0m");
			free(dnarray);
			return ;
		}
		else {	
			int i=0;
			printf("Multiple Match found, choose rollno\n");
			printf("--------------------------------------------------------------------------------------\n");
			printf("Rollno\tName\tPercentage\n");
			printf("--------------------------------------------------------------------------------------\n");
			while (i<c){
				printf("%d\t%s\t%0.2f\n",dnarray[i]->rollno,dnarray[i]->name,dnarray[i]->percentage);
				i++;
			}
			printf("--------------------------------------------------------------------------------------\n");
			printf("\nFrom the above records\nEnter rollno: ");
			scanf("%d",&drollno);
			if (validrollno(c,drollno,dnarray)){
				deletebyrollno(ptr,drollno);
				printf("\033[1;32m********** Deleted Successfully **********\n\n\033[0m");	
			}
			else {
				printf("\033[1;31mInvalid rollno\n\n\033[0m");
				free(dnarray);
				return ;
			}
			
		}
		free(dnarray);
	}
	else if (dchoice == 'R' || dchoice == 'r'){
		printf("\n\033[1;30mEnter rollno: \033[m");
		scanf("%d",&drollno);
		if (deletebyrollno(ptr,drollno))
		printf("\033[1;32m********** Deleted Successfully **********\n\n\033[0m");
		
	}
	else 
		printf("\033[1;31mInvalid choice\n\n\033[0m");

}

void deleteRecordStorage(sll **ptr, int f){
	
	if (*ptr == 0){ 
		printf("\033[1;31mRecords storage is empty\n\n\033[0m");
		return;
	}
	
	sll* del = *ptr, *temp;
	while (del){
		temp = del->next;
		free(del);
		del = temp;  
	}
	*ptr = NULL;
	if (f)
	printf("\033[1;32m********** All records deleted seuccessfully **********\n\n\033[0m");
}


void exitProcess(sll **ptr){
	
	char echoice;
	printf("\033[1;30mS/s : Save and exit\nE/e : Exit without saving\nEnter choice: \033[0m");
	scanf(" %c",&echoice);
	
	if (echoice == 'S' || echoice == 's'){
		saveRecords(*ptr);
		deleteRecordStorage(ptr,0);
		printf("\033[1;36mNice to work with you byee...\n\033[0m");
		exit(0);
		}
	else if (echoice == 'E' || echoice == 'e'){
		deleteRecordStorage(ptr,0);
		printf("\033[1;36mNice to work with you byee...\n\033[m");
		exit(0);
	}
	else 
		printf("\033[1:31Invalid Choice\n\033[0m");
}
