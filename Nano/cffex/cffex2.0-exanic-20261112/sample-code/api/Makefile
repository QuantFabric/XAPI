CC=g++
LIB=-L. -L../lib -lcffexfunc -lpthread -lexanic -lcrypt
all: cffex_recv
cffex_recv: main.cpp 
	$(CC) -std=c++11 $^ $(LIB) -o $@
clean:
	rm -rf cffex_recv
