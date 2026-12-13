// student.h

// Header files
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// difine
#define FILENAME "student.dat"

// Structure
typedef struct student
{
	int rollno;
	char name[50];
	float percentage;
	struct student *next;
}sll;

// core func prototypes
void addRecord(sll **);
void deleteRecord(sll **);
void show(sll *);
void modifyRecord(sll **);
void saveRecords(sll *);
void loadRecords(sll **);
void exitProcess(sll **);
void sortRecord(sll *);
void deleteRecordStorage(sll **, int);
void ReverseRecordStorage(sll **);

// helper func prototypes
void getValidName(char *);
float getValidPercentage(void);
int deletebyrollno(sll **,int );
int validrollno(int ,int ,sll **);
void sortbyRollno(sll *);
void sortbyName(sll *);
void sortbyPercentage(sll *);
void updateMatchedRecord(int , sll **);

