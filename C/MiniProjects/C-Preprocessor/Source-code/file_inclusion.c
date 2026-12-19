#include "preprocessor.h"

void file_inclusion(FILE *ip, FILE *op){
	char string[200], filename[50];
	FILE *tfp;
	
	while ((fgets(string, 200, ip)) != NULL){
		if (getfilename(string,filename)){
			tfp = fopen(filename,"r");
			if (tfp == NULL){
				printf("\033[1;31mfatal error: %s: No such file or directory\n\033[0m",filename);
				exit(1);
			}
			if (tfp != NULL) {
				while((fgets(string, 200, tfp)) != NULL){
					fputs(string,op);
				}
				fclose(tfp);
			}
		}
		else {
			fputs(string,op);
		}
	}
}

