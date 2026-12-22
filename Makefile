CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic
TARGET := LOLBinRunner
SOURCE := src/main.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
