CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++0x -O2 -g
LIB := -L. -L../lib -lnano_dce_udp
INCLUDE := -I../interface

api: NanoNetDceApiDemo.cpp
	$(CC) NanoNetDceApiDemo.cpp $(LIB) $(CFLAGS) $(INCLUDE) -o api

clean:
	rm -rf *.o api