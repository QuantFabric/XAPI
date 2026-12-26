CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++0x -O2 -g
LIB := -L../lib -lcffex_nano_u50 
INCLUDE := -I../interface

api: CffexNanoApiDemo.cpp
	$(CC) CffexNanoApiDemo.cpp $(LIB) $(CFLAGS) $(INCLUDE) -o api

clean:
	rm -rf *.o api