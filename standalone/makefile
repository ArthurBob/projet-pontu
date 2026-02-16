all: dep install 

# Pour activer le mode debugage, il faut définir __DEBUG__
debug: DEBUG=-D'__DEBUG__'
debug: dep install

dep: 
	cd ../libpontu; make

install: standalone.static standalone.exe
	cp standalone.exe ../build/
	cp standalone.static ../build/

LIB=-L../build/lib
INC=-I../include -Wall

standalone.exe: standalone.c utils.c utils.h
	gcc $(DEBUG) $(LIB) $(INC) standalone.c utils.c -o standalone.exe -lpontu

standalone.static: standalone.c utils.c utils.h
	gcc -static $(DEBUG) $(INC) $(LIB) standalone.c utils.c -o standalone.static -lpontu

clean: 
	rm -rf standalone.exe standalone.static
	rm -rf ../build/standalone.*

cleanall: clean
	cd ../libpontu; make clean
