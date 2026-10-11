# ==========================
# CONFIGURAÇÕES
# ==========================
all : main
CC = g++
CFLAGS = -std=c++11 -Wall
DFLAGS = -MMD -MP

# ==========================
# DIRETÓRIOS
# ==========================

BUILD_DIR = ./build
INCLUDE_DIR = ./include
SRC_DIR = ./src
SRC = $(wildcard $(SRC_DIR)/*.cpp) #Comando do Makefile que pega todos os cpps dentro de src já informando a pasta
TEST_DIR = ./tests

# ==========================
# OBJETOS
# ==========================

OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRC)) #Comando que pega todos os cpps de src e transforma eles em .o para dentro da pasta build. (Você coloca no primeiro argumento o padrão que ela quer buscar, no segundo o que ela vai transformar e terceiro onde ela vai analisar para fazer essa alteração)

-include $(OBJ:.o=.d) #Pegue tudo da variavel OBJ com final .o e transforme em .d, ja conclui que ficará dentro de build por causa de OBJ

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CC) $(CFLAGS) $(DFLAGS) -I$(INCLUDE_DIR) -c $< -o $@ 

# O makefile possui esse comando genérico utilizando o % que eu compreendi como se fosse um iterador da pasta. Ele vai ler o nome do primeiro arquivo da pasta, exemplo : Funcionario, e vai colocar onde tá o %. Como -MMD e -MP ja faz a linkagem das dependencias basta só o cpp deles. Esse $< significa: utilize a primeira dependecia, isto é o que vem depois dos :, nessa parte do código, e $@ significa: utilize o target, isto é os nossos objetos .o, nessa parte do código. 

# ==========================
# PROGRAMA
# ==========================

main : $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o main

#=========================================================######================================================================#


# ==========================
# TESTES
# ==========================

## ==========================
## CONFIG TESTES
## ==========================
.PHONY: relatorio 
TEST_CPP = $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(TEST_CPP))
TEST_EXE = $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%,$(TEST_CPP))
COVERAGE_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/cov_%.o,$(filter-out $(SRC_DIR)/main.cpp,$(SRC)))
## ==========================
## OBJETO TESTES
## ==========================
-include $(TEST_OBJ:.o=.d)
-include $(COVERAGE_OBJ:.o=.d)


$(BUILD_DIR)/Test_%.o: $(TEST_DIR)/Test_%.cpp
	$(CC) $(CFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $< -o $@
# Para evitar confusão da regra

## ==========================
## ARQUIVOS PARA O COVERAGE 
## ==========================

$(BUILD_DIR)/cov_%.o: $(SRC_DIR)/%.cpp
	$(CC) $(CFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $< -o $@

## ==========================
## EXECUTÁVEIS DE CADA TESTE
## ==========================

$(BUILD_DIR)/Test_%: $(BUILD_DIR)/Test_%.o $(COVERAGE_OBJ)
	$(CC) --coverage $^ -o $@

## ==========================
## COMANDOS TESTES
## ==========================

.PHONY: testes
testes: $(TEST_EXE)
relatorio: 
	gcovr -r . --html --html-details -o relatorio.html

# ==========================
# LIMPEZA
# ==========================
clean :
	rm -f main relatorio.html
	rm -f $(BUILD_DIR)/*.o $(BUILD_DIR)/*.d
	rm -f $(BUILD_DIR)/*.gcno $(BUILD_DIR)/*.gcda
	rm -f $(BUILD_DIR)/Test_*