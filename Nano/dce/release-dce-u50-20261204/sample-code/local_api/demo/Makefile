CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++0x -O2 -g
LIB := -L../lib -ldce_nano_u50 -lenyx-cores-c -lenyx-hw-c
INCLUDE := -I../interface

api: DceNanoApiDemo.cpp
	$(CC) DceNanoApiDemo.cpp $(LIB) $(CFLAGS) $(INCLUDE) -o api

clean:
	rm -rf *.o api
