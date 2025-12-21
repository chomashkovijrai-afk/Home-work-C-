CXX      ?= g++
CXXFLAGS ?= -Wall -Wextra -std=c++17 -O2

APP      := heap_app
TEST_APP := heap_tests

all: $(APP)

$(APP): main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

$(TEST_APP): test.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< -lgtest -lgtest_main -pthread

test: $(TEST_APP)
	./$(TEST_APP)

clean:
	rm -f $(APP) $(TEST_APP) *.o

.PHONY: all test clean

