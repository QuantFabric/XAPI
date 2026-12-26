CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++0x -O2 -g
LIB := -L../lib -lzce_nano_u50 -lenyx-cores-c -lenyx-hw-c
INCLUDE := -I../interface

api: CzceNanoApiDemo.cpp
	$(CC) CzceNanoApiDemo.cpp $(LIB) $(CFLAGS) $(INCLUDE) -o api

clean:
	rm -rf *.o api