#include "preprocessor.h"

int main(int argc, char **argv){
	
	if (argc != 2){
		printf("\033[1;31mUSAGE: ./mypreprocessor input_filename\n\033[0m");
		return 1;
	}	
	
	FILE *ifp = fopen(argv[1],"r");
	
	if (ifp == 0){
		printf("\033[1;31mFile not present\n\033[0m");
		return 1;
	}
	FILE *ofp = fopen(OUT_FILENAME,"w");
	
	FILE *tfp1 = fopen("temp1.txt", "w");
	file_inclusion(ifp, tfp1);
	fclose(ifp);
	fclose(tfp1);

	tfp1 = fopen("temp1.txt", "r");
	FILE *tfp2 = fopen("temp2.txt", "w");
	comment_removal(tfp1, tfp2);
	fclose(tfp1);
	fclose(tfp2);
	
	tfp2 = fopen("temp2.txt", "r");
	Macro_handler(tfp2, ofp);
	fclose(tfp2);
	fclose(ofp);
	
	remove("temp1.txt");
	remove("temp2.txt");
	
	
	return 0;

}

