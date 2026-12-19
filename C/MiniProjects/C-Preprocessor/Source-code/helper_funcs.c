#include "preprocessor.h"

int getfilename(char *in, char *out){
	
	int i = 0,j=0, flag1 = 0,flag2 = 0;
	char *target = "include", *p = skipSpaces(in);
	
	if (p[i] == '#'){
		i++;
		p = skipSpaces(&p[i]);
		i = 0; 
		while (1){ 
			if (target[j] == '\0')
				break;
			else if (p[i] == '\0'){		 
				flag1 = 0;
				break;
			}
			if (p[i] == target[j]){
				flag1 = 1;
				i++;
				j++;
			}
			else  {
				flag1 = 0;
				break;
			}
		}
		if (flag1){
			p = skipSpaces(&p[i]);
			i = 0;
			j=0;
			
			if (p[i] == '"'){ 
				i++;
				while (p[i] != '"') {
					if (p[i] == ' ' ||  p[i] == '\0'){
						flag2 = 0;
						break;
					}
					else {
						flag2 = 1;
						out[j++] = p[i];
						i++;
					}
				}
			}
			else if (p[i] == '<'){ 
				i++;
				while (p[i] != '>') {
					if (p[i] == ' ' ||  p[i] == '\0'){
						flag2 = 0;
						break;
					}
					else {
						flag2 = 1;
						out[j++] = p[i];
						i++;
					}
				}
			}
		}
	}
		
	if (flag1 && flag2){
		out[j] = '\0'; 
		return 1;
	}
	
	return 0;
}

int getMacro(char *line, Macro *row) {
	
	int i=0,j=0,x=0,flag1=0,flag2=0;
	char target[10] = "define", *p;
	while (line[i]){
		if (line[i] == '#'){
			p = skipSpaces(&line[i+1]);
			while (1) {
				if (target[x] == '\0')
					break;
				else if (p[j] == '\0'){
					flag1 = 0;
					break;
				} 
				if (target[x] == p[j]){
					flag1 = 1;
					x++;
					j++; 
				}
				else {
					flag1 = 0;
					break;
				}
			}
			if (flag1){
				p = skipSpaces(&p[j]);
				p = extractMacroNameAndArgs(p,row);
				p = skipSpaces(p);
				p = extractValue(p,row->value); 
			}
		}
		if (flag1){
			return 1;
		}
		i++;
	}
	return 0;
}

char* skipSpaces(char *str){
	int j = 0;
	while (str[j]){ 
		if (str[j] == ' '){
			j++;
		}
		else {
			break;
		}
	}
	return &str[j];

}

char* extractMacroNameAndArgs(char *str,Macro *row) {

	int nindex=0, i=0, argflag = 0,count=0,aindex=0;
	while (1){
		if (str[i] == ' ' || str[i] == '\n' || str[i] == '\0'){
		break;
		}
		else {
			if (str[i] == '('){
				i++; // moves to next char
				while (1) {
					if (str[i] == ')' || str[i] == '\0'){
						if (str[i] == ')'){
							row->args[count][aindex] = '\0';
							count++;
							i++;
						}
						break;
					}
					else {
						if (str[i] == ' '){
							i++; // moves to next char and continue
							continue;
						}
						else if (str[i] == ','){
							row->args[count][aindex] = '\0'; // Curr arg ends
							count++;
							aindex=0;
						}
						else {
							row->args[count][aindex++] = str[i];							
						}		
					}
					i++;
				}
				break;
			}
			row->name[nindex++] = str[i];
		}
		i++;
	}
	row->arg_count = count; 
	row->name[nindex] = '\0'; 
	
	return &str[i];
	
}

char* extractValue(char *str, char* val){

	int x=0, i=0;
	while (1){
		if (str[i] == '\n'|| str[i] == '\0'){
			break;
		}
		else {
			val[x++] = str[i];
		}
		i++;
	}
	
	while (x>0 && (val[x-1] == ' ' || val[x-1] == '\t'))
		x--;
	
	val[x] = '\0';	
	return &str[i];

}

