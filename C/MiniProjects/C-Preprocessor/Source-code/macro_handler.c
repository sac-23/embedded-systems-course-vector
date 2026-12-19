#include "preprocessor.h"

void Macro_handler(FILE *ifp, FILE *ofp){

	Macro table[MAX_MACROS];
	int count=0;
	char line[400];
	while (fgets(line,400,ifp) != NULL){
		if (getMacro(line,&table[count])){
			count++;
		}
		else {
			subMacro(count, line, table, ofp);
		}
	}
	return;
	
}
