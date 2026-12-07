# UrbanFix - compilação do produto e dos testes (núcleo de console)
#   Linux/macOS: make            Windows (MinGW): mingw32-make
# Os executáveis são gerados em bin/:
#   bin/urbanfix          produto            (src/main.cpp)
#   bin/funcional_tests   testes funcionais  (test/funcional/main.cpp)
#   bin/unit_tests        testes unitários   (test/unit/main.cpp)
#
# A arquitetura Qt/DLL (core, gui, tests) é compilada pelo qmake com OUTRO nome de
# Makefile, para não sobrescrever este:  qmake -o Makefile.qt Urbanfix.pro

CXX      ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic -O2

ifeq ($(OS),Windows_NT)
  EXE := .exe
  RUN_UNIT := bin\unit_tests.exe
  RUN_FUNC := bin\funcional_tests.exe
  RMF := del /Q
  BINFILES := bin\urbanfix.exe bin\funcional_tests.exe bin\unit_tests.exe
else
  EXE :=
  RUN_UNIT := ./bin/unit_tests
  RUN_FUNC := ./bin/funcional_tests
  RMF := rm -f
  BINFILES := bin/urbanfix bin/funcional_tests bin/unit_tests
endifFILES := bin/urbanfix bin/funcional_tests bin/unit_tests
endif

SRC_LIB   := $(filter-out src/main.cpp,$(wildcard src/*.cpp))
HEADERS   := $(wildcard src/*.h)
FUNC_SRC  := $(wildcard test/funcional/*.cpp)
FUNC_H    := $(wildcard test/funcional/*.h)
UNIT_SRC  := $(wildcard test/unit/*.cpp)
UNIT_H    := $(wildcard test/unit/*.h)

all: bin/urbanfix$(EXE) bin/funcional_tests$(EXE) bin/unit_tests$(EXE)

bin/urbanfix$(EXE): src/main.cpp $(SRC_LIB) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/main.cpp $(SRC_LIB) -o $@

bin/funcional_tests$(EXE): $(FUNC_SRC) $(FUNC_H) $(SRC_LIB) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(FUNC_SRC) $(SRC_LIB) -o $@

bin/unit_tests$(EXE): $(UNIT_SRC) $(UNIT_H) $(SRC_LIB) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(UNIT_SRC) $(SRC_LIB) -o $@

unit: bin/unit_tests$(EXE)
	$(RUN_UNIT)

funcional: bin/funcional_tests$(EXE)
	$(RUN_FUNC)

test: unit funcional

clean:
	-$(RMF) $(BINFILES)

.PHONY: all unit funcional test clean