void subMacro(int totalrow,char *line, Macro *table, FILE *fp){

	int i = 0, len = 0, row=0, matchflag = 0;
	char string[100];
	while (1){
		if (line[i] == '"' || line[i] == '\'') {
		    char quote = line[i];
		    fputc(line[i++], fp);

		    while (line[i] != '\0') {
		        fputc(line[i], fp);
		        if (line[i] == '\\' && line[i + 1] != '\0') {
		            i++;
		            fputc(line[i], fp);
		        } else if (line[i] == quote) {
		            i++;
		            break;
		        }
		        i++;
		    }
		    continue;
		}
		if (isalphanumberic(line[i])){ 
			len = getstring(&line[i], string);
			row = 0;
			while (row < totalrow){
				if ((strcmp(table[row].name, string)) == 0){
					//printf("%s\n",string);
					matchflag = 1;
					if (table[row].arg_count == 0)
						fputs(table[row].value,fp);
					else {
						int consumed = subMacroarg(&table[row], fp, &line[i + len]);
						if (consumed > 0)
						    len += consumed;
					}
					break;
				}
				row++;
			}
			if (matchflag==0){
				fputs(string, fp);
			}
		}
		else {
			if (line[i] == '\0') {
				break;
			}
			fputc(line[i],fp);
		}
		i = (len>0)? (i+len) : i+1;
		len = 0;
		matchflag = 0;
	}
	
}

int subMacroarg(Macro *row,FILE *fp,char *str){

	int i=0, arg=0,index=0,stack = 0;
	char subargs[row->arg_count][32];
	while (1) {
		if (str[i] == ','){
			subargs[arg][index++] = '\0';
			arg++;
			if (arg >= row->arg_count)
				break;
			index = 0;
		}
		else {
			if (str[i] == '\0'|| str[i] == ';')
				return -i;
			if (str[i] == '(') {
				stack++;
				if (stack !=1)
					subargs[arg][index++] = str[i];
			}	
			else if (str[i] == ')'){
				stack--;
				if (stack != 0)
					subargs[arg][index++] = str[i];
			}
			else {
				subargs[arg][index++] = str[i];
			}
		
		}
		if (stack == 0){
			subargs[arg][index] = '\0';
			arg++; 
			break;
		}
		i++;
	}
	if (arg > row->arg_count){
		printf("\033[1;31merror: macro \"%s\" passed %d arguments, but takes just %d\n\033[0m",row->name, arg, row->arg_count);
		exit(1);
	}
	else if (arg < row->arg_count){
		printf("\033[1;31merror: macro \"%s\" requires %d arguments, but only %d given \n\033[0m",row->name, row->arg_count, arg);
		exit(1);
	}
	char *val = row->value;
	char curr[32];
	int len = 0, currarg = 0,j=0;
	while (1){
		if (val[j] == '\0'){
			break;
		}
		else{
			if (isalphanumberic(val[j])){
				len = getstring(&val[j],curr);
				currarg = 0;
				int argmatched = 0;
				while (currarg < row->arg_count){
					if (strcmp(row->args[currarg],curr) == 0){
						fputs(subargs[currarg],fp);
						argmatched = 1;
						break;	
					}	
					currarg++;
				}
				if (argmatched==0)
					fputs(curr,fp);
				j += len;
			}
			else {
				fputc(val[j],fp);
				j++;
			}
		}
	}
	
	return i+1;
}

int getstring(char *str, char *mem){

	int x=0, i=0;
	
	while (1) {
		if (isalphanumberic(str[i])){
		  mem[x++] = str[i];
		}
		else {
			break;
		}
		i++;
	}
	mem[x] = '\0';	
	return x;
}


int isalphanumberic(char ch) {
	
	return ((ch >= 'A' && ch<= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || (ch == '_'));
}

