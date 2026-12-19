#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define OUT_FILENAME "inputfile.i"

typedef struct macro{
    char name[50];
    char args[10][32];  
    int arg_count;      
    char value[200];
} Macro;

#define MAX_MACROS 100

// Core func prototype
void comment_removal(FILE *, FILE *);
void file_inclusion(FILE *, FILE *);
void Macro_handler(FILE *, FILE *);

// Helper func prototype
int getfilename(char *, char *);
int getMacro(char *, Macro *);
void subMacro(int ,char *, Macro *, FILE *fp);
int subMacroarg(Macro *, FILE *, char *); 
char* extractMacroNameAndArgs(char *, Macro *);
char* extractValue(char *, char*);
int getstring(char *, char *);
char* skipSpaces(char *);  
int isalphanumberic(char ch);
