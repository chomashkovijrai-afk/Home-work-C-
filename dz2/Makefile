CXX      ?= g++
CXXFLAGS ?= -Wall -Wextra -std=c++17 -O2

APP      := dz2_app
TEST_APP := dz2_tests

SRCS     := main.cpp SparseVector.cpp
TEST_SRCS:= test.cpp SparseVector.cpp

all: $(APP)

$(APP): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_APP): $(TEST_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $^ -lgtest -lgtest_main -pthread

test: $(TEST_APP)
	./$(TEST_APP)

clean:
	rm -f $(APP) $(TEST_APP)

.PHONY: all test clean

