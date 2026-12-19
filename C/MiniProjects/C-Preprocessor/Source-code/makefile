compile = cc
flag = -c

mypreprocessor: main.o comment_removal.o file_inclusion.o macro_handler.o helper_funcs.o
	$(compile) $^ -o $@

main.o: main.c
	$(compile) $(flag) $^

comment_removal.o: comment_removal.c
	$(compile) $(flag) $^

file_inclusion.o: file_inclusion.c
	$(compile) $(flag) $^

macro_handler.o: macro_handler.c
	$(compile) $(flag) $^

helper_funcs.o: helper_funcs.c
	$(compile) $(flag) $^
	
clear:
	@echo "cleaning up"
	@rm -vr *.o

