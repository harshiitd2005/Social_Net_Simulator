# Simple Makefile for TTFS project

CXX      := g++
CXXFLAGS := -std=c++17 -Wall
TARGET   := socialnetsim
SRC      := main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o
