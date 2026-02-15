all: install

# Pour activer le mode debugage, il faut définir __DEBUG__
debug: DEBUG=-D'__DEBUG__'
debug: install

INC=-I../include -Wall

install: libpontu.so libpontu.a
	mkdir -p ../build/lib
	cp libpontu.so libpontu.a ../build/lib

libpontu.so : libpontu.c
	gcc $(DEBUG) $(INC) -shared -fPIC libpontu.c -o libpontu.so

libpontu.a : libpontu.c
	gcc $(DEBUG) $(INC) -c  libpontu.c -o libpontu.o
	ar qvs libpontu.a  libpontu.o

clean: 
	rm -rf  libpontu.so libpontu.a libpontu.o
	rm -rf  ../build/lib/libpontu.so ../build/lib/libpontu.a

