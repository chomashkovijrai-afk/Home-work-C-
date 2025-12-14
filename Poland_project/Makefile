CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11
TARGET = rpn_calculator
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean
