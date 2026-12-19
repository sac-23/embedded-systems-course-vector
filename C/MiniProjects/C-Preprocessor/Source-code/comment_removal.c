#include "preprocessor.h"

void comment_removal(FILE *ip, FILE *op) {
	char ch;
	int mflag = 0, sflag = 0;
	while ((ch = fgetc(ip)) != EOF){
		if (mflag == 0 && sflag == 0){
			if (ch == '"' || ch == '\'') {
				int quote = ch;
				fputc(ch, op);
				while ((ch = fgetc(ip)) != EOF) {
				    fputc(ch, op);
				    if (ch == '\\') {
				        if ((ch = fgetc(ip)) != EOF) 
				        	fputc(ch, op);
				    }
				    else if (ch == quote) {
				        break;
				    }
				}
			}
			else if (ch == '/'){ 
				if ((ch = fgetc(ip)) == '/'){
					sflag = 1;
				}
				else if (ch == '*'){
					mflag = 1;
				}
				else {
					fputc('/',op);
					fputc(ch,op);
				}	
			}
			else{
				fputc(ch,op);
			}
		}
		else if (mflag == 1){
			if (ch == '*'){
				if ((ch = fgetc(ip)) == '/'){
					mflag = 0;
				}
			}
		}
		else if (sflag == 1){
			if (ch == '\n'){
				sflag = 0;
				fputc(ch,op);
			}
		}
	}
	
}
