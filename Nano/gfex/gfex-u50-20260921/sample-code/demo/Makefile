CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++0x -O2 -g
LIB := -L../lib -lgfex_nano_u50 -lenyx-hw-c
INCLUDE := -I../interface

api: GfexNanoApiDemo.cpp
	$(CC) GfexNanoApiDemo.cpp $(LIB) $(CFLAGS) $(INCLUDE) -o api

clean:
	rm -rf *.o api
