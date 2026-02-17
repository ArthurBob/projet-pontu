all: dep install 

# Pour activer le mode debugage, il faut définir __DEBUG__
debug: DEBUG=-D'__DEBUG__'
debug: dep install

dep: 
	cd ../libpontu; make

install: diag.static diag.exe
	cp diag.exe ../build/
	cp diag.static ../build/

LIB=-L../build/lib
INC=-I../include -Wall


diag.exe: diag.c diag_utils.c diag_utils.h ../standalone/utils.c ../standalone/utils.h
	gcc $(DEBUG) $(LIB) $(INC) diag.c diag_utils.c ../standalone/utils.c -o diag.exe -lpontu

diag.static: diag.c diag_utils.c diag_utils.h ../standalone/utils.c ../standalone/utils.h
	gcc -static $(DEBUG) $(INC) $(LIB) diag.c diag_utils.c ../standalone/utils.c -o diag.static -lpontu

clean: 
	rm -rf diag.exe diag.static
	rm -rf ../build/diag.*

cleanall: clean
	cd ../libpontu; make clean