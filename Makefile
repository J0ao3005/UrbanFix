# UrbanFix - arquitetura em camadas e componente (Sprints 7 a 10)
#   Linux/macOS: make            Windows (MinGW): mingw32-make
#
# COMPONENTE: as camadas de domínio, persistência e serviços são compiladas UMA vez
# na biblioteca bin/libUrbanFix.a. O produto e os testes não recompilam o núcleo:
# só fazem a ligação (link) com o componente.
#
# CAMADAS (cada uma só enxerga os cabeçalhos permitidos; violar dá erro de compilação):
#   apresentação  src/main.cpp      -> api + domínio
#   api           src/api           -> domínio            (interfaces e fábrica abstrata)
#   serviços      src/servicos      -> api + domínio + persistência
#   persistência  src/persistencia  -> domínio
#   domínio       src/dominio       -> domínio
#
# Executáveis gerados em bin/:
#   bin/urbanfix          produto            (src/main.cpp)
#   bin/funcional_tests   testes funcionais  (test/funcional/main.cpp)
#   bin/unit_tests        testes unitários   (test/unit/main.cpp)
#   bin/bdd_tests         cenários BDD funcionais (test/bdd, cenários em test/bdd/features/*.feature)
#
# A arquitetura Qt (exe + 3 DLLs: dados, core, gui; e os QTest) é compilada pelo qmake com OUTRO nome de
# Makefile, para não sobrescrever este:  qmake -o Makefile.qt Urbanfix.pro

CXX      ?= g++
AR       ?= ar
CXXFLAGS ?= -std=c++11 -Wall -Wextra -pedantic -O2

ifeq ($(OS),Windows_NT)
  EXE := .exe
  RUN_UNIT := bin\unit_tests.exe
  RUN_FUNC := bin\funcional_tests.exe
  RUN_BDD := bin\bdd_tests.exe
  RMF := del /Q
  LIMPAR := bin\*.o bin\*.d bin\*.a bin\*.exe
else
  EXE :=
  RUN_UNIT := ./bin/unit_tests
  RUN_FUNC := ./bin/funcional_tests
  RUN_BDD := ./bin/bdd_tests
  RMF := rm -f
  LIMPAR := bin/*.o bin/*.d bin/*.a bin/urbanfix bin/funcional_tests bin/unit_tests bin/bdd_tests
endif

# ---------------------------------------------------------------- caminhos por camada
INC_DOMINIO      := -Isrc/dominio
INC_PERSISTENCIA := $(INC_DOMINIO) -Isrc/persistencia
INC_API          := -Isrc/api $(INC_DOMINIO)
INC_SERVICOS     := $(INC_API) -Isrc/persistencia -Isrc/servicos
INC_APRESENTACAO := $(INC_API)
# testes funcionais: só a API (+ persistência como oráculo de verificação, nunca os serviços concretos)
INC_FUNCIONAL    := $(INC_API) -Isrc/persistencia
# testes unitários: testam cada classe concreta, então enxergam todas as camadas
INC_UNIT         := $(INC_SERVICOS) -Itest/apoio
# cenários BDD: nível funcional, só a API (+ o dublê de banco em memória)
INC_BDD          := $(INC_FUNCIONAL) -Itest/apoio -Itest/bdd

# ---------------------------------------------------------------- componente
DOMINIO_SRC      := $(wildcard src/dominio/*.cpp)
PERSISTENCIA_SRC := $(wildcard src/persistencia/*.cpp)
SERVICOS_SRC     := $(wildcard src/servicos/*.cpp)
LIB_OBJ := $(patsubst src/dominio/%.cpp,bin/%.o,$(DOMINIO_SRC)) \
           $(patsubst src/persistencia/%.cpp,bin/%.o,$(PERSISTENCIA_SRC)) \
           $(patsubst src/servicos/%.cpp,bin/%.o,$(SERVICOS_SRC))
LIB := bin/libUrbanFix.a

FUNC_SRC := $(wildcard test/funcional/*.cpp)
UNIT_SRC := $(wildcard test/unit/*.cpp)
BDD_SRC  := $(wildcard test/bdd/*.cpp)

all: $(LIB) bin/urbanfix$(EXE) bin/funcional_tests$(EXE) bin/unit_tests$(EXE) bin/bdd_tests$(EXE)

lib: $(LIB)

$(LIB): $(LIB_OBJ)
	$(AR) rcs $@ $^

bin/%.o: src/dominio/%.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP $(INC_DOMINIO) -c $< -o $@

bin/%.o: src/persistencia/%.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP $(INC_PERSISTENCIA) -c $< -o $@

bin/%.o: src/servicos/%.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP $(INC_SERVICOS) -c $< -o $@

# ---------------------------------------------------------------- clientes do componente
bin/urbanfix$(EXE): src/main.cpp $(LIB) $(wildcard src/api/*.h src/dominio/*.h)
	$(CXX) $(CXXFLAGS) $(INC_APRESENTACAO) src/main.cpp -Lbin -lUrbanFix -o $@

bin/funcional_tests$(EXE): $(FUNC_SRC) $(wildcard test/funcional/*.h) $(LIB)
	$(CXX) $(CXXFLAGS) $(INC_FUNCIONAL) $(FUNC_SRC) -Lbin -lUrbanFix -o $@

bin/unit_tests$(EXE): $(UNIT_SRC) $(wildcard test/unit/*.h) $(LIB)
	$(CXX) $(CXXFLAGS) $(INC_UNIT) $(UNIT_SRC) -Lbin -lUrbanFix -o $@

bin/bdd_tests$(EXE): $(BDD_SRC) $(wildcard test/bdd/*.h test/apoio/*.h) $(LIB)
	$(CXX) $(CXXFLAGS) $(INC_BDD) $(BDD_SRC) -Lbin -lUrbanFix -o $@

unit: bin/unit_tests$(EXE)
	$(RUN_UNIT)

funcional: bin/funcional_tests$(EXE)
	$(RUN_FUNC)

bdd: bin/bdd_tests$(EXE)
	$(RUN_BDD)

test: unit funcional bdd

clean:
	-$(RMF) $(LIMPAR)

.PHONY: all lib unit funcional bdd test clean

-include $(LIB_OBJ:.o=.d)
