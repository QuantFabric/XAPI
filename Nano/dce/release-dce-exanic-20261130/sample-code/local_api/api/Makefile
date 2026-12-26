CC=g++
CXXFLAGS=-std=c++11  -O2 -g -I../interface
LDFLAGS=-L../lib -ldcefunc -lpthread -lexanic -Wl,--as-needed

all: dce_decoder

dce_decoder: dcedecoder.cpp
	$(CC) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

clean:
	rm -rf dce_decoder

.PHONY: all clean
