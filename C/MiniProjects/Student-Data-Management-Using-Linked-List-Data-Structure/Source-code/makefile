compile = cc
flag = -c
student: stud_main.o stud_add.o stud_del.o stud_mod.o stud_file.o stud_show.o stud_sort.o stud_reverse.o helper_funcs.o 
	$(compile) $^ -o $@
stud_main.o: stud_main.c
	$(compile) $(flag) $^
stud_add.o: stud_add.c
	$(compile) $(flag) $^
stud_del.o: stud_del.c
	$(compile) $(flag) $^
stud_mod.o: stud_mod.c
	$(compile) $(flag) $^
stud_file.o: stud_file.c
	$(compile) $(flag) $^
stud_show.o: stud_show.c
	$(compile) $(flag) $^
stud_sort.o: stud_sort.c
	$(compile) $(flag) $^
stud_reverse.o: stud_reverse.c
	$(compile) $(flag) $^	
helper_funcs.o: helper_funcs.c
	$(compile) $(flag) $^
clear: 
	@echo "cleaning up"
	@rm -vr *.o

