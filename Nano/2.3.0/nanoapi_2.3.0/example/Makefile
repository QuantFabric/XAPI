# NanoAPI 2.0 新手入门示例 Makefile（发布包版）

CXX := g++ -ggdb -O0
CXXFLAGS := -pthread -std=c++11 -Wall -I../include
BIN_DIR := ./bin
LDFLAGS := -L../linux.x64 -pthread -Wl,-rpath,'$$ORIGIN/../../linux.x64' \
	-Wl,--allow-shlib-undefined -l:hsnanoapi.so

TARGETS := \
	$(BIN_DIR)/01_connect_and_query \
	$(BIN_DIR)/02_order_and_cancel \
	$(BIN_DIR)/03_recovery \
	$(BIN_DIR)/04_strategy

all: $(TARGETS)

$(BIN_DIR)/%: %.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(BIN_DIR)

.PHONY: all clean
