CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++0x -O2 -g
LIB := -L../lib -lshfe_u50_threads -lenyx-cores-c -lenyx-hw-c
INCLUDE := -I../interface

api: ShfeNanoApiDemo.cpp
	$(CC) ShfeNanoApiDemo.cpp $(LIB) $(CFLAGS) $(INCLUDE) -o api

clean:
	rm -rf *.o api