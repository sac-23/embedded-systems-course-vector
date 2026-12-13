#include "student.h"

void modifyRecord(sll **ptr){

	if (*ptr==0){
		printf("\033[1;1mRecords storage is empty\n\n\033[0m");
		return;
	}

	char mchoice;
	int mrollno;
	sll **marray=NULL, *curr = NULL;
	printf("\033[1;30mEnter which record to search for modification\n\nR/r : Search by roll number\nN/n : Search by name\nP/p : Search by percentage\nEnter Choice:\033[0m");
	scanf(" %c",&mchoice);
	
	if (mchoice == 'R' || mchoice == 'r'){
		int flag = 0;
		printf("\033[1;30mEnter rollno: \033[0m");
		scanf("%d",&mrollno);
		curr=*ptr;
		while (curr){
			if (curr->rollno == mrollno){
				flag = 1;
				break;
			}
			curr = curr->next;
		}
		if (!flag){
			printf("\033[1;31mNo rollno found\n\n\033[0m");
			return;
		}
	
		printf("\nRollno\tName\tPercentage\n");
		printf("%d\t%s\t%0.2f\n",curr->rollno,curr->name,curr->percentage);
		getValidName(curr->name);
		curr->percentage = getValidPercentage();
		free(marray);
		
	}
	else if (mchoice == 'N' || mchoice == 'n'){
		char mname[50];
		int c=0;
		getValidName(mname);
		curr=*ptr;		
		while (curr){
			if (strcmp(curr->name,mname)==0){
				c++;
				sll **p = (sll **)realloc(marray,c*sizeof(sll*));
				if (p==0){
					free(marray);
					printf("\033[1;31mMemory reallocation failed, try again later\n\n\033[0m");
					return;
				}
				marray = p;
				marray[c-1]=curr;
			}
			curr=curr->next;
		}
		if (c==0){
			printf("\033[1;31mNo Record found with name %s\n\n\033[0m",mname);
			free(marray);
			return ;
		}
		updateMatchedRecord(c, marray);
	}
	else if (mchoice == 'P' || mchoice == 'p'){
		float mpercentage;
		int c=0;
		mpercentage = getValidPercentage();
		curr=*ptr;
		while (curr){
			if (curr->percentage==mpercentage){
				c++;
				sll **p = (sll **)realloc(marray,c*sizeof(sll*));
				if (p==0){
					free(marray);
					printf("\033[1;31mMemory reallocation failed, try again later\n\n\033[0m");
					return;
				}
				marray = p;
				marray[c-1]=curr;
			}
			curr=curr->next;
		}
		if (c==0){
			printf("\033[1;31mNo Record found with percentage %0.2f\n\n\033[0m",mpercentage);
			free(marray);
			return ;
		}
		updateMatchedRecord(c, marray);
	}
	else{
		printf("\033[1;31mInvalid choice\n\n\033[0m");
		return;
	}

}
