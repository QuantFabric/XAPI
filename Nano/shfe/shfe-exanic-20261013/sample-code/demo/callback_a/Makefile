TOP_DIR = ../..
CC=g++
CFLAGS := -fvisibility=hidden -pthread -std=c++11 -g
LIB := -L. -lrt -lpthread -lexanic -lshfe_recv 
INCLUDE := -I$(TOP_DIR)/interface

all: ApiDemoCallback.c
	$(CC) $< $(LIB) $(CFLAGS) $(INCLUDE) -o api_callback libexanic.a

clean:
	rm -rf *.o api*
