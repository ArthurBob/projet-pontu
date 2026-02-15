all: 
	cd ./libpontu; make
	cd ./exemple; make
	cd ./standalone; make
	cd ./diag; make

debug: 
	cd ./libpontu; make debug
	cd ./exemple; make debug
	cd ./standalone; make debug
	cd ./diag; make debug

clean: 
	cd ./libpontu; make clean
	cd ./exemple; make clean
	cd ./standalone; make clean
	cd ./diag; make clean


