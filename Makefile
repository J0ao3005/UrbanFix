# UrbanFix - compilação do produto e dos testes
# Linux/macOS: make        Windows (MinGW): mingw32-make
# Os executáveis são gerados em bin/

CXX      ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic -O2

SRC_LIB  := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
HEADERS  := $(wildcard src/*.h)

all: bin/urbanfix bin/funcional_tests bin/unit_tests

bin/urbanfix: src/main.cpp $(SRC_LIB) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/main.cpp $(SRC_LIB) -o $@

bin/funcional_tests: test/funcional/main.cpp test/funcional/funcional_tests.cpp test/funcional/funcional_tests.h $(SRC_LIB) $(HEADERS)
	$(CXX) $(CXXFLAGS) test/funcional/main.cpp test/funcional/funcional_tests.cpp $(SRC_LIB) -o $@

bin/unit_tests: test/unit/main.cpp test/unit/unit_tests.cpp test/unit/unit_tests.h $(SRC_LIB) $(HEADERS)
	$(CXX) $(CXXFLAGS) test/unit/main.cpp test/unit/unit_tests.cpp $(SRC_LIB) -o $@

test: bin/funcional_tests bin/unit_tests
	./bin/funcional_tests
	./bin/unit_tests

clean:
	rm -f bin/urbanfix bin/funcional_tests bin/unit_tests bin/*.exe

.PHONY: all test clean
