CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC = src/main.cpp
BIN = bin/floyd_warshall

all: $(BIN)

$(BIN): $(SRC)
	mkdir -p $(dir $(BIN))
	$(CXX) $(CXXFLAGS) -o $(BIN) $(SRC)

clean:
	rm -rf bin
