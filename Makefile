# # ==========================
# # CONFIGURACOES C++
# # ==========================
# RAYLIB_DIR = lib/raylib
# RAYGUI_DIR = lib
# RAYLIB_LIB = $(RAYLIB_DIR)/lib/libraylib.a

# CXX = g++
# CXXFLAGS = -std=c++11 -Wall -fPIC -g -O0\
#            -I$(INCLUDE_DIR) \
#            -I$(BUILD_DIR) \
#            -I$(RAYLIB_DIR)/include \
#            -I$(RAYGUI_DIR) \
# 		    -I$(INCLUDE_DIR)/Telas\
# 			-I$(INCLUDE_DIR)/BD

# DFLAGS = -MMD -MP
# LDLIBS += -lsqlite3
# # -fPIC flag para que ele possa carregas as bibliotecas do qt em diferentes regiões da memória.

# EXECUTAVEL = $(BUILD_DIR)/NAHLA

# # ==========================
# # DEPENDENCIAS MAKEFILE
# # ==========================
# .PHONY: dependencias

# dependencias:
# 	sudo apt update
# 	sudo apt install -y build-essential git cmake \
# 	    libasound2-dev libx11-dev libxrandr-dev \
# 	    libxi-dev libgl1-mesa-dev libglu1-mesa-dev \
# 	    libxcursor-dev libxinerama-dev\
# 		sqlite3 libsqlite3-dev
# # ==========================
# # DIRETÓRIOS
# # ==========================

# INCLUDE_DIR = include
# SRC_DIR = src
# BUILD_DIR = build
# SCREEN_DIR = $(SRC_DIR)/Telas
# BD_DIR = $(SRC_DIR)/BD
# # =========================
# # ALVOS
# # =========================
# .DEFAULT_GOAL := all
# all: dependencias
# 	$(MAKE) $(EXECUTAVEL)
# #garante q vai chamar o executavel somente dps de baixar as dependencias

# build:
# 	mkdir -p $(BUILD_DIR)
# #Cria a pasta build e caso ela ja tenha sido criada não tem problema


# # ===========================
# # OBJETOS TELAS 
# # =========================== 
# OBJETOS_SCREEN = $(BUILD_DIR)/FuncoesUteis.o $(BUILD_DIR)/TelaBibliotecario.o  $(BUILD_DIR)/TelaGerenciarEmprestimos.o $(BUILD_DIR)/TelaLivroEspecifico.o $(BUILD_DIR)/TelaLogin.o $(BUILD_DIR)/TelaMeuPerfil.o $(BUILD_DIR)/TelaMeusEmprestimos.o $(BUILD_DIR)/TelaMeusPedidos.o $(BUILD_DIR)/TelaProfessor.o $(BUILD_DIR)/TelaUsuario.o $(BUILD_DIR)/TelaPedirLivro.o


# $(BUILD_DIR)/FuncoesUteis.o: $(SCREEN_DIR)/FuncoesUteis.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/FuncoesUteis.cpp -o $(BUILD_DIR)/FuncoesUteis.o

# $(BUILD_DIR)/TelaBibliotecario.o: $(SCREEN_DIR)/TelaBibliotecario.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaBibliotecario.cpp -o $(BUILD_DIR)/TelaBibliotecario.o

# $(BUILD_DIR)/TelaGerenciarEmprestimos.o: $(SCREEN_DIR)/TelaGerenciarEmprestimos.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaGerenciarEmprestimos.cpp -o $(BUILD_DIR)/TelaGerenciarEmprestimos.o

# $(BUILD_DIR)/TelaLivroEspecifico.o: $(SCREEN_DIR)/TelaLivroEspecifico.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaLivroEspecifico.cpp -o $(BUILD_DIR)/TelaLivroEspecifico.o

# $(BUILD_DIR)/TelaLogin.o: $(SCREEN_DIR)/TelaLogin.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaLogin.cpp -o $(BUILD_DIR)/TelaLogin.o

# $(BUILD_DIR)/TelaMeuPerfil.o: $(SCREEN_DIR)/TelaMeuPerfil.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaMeuPerfil.cpp -o $(BUILD_DIR)/TelaMeuPerfil.o

# $(BUILD_DIR)/TelaMeusEmprestimos.o: $(SCREEN_DIR)/TelaMeusEmprestimos.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaMeusEmprestimos.cpp -o $(BUILD_DIR)/TelaMeusEmprestimos.o

# $(BUILD_DIR)/TelaMeusPedidos.o: $(SCREEN_DIR)/TelaMeusPedidos.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaMeusPedidos.cpp -o $(BUILD_DIR)/TelaMeusPedidos.o

# $(BUILD_DIR)/TelaProfessor.o: $(SCREEN_DIR)/TelaProfessor.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaProfessor.cpp -o $(BUILD_DIR)/TelaProfessor.o

# $(BUILD_DIR)/TelaUsuario.o: $(SCREEN_DIR)/TelaUsuario.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaUsuario.cpp -o $(BUILD_DIR)/TelaUsuario.o

# $(BUILD_DIR)/TelaPedirLivro.o: $(SCREEN_DIR)/TelaPedirLivro.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaPedirLivro.cpp -o $(BUILD_DIR)/TelaPedirLivro.o


# # ===========================
# # OBJETOS C++
# # ===========================
# OBJETOS_NORMAIS = $(BUILD_DIR)/main.o $(BUILD_DIR)/Acervo_Livro.o $(BUILD_DIR)/Acervo_Pessoas.o $(BUILD_DIR)/Bibliotecario.o $(BUILD_DIR)/Funcionario_Premium.o $(BUILD_DIR)/Gerenciador_Emprestimo.o $(BUILD_DIR)/Gerenciador_Pedidos.o $(BUILD_DIR)/Livro.o $(BUILD_DIR)/Professor.o $(BUILD_DIR)/Usuario.o $(BUILD_DIR)/Validador.o


# $(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/main.cpp -o $(BUILD_DIR)/main.o

# $(BUILD_DIR)/Acervo_Livro.o: $(SRC_DIR)/Acervo_Livro.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Acervo_Livro.cpp -o $(BUILD_DIR)/Acervo_Livro.o

# $(BUILD_DIR)/Acervo_Pessoas.o: $(SRC_DIR)/Acervo_Pessoas.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Acervo_Pessoas.cpp -o $(BUILD_DIR)/Acervo_Pessoas.o

# $(BUILD_DIR)/Bibliotecario.o: $(SRC_DIR)/Bibliotecario.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Bibliotecario.cpp -o $(BUILD_DIR)/Bibliotecario.o

# $(BUILD_DIR)/Funcionario_Premium.o: $(SRC_DIR)/Funcionario_Premium.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Funcionario_Premium.cpp -o $(BUILD_DIR)/Funcionario_Premium.o

# $(BUILD_DIR)/Gerenciador_Emprestimo.o: $(SRC_DIR)/Gerenciador_Emprestimo.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Gerenciador_Emprestimo.cpp -o $(BUILD_DIR)/Gerenciador_Emprestimo.o

# $(BUILD_DIR)/Gerenciador_Pedidos.o: $(SRC_DIR)/Gerenciador_Pedidos.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Gerenciador_Pedidos.cpp -o $(BUILD_DIR)/Gerenciador_Pedidos.o

# $(BUILD_DIR)/Livro.o: $(SRC_DIR)/Livro.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Livro.cpp -o $(BUILD_DIR)/Livro.o

# $(BUILD_DIR)/Professor.o: $(SRC_DIR)/Professor.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Professor.cpp -o $(BUILD_DIR)/Professor.o

# $(BUILD_DIR)/Usuario.o: $(SRC_DIR)/Usuario.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Usuario.cpp -o $(BUILD_DIR)/Usuario.o

# $(BUILD_DIR)/Validador.o: $(SRC_DIR)/Validador.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Validador.cpp -o $(BUILD_DIR)/Validador.o


# # ===========================
# # OBJETOS BD 
# # =========================== 
# OBJETOS_BD = $(BUILD_DIR)/Banco_de_dados.o $(BUILD_DIR)/Conexao_bd.o $(BUILD_DIR)/Conversor_Data.o

# $(BUILD_DIR)/Banco_de_dados.o: $(BD_DIR)/Banco_de_dados.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(BD_DIR)/Banco_de_dados.cpp -o $(BUILD_DIR)/Banco_de_dados.o

# $(BUILD_DIR)/Conexao_bd.o: $(BD_DIR)/Conexao_bd.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(BD_DIR)/Conexao_bd.cpp -o $(BUILD_DIR)/Conexao_bd.o

# $(BUILD_DIR)/Conversor_Data.o: $(BD_DIR)/Conversor_Data.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(BD_DIR)/Conversor_Data.cpp -o $(BUILD_DIR)/Conversor_Data.o


# # ============================
# # DECLARAÇÃO PARA LER OS .D
# # ============================
# -include $(BUILD_DIR)/*.d

# # ============================
# # EXECUTÁVEL 
# # ============================



# $(EXECUTAVEL): $(OBJETOS_NORMAIS) $(OBJETOS_SCREEN) $(OBJETOS_BD) 
# 	$(CXX) $(OBJETOS_NORMAIS) $(OBJETOS_SCREEN) $(OBJETOS_BD) $(LDLIBS) $(RAYLIB_LIB) -o $(EXECUTAVEL) \
# 	    -lGL -lm -lpthread -ldl -lrt -lX11
# # ==========================
# # TESTES
# # ==========================

# ## ==========================
# ## RELATORIO TESTES
# ## ==========================
# .PHONY: relatorio
# relatorio: 
# 	gcovr -r . --html --html-details -o relatorio.html --exclude '.*doctest\.h'
# ## ==========================
# ## DIRETORIO TESTES
# ## ==========================

# TEST_DIR = tests

# ## ==========================
# ## OBJETOS TESTES
# ## ==========================
# OBJETO_TEST_MAIN = $(BUILD_DIR)/Test_Main.o

# $(OBJETO_TEST_MAIN): $(TEST_DIR)/Test_Main.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(TEST_DIR) -c $(TEST_DIR)/Test_Main.cpp -o $(OBJETO_TEST_MAIN)

# $(BUILD_DIR)/Test_Livro.o: $(TEST_DIR)/Test_Livro.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Livro.cpp -o $(BUILD_DIR)/Test_Livro.o 

# $(BUILD_DIR)/Test_AcervoLivro.o: $(TEST_DIR)/Test_AcervoLivro.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_AcervoLivro.cpp -o $(BUILD_DIR)/Test_AcervoLivro.o 

# $(BUILD_DIR)/Test_AcervoPessoas.o: $(TEST_DIR)/Test_AcervoPessoas.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_AcervoPessoas.cpp -o $(BUILD_DIR)/Test_AcervoPessoas.o 

# $(BUILD_DIR)/Test_Bibliotecario.o: $(TEST_DIR)/Test_Bibliotecario.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Bibliotecario.cpp -o $(BUILD_DIR)/Test_Bibliotecario.o 

# $(BUILD_DIR)/Test_Funcionario_Premium.o: $(TEST_DIR)/Test_Funcionario_Premium.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Funcionario_Premium.cpp -o $(BUILD_DIR)/Test_Funcionario_Premium.o 

# $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o: $(TEST_DIR)/Test_Gerenciador_Emprestimo.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Gerenciador_Emprestimo.cpp -o $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o 

# $(BUILD_DIR)/Test_Gerenciador_Pedidos.o: $(TEST_DIR)/Test_Gerenciador_Pedidos.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Gerenciador_Pedidos.cpp -o $(BUILD_DIR)/Test_Gerenciador_Pedidos.o 

# $(BUILD_DIR)/Test_Usuario.o: $(TEST_DIR)/Test_Usuario.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Usuario.cpp -o $(BUILD_DIR)/Test_Usuario.o 

# $(BUILD_DIR)/Test_Validador.o: $(TEST_DIR)/Test_Validador.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Validador.cpp -o $(BUILD_DIR)/Test_Validador.o 

# ## ==========================
# ## OBJETOS COVERAGE
# ## ==========================
# $(BUILD_DIR)/cov_Livro.o: $(SRC_DIR)/Livro.cpp 
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Livro.cpp -o $(BUILD_DIR)/cov_Livro.o

# $(BUILD_DIR)/cov_Usuario.o: $(SRC_DIR)/Usuario.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Usuario.cpp -o $(BUILD_DIR)/cov_Usuario.o

# $(BUILD_DIR)/cov_Validador.o: $(SRC_DIR)/Validador.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Validador.cpp -o $(BUILD_DIR)/cov_Validador.o

# $(BUILD_DIR)/cov_Gerenciador_Pedidos.o: $(SRC_DIR)/Gerenciador_Pedidos.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Gerenciador_Pedidos.cpp -o $(BUILD_DIR)/cov_Gerenciador_Pedidos.o

# $(BUILD_DIR)/cov_Gerenciador_Emprestimo.o: $(SRC_DIR)/Gerenciador_Emprestimo.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Gerenciador_Emprestimo.cpp -o $(BUILD_DIR)/cov_Gerenciador_Emprestimo.o

# $(BUILD_DIR)/cov_Funcionario_Premium.o: $(SRC_DIR)/Funcionario_Premium.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Funcionario_Premium.cpp -o $(BUILD_DIR)/cov_Funcionario_Premium.o

# $(BUILD_DIR)/cov_Bibliotecario.o: $(SRC_DIR)/Bibliotecario.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Bibliotecario.cpp -o $(BUILD_DIR)/cov_Bibliotecario.o

# $(BUILD_DIR)/cov_Professor.o: $(SRC_DIR)/Professor.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Professor.cpp -o $(BUILD_DIR)/cov_Professor.o

# $(BUILD_DIR)/cov_Acervo_Livro.o: $(SRC_DIR)/Acervo_Livro.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Acervo_Livro.cpp -o $(BUILD_DIR)/cov_Acervo_Livro.o

# $(BUILD_DIR)/cov_Acervo_Pessoas.o: $(SRC_DIR)/Acervo_Pessoas.cpp
# 	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Acervo_Pessoas.cpp -o $(BUILD_DIR)/cov_Acervo_Pessoas.o


# ## ==========================
# ## LISTA DE OBJETOS COVERAGE
# ## ==========================

# OBJETOS_COBERTURA = $(BUILD_DIR)/cov_Livro.o $(BUILD_DIR)/cov_Usuario.o $(BUILD_DIR)/cov_Validador.o $(BUILD_DIR)/cov_Gerenciador_Pedidos.o $(BUILD_DIR)/cov_Gerenciador_Emprestimo.o $(BUILD_DIR)/cov_Funcionario_Premium.o $(BUILD_DIR)/cov_Professor.o $(BUILD_DIR)/cov_Acervo_Livro.o $(BUILD_DIR)/cov_Acervo_Pessoas.o $(BUILD_DIR)/cov_Bibliotecario.o

# ## ==========================
# ## EXECUTÁVEIS TESTES
# ## ==========================


# $(BUILD_DIR)/Test_Livro: $(BUILD_DIR)/Test_Livro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Livro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Livro

# $(BUILD_DIR)/Test_Validador: $(BUILD_DIR)/Test_Validador.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Validador.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Validador

# $(BUILD_DIR)/Test_Usuario: $(BUILD_DIR)/Test_Usuario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Usuario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Usuario

# $(BUILD_DIR)/Test_Gerenciador_Pedidos: $(BUILD_DIR)/Test_Gerenciador_Pedidos.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Gerenciador_Pedidos.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Gerenciador_Pedidos

# $(BUILD_DIR)/Test_Gerenciador_Emprestimo: $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Gerenciador_Emprestimo

# $(BUILD_DIR)/Test_Funcionario_Premium: $(BUILD_DIR)/Test_Funcionario_Premium.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Funcionario_Premium.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Funcionario_Premium

# $(BUILD_DIR)/Test_Bibliotecario: $(BUILD_DIR)/Test_Bibliotecario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_Bibliotecario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Bibliotecario

# $(BUILD_DIR)/Test_AcervoPessoas: $(BUILD_DIR)/Test_AcervoPessoas.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_AcervoPessoas.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_AcervoPessoas

# $(BUILD_DIR)/Test_AcervoLivro: $(BUILD_DIR)/Test_AcervoLivro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
# 	$(CXX) --coverage $(BUILD_DIR)/Test_AcervoLivro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_AcervoLivro

# ## ==========================
# ##	ALL TESTES 
# ## ==========================
# .PHONY: testes run-testes

# testes:  $(BUILD_DIR)/Test_Livro $(BUILD_DIR)/Test_AcervoLivro $(BUILD_DIR)/Test_AcervoPessoas $(BUILD_DIR)/Test_Bibliotecario $(BUILD_DIR)/Test_Funcionario_Premium $(BUILD_DIR)/Test_Gerenciador_Emprestimo $(BUILD_DIR)/Test_Gerenciador_Pedidos $(BUILD_DIR)/Test_Usuario $(BUILD_DIR)/Test_Validador

# run-testes: testes
# 	./$(BUILD_DIR)/Test_Livro
# 	./$(BUILD_DIR)/Test_AcervoLivro
# 	./$(BUILD_DIR)/Test_AcervoPessoas
# 	./$(BUILD_DIR)/Test_Bibliotecario
# 	./$(BUILD_DIR)/Test_Funcionario_Premium
# 	./$(BUILD_DIR)/Test_Gerenciador_Emprestimo
# 	./$(BUILD_DIR)/Test_Gerenciador_Pedidos
# 	./$(BUILD_DIR)/Test_Usuario
# 	./$(BUILD_DIR)/Test_Validador


# ## =============================
# ## ALVOS p/ EXECUTAR OS TESTES
# ## =============================	
# .PHONY: teste-Livro teste-Acervo_Livro teste-Acervo_Pessoas teste-Bibliotecario teste-Funcionario_Premium teste-Gerenciador_Emprestimo teste-Gerenciador_Pedidos teste-Usuario teste-Validador

# teste-Livro: $(BUILD_DIR)/Test_Livro 
# 	./$(BUILD_DIR)/Test_Livro

# teste-Acervo_Livro: $(BUILD_DIR)/Test_AcervoLivro
# 	./$(BUILD_DIR)/Test_AcervoLivro

# teste-Acervo_Pessoas: $(BUILD_DIR)/Test_AcervoPessoas
# 	./$(BUILD_DIR)/Test_AcervoPessoas

# teste-Bibliotecario: $(BUILD_DIR)/Test_Bibliotecario
# 	./$(BUILD_DIR)/Test_Bibliotecario

# teste-Funcionario_Premium: $(BUILD_DIR)/Test_Funcionario_Premium
# 	./$(BUILD_DIR)/Test_Funcionario_Premium

# teste-Gerenciador_Emprestimo: $(BUILD_DIR)/Test_Gerenciador_Emprestimo
# 	./$(BUILD_DIR)/Test_Gerenciador_Emprestimo

# teste-Gerenciador_Pedidos: $(BUILD_DIR)/Test_Gerenciador_Pedidos
# 	./$(BUILD_DIR)/Test_Gerenciador_Pedidos

# teste-Usuario: $(BUILD_DIR)/Test_Usuario
# 	./$(BUILD_DIR)/Test_Usuario

# teste-Validador: $(BUILD_DIR)/Test_Validador
# 	./$(BUILD_DIR)/Test_Validador

# ## =============================
# ## LIMPEZA
# ## =============================
# .PHONY: clean

# clean:
# 	rm -f $(BUILD_DIR)/*
# 	rm -f $(EXECUTAVEL)
# 	rm -f relatorio*
# 	find . -type f \( \
# 		-name "*.gcda" -o \
# 		-name "*.gcno" -o \
# 		-name "*.gcov" \
# 	\) -delete

# ==========================
# CONFIGURACOES C++
# ==========================
RAYLIB_DIR = lib/raylib
RAYGUI_DIR = lib
RAYLIB_LIB = $(RAYLIB_DIR)/lib/libraylib.a

CXX = g++
CXXFLAGS = -std=c++11 -Wall -fPIC -g -O0\
           -I$(INCLUDE_DIR) \
           -I$(BUILD_DIR) \
           -I$(RAYLIB_DIR)/include \
           -I$(RAYGUI_DIR) \
		    -I$(INCLUDE_DIR)/Telas\
			-I$(INCLUDE_DIR)/BD

DFLAGS = -MMD -MP
LDLIBS += -lsqlite3
# -fPIC flag para que ele possa carregas as bibliotecas do qt em diferentes regiões da memória.

EXECUTAVEL = $(BUILD_DIR)/NAHLA

# ==========================
# DEPENDENCIAS MAKEFILE
# ==========================
.PHONY: dependencias

dependencias:
	sudo apt update
	sudo apt install -y build-essential git cmake \
	    libasound2-dev libx11-dev libxrandr-dev \
	    libxi-dev libgl1-mesa-dev libglu1-mesa-dev \
	    libxcursor-dev libxinerama-dev\
		sqlite3 libsqlite3-dev
# ==========================
# DIRETÓRIOS
# ==========================

INCLUDE_DIR = include
SRC_DIR = src
BUILD_DIR = build
SCREEN_DIR = $(SRC_DIR)/Telas
BD_DIR = $(SRC_DIR)/BD
# =========================
# ALVOS
# =========================
.DEFAULT_GOAL := all
all: dependencias
	$(MAKE) $(EXECUTAVEL)
#garante q vai chamar o executavel somente dps de baixar as dependencias

build:
	mkdir -p $(BUILD_DIR)
#Cria a pasta build e caso ela ja tenha sido criada não tem problema


# ===========================
# OBJETOS TELAS 
# =========================== 
OBJETOS_SCREEN = $(BUILD_DIR)/TelaGerenciarBiblioteca.o $(BUILD_DIR)/FuncoesUteis.o $(BUILD_DIR)/TelaBibliotecario.o  $(BUILD_DIR)/TelaGerenciarEmprestimos.o $(BUILD_DIR)/TelaLivroEspecifico.o $(BUILD_DIR)/TelaLogin.o $(BUILD_DIR)/TelaMeuPerfil.o $(BUILD_DIR)/TelaMeusEmprestimos.o $(BUILD_DIR)/TelaMeusPedidos.o $(BUILD_DIR)/TelaProfessor.o $(BUILD_DIR)/TelaUsuario.o $(BUILD_DIR)/TelaPedirLivro.o


$(BUILD_DIR)/TelaGerenciarBiblioteca.o: $(SCREEN_DIR)/TelaGerenciarBiblioteca.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaGerenciarBiblioteca.cpp -o $(BUILD_DIR)/TelaGerenciarBiblioteca.o

$(BUILD_DIR)/FuncoesUteis.o: $(SCREEN_DIR)/FuncoesUteis.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/FuncoesUteis.cpp -o $(BUILD_DIR)/FuncoesUteis.o

$(BUILD_DIR)/TelaBibliotecario.o: $(SCREEN_DIR)/TelaBibliotecario.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaBibliotecario.cpp -o $(BUILD_DIR)/TelaBibliotecario.o

$(BUILD_DIR)/TelaGerenciarEmprestimos.o: $(SCREEN_DIR)/TelaGerenciarEmprestimos.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaGerenciarEmprestimos.cpp -o $(BUILD_DIR)/TelaGerenciarEmprestimos.o

$(BUILD_DIR)/TelaLivroEspecifico.o: $(SCREEN_DIR)/TelaLivroEspecifico.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaLivroEspecifico.cpp -o $(BUILD_DIR)/TelaLivroEspecifico.o

$(BUILD_DIR)/TelaLogin.o: $(SCREEN_DIR)/TelaLogin.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaLogin.cpp -o $(BUILD_DIR)/TelaLogin.o

$(BUILD_DIR)/TelaMeuPerfil.o: $(SCREEN_DIR)/TelaMeuPerfil.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaMeuPerfil.cpp -o $(BUILD_DIR)/TelaMeuPerfil.o

$(BUILD_DIR)/TelaMeusEmprestimos.o: $(SCREEN_DIR)/TelaMeusEmprestimos.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaMeusEmprestimos.cpp -o $(BUILD_DIR)/TelaMeusEmprestimos.o

$(BUILD_DIR)/TelaMeusPedidos.o: $(SCREEN_DIR)/TelaMeusPedidos.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaMeusPedidos.cpp -o $(BUILD_DIR)/TelaMeusPedidos.o

$(BUILD_DIR)/TelaProfessor.o: $(SCREEN_DIR)/TelaProfessor.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaProfessor.cpp -o $(BUILD_DIR)/TelaProfessor.o

$(BUILD_DIR)/TelaUsuario.o: $(SCREEN_DIR)/TelaUsuario.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaUsuario.cpp -o $(BUILD_DIR)/TelaUsuario.o

$(BUILD_DIR)/TelaPedirLivro.o: $(SCREEN_DIR)/TelaPedirLivro.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SCREEN_DIR)/TelaPedirLivro.cpp -o $(BUILD_DIR)/TelaPedirLivro.o


# ===========================
# OBJETOS C++
# ===========================
OBJETOS_NORMAIS = $(BUILD_DIR)/main.o $(BUILD_DIR)/Acervo_Livro.o $(BUILD_DIR)/Acervo_Pessoas.o $(BUILD_DIR)/Bibliotecario.o $(BUILD_DIR)/Funcionario_Premium.o $(BUILD_DIR)/Gerenciador_Emprestimo.o $(BUILD_DIR)/Gerenciador_Pedidos.o $(BUILD_DIR)/Livro.o $(BUILD_DIR)/Professor.o $(BUILD_DIR)/Usuario.o $(BUILD_DIR)/Validador.o


$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/main.cpp -o $(BUILD_DIR)/main.o

$(BUILD_DIR)/Acervo_Livro.o: $(SRC_DIR)/Acervo_Livro.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Acervo_Livro.cpp -o $(BUILD_DIR)/Acervo_Livro.o

$(BUILD_DIR)/Acervo_Pessoas.o: $(SRC_DIR)/Acervo_Pessoas.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Acervo_Pessoas.cpp -o $(BUILD_DIR)/Acervo_Pessoas.o

$(BUILD_DIR)/Bibliotecario.o: $(SRC_DIR)/Bibliotecario.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Bibliotecario.cpp -o $(BUILD_DIR)/Bibliotecario.o

$(BUILD_DIR)/Funcionario_Premium.o: $(SRC_DIR)/Funcionario_Premium.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Funcionario_Premium.cpp -o $(BUILD_DIR)/Funcionario_Premium.o

$(BUILD_DIR)/Gerenciador_Emprestimo.o: $(SRC_DIR)/Gerenciador_Emprestimo.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Gerenciador_Emprestimo.cpp -o $(BUILD_DIR)/Gerenciador_Emprestimo.o

$(BUILD_DIR)/Gerenciador_Pedidos.o: $(SRC_DIR)/Gerenciador_Pedidos.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Gerenciador_Pedidos.cpp -o $(BUILD_DIR)/Gerenciador_Pedidos.o

$(BUILD_DIR)/Livro.o: $(SRC_DIR)/Livro.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Livro.cpp -o $(BUILD_DIR)/Livro.o

$(BUILD_DIR)/Professor.o: $(SRC_DIR)/Professor.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Professor.cpp -o $(BUILD_DIR)/Professor.o

$(BUILD_DIR)/Usuario.o: $(SRC_DIR)/Usuario.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Usuario.cpp -o $(BUILD_DIR)/Usuario.o

$(BUILD_DIR)/Validador.o: $(SRC_DIR)/Validador.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(SRC_DIR)/Validador.cpp -o $(BUILD_DIR)/Validador.o


# ===========================
# OBJETOS BD 
# =========================== 
OBJETOS_BD = $(BUILD_DIR)/Banco_de_dados.o $(BUILD_DIR)/Conexao_bd.o $(BUILD_DIR)/Conversor_Data.o

$(BUILD_DIR)/Banco_de_dados.o: $(BD_DIR)/Banco_de_dados.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(BD_DIR)/Banco_de_dados.cpp -o $(BUILD_DIR)/Banco_de_dados.o

$(BUILD_DIR)/Conexao_bd.o: $(BD_DIR)/Conexao_bd.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(BD_DIR)/Conexao_bd.cpp -o $(BUILD_DIR)/Conexao_bd.o

$(BUILD_DIR)/Conversor_Data.o: $(BD_DIR)/Conversor_Data.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) -c $(BD_DIR)/Conversor_Data.cpp -o $(BUILD_DIR)/Conversor_Data.o


# ============================
# DECLARAÇÃO PARA LER OS .D
# ============================
-include $(BUILD_DIR)/*.d

# ============================
# EXECUTÁVEL 
# ============================



$(EXECUTAVEL): $(OBJETOS_NORMAIS) $(OBJETOS_SCREEN) $(OBJETOS_BD) 
	$(CXX) $(OBJETOS_NORMAIS) $(OBJETOS_SCREEN) $(OBJETOS_BD) $(LDLIBS) $(RAYLIB_LIB) -o $(EXECUTAVEL) \
	    -lGL -lm -lpthread -ldl -lrt -lX11
# ==========================
# TESTES
# ==========================

## ==========================
## RELATORIO TESTES
## ==========================
.PHONY: relatorio
relatorio: 
	gcovr -r . --html --html-details -o relatorio.html --exclude '.*doctest\.h'
## ==========================
## DIRETORIO TESTES
## ==========================

TEST_DIR = tests

## ==========================
## OBJETOS TESTES
## ==========================
OBJETO_TEST_MAIN = $(BUILD_DIR)/Test_Main.o

$(OBJETO_TEST_MAIN): $(TEST_DIR)/Test_Main.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(TEST_DIR) -c $(TEST_DIR)/Test_Main.cpp -o $(OBJETO_TEST_MAIN)

$(BUILD_DIR)/Test_Livro.o: $(TEST_DIR)/Test_Livro.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Livro.cpp -o $(BUILD_DIR)/Test_Livro.o 

$(BUILD_DIR)/Test_AcervoLivro.o: $(TEST_DIR)/Test_AcervoLivro.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_AcervoLivro.cpp -o $(BUILD_DIR)/Test_AcervoLivro.o 

$(BUILD_DIR)/Test_AcervoPessoas.o: $(TEST_DIR)/Test_AcervoPessoas.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_AcervoPessoas.cpp -o $(BUILD_DIR)/Test_AcervoPessoas.o 

$(BUILD_DIR)/Test_Bibliotecario.o: $(TEST_DIR)/Test_Bibliotecario.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Bibliotecario.cpp -o $(BUILD_DIR)/Test_Bibliotecario.o 

$(BUILD_DIR)/Test_Funcionario_Premium.o: $(TEST_DIR)/Test_Funcionario_Premium.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Funcionario_Premium.cpp -o $(BUILD_DIR)/Test_Funcionario_Premium.o 

$(BUILD_DIR)/Test_Gerenciador_Emprestimo.o: $(TEST_DIR)/Test_Gerenciador_Emprestimo.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Gerenciador_Emprestimo.cpp -o $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o 

$(BUILD_DIR)/Test_Gerenciador_Pedidos.o: $(TEST_DIR)/Test_Gerenciador_Pedidos.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Gerenciador_Pedidos.cpp -o $(BUILD_DIR)/Test_Gerenciador_Pedidos.o 

$(BUILD_DIR)/Test_Usuario.o: $(TEST_DIR)/Test_Usuario.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Usuario.cpp -o $(BUILD_DIR)/Test_Usuario.o 

$(BUILD_DIR)/Test_Validador.o: $(TEST_DIR)/Test_Validador.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $(TEST_DIR)/Test_Validador.cpp -o $(BUILD_DIR)/Test_Validador.o 

## ==========================
## OBJETOS COVERAGE
## ==========================
$(BUILD_DIR)/cov_Livro.o: $(SRC_DIR)/Livro.cpp 
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Livro.cpp -o $(BUILD_DIR)/cov_Livro.o

$(BUILD_DIR)/cov_Usuario.o: $(SRC_DIR)/Usuario.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Usuario.cpp -o $(BUILD_DIR)/cov_Usuario.o

$(BUILD_DIR)/cov_Validador.o: $(SRC_DIR)/Validador.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Validador.cpp -o $(BUILD_DIR)/cov_Validador.o

$(BUILD_DIR)/cov_Gerenciador_Pedidos.o: $(SRC_DIR)/Gerenciador_Pedidos.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Gerenciador_Pedidos.cpp -o $(BUILD_DIR)/cov_Gerenciador_Pedidos.o

$(BUILD_DIR)/cov_Gerenciador_Emprestimo.o: $(SRC_DIR)/Gerenciador_Emprestimo.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Gerenciador_Emprestimo.cpp -o $(BUILD_DIR)/cov_Gerenciador_Emprestimo.o

$(BUILD_DIR)/cov_Funcionario_Premium.o: $(SRC_DIR)/Funcionario_Premium.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Funcionario_Premium.cpp -o $(BUILD_DIR)/cov_Funcionario_Premium.o

$(BUILD_DIR)/cov_Bibliotecario.o: $(SRC_DIR)/Bibliotecario.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Bibliotecario.cpp -o $(BUILD_DIR)/cov_Bibliotecario.o

$(BUILD_DIR)/cov_Professor.o: $(SRC_DIR)/Professor.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Professor.cpp -o $(BUILD_DIR)/cov_Professor.o

$(BUILD_DIR)/cov_Acervo_Livro.o: $(SRC_DIR)/Acervo_Livro.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Acervo_Livro.cpp -o $(BUILD_DIR)/cov_Acervo_Livro.o

$(BUILD_DIR)/cov_Acervo_Pessoas.o: $(SRC_DIR)/Acervo_Pessoas.cpp
	$(CXX) $(CXXFLAGS) $(DFLAGS) --coverage -I$(INCLUDE_DIR) -c $(SRC_DIR)/Acervo_Pessoas.cpp -o $(BUILD_DIR)/cov_Acervo_Pessoas.o


## ==========================
## LISTA DE OBJETOS COVERAGE
## ==========================

OBJETOS_COBERTURA = $(BUILD_DIR)/cov_Livro.o $(BUILD_DIR)/cov_Usuario.o $(BUILD_DIR)/cov_Validador.o $(BUILD_DIR)/cov_Gerenciador_Pedidos.o $(BUILD_DIR)/cov_Gerenciador_Emprestimo.o $(BUILD_DIR)/cov_Funcionario_Premium.o $(BUILD_DIR)/cov_Professor.o $(BUILD_DIR)/cov_Acervo_Livro.o $(BUILD_DIR)/cov_Acervo_Pessoas.o $(BUILD_DIR)/cov_Bibliotecario.o

## ==========================
## EXECUTÁVEIS TESTES
## ==========================


$(BUILD_DIR)/Test_Livro: $(BUILD_DIR)/Test_Livro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Livro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Livro

$(BUILD_DIR)/Test_Validador: $(BUILD_DIR)/Test_Validador.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Validador.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Validador

$(BUILD_DIR)/Test_Usuario: $(BUILD_DIR)/Test_Usuario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Usuario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Usuario

$(BUILD_DIR)/Test_Gerenciador_Pedidos: $(BUILD_DIR)/Test_Gerenciador_Pedidos.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Gerenciador_Pedidos.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Gerenciador_Pedidos

$(BUILD_DIR)/Test_Gerenciador_Emprestimo: $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Gerenciador_Emprestimo.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Gerenciador_Emprestimo

$(BUILD_DIR)/Test_Funcionario_Premium: $(BUILD_DIR)/Test_Funcionario_Premium.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Funcionario_Premium.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Funcionario_Premium

$(BUILD_DIR)/Test_Bibliotecario: $(BUILD_DIR)/Test_Bibliotecario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_Bibliotecario.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_Bibliotecario

$(BUILD_DIR)/Test_AcervoPessoas: $(BUILD_DIR)/Test_AcervoPessoas.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_AcervoPessoas.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_AcervoPessoas

$(BUILD_DIR)/Test_AcervoLivro: $(BUILD_DIR)/Test_AcervoLivro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN)
	$(CXX) --coverage $(BUILD_DIR)/Test_AcervoLivro.o $(OBJETOS_COBERTURA) $(OBJETO_TEST_MAIN) -o $(BUILD_DIR)/Test_AcervoLivro

## ==========================
##	ALL TESTES 
## ==========================
.PHONY: testes run-testes

testes:  $(BUILD_DIR)/Test_Livro $(BUILD_DIR)/Test_AcervoLivro $(BUILD_DIR)/Test_AcervoPessoas $(BUILD_DIR)/Test_Bibliotecario $(BUILD_DIR)/Test_Funcionario_Premium $(BUILD_DIR)/Test_Gerenciador_Emprestimo $(BUILD_DIR)/Test_Gerenciador_Pedidos $(BUILD_DIR)/Test_Usuario $(BUILD_DIR)/Test_Validador

run-testes: testes
	./$(BUILD_DIR)/Test_Livro
	./$(BUILD_DIR)/Test_AcervoLivro
	./$(BUILD_DIR)/Test_AcervoPessoas
	./$(BUILD_DIR)/Test_Bibliotecario
	./$(BUILD_DIR)/Test_Funcionario_Premium
	./$(BUILD_DIR)/Test_Gerenciador_Emprestimo
	./$(BUILD_DIR)/Test_Gerenciador_Pedidos
	./$(BUILD_DIR)/Test_Usuario
	./$(BUILD_DIR)/Test_Validador


## =============================
## ALVOS p/ EXECUTAR OS TESTES
## =============================	
.PHONY: teste-Livro teste-Acervo_Livro teste-Acervo_Pessoas teste-Bibliotecario teste-Funcionario_Premium teste-Gerenciador_Emprestimo teste-Gerenciador_Pedidos teste-Usuario teste-Validador

teste-Livro: $(BUILD_DIR)/Test_Livro 
	./$(BUILD_DIR)/Test_Livro

teste-Acervo_Livro: $(BUILD_DIR)/Test_AcervoLivro
	./$(BUILD_DIR)/Test_AcervoLivro

teste-Acervo_Pessoas: $(BUILD_DIR)/Test_AcervoPessoas
	./$(BUILD_DIR)/Test_AcervoPessoas

teste-Bibliotecario: $(BUILD_DIR)/Test_Bibliotecario
	./$(BUILD_DIR)/Test_Bibliotecario

teste-Funcionario_Premium: $(BUILD_DIR)/Test_Funcionario_Premium
	./$(BUILD_DIR)/Test_Funcionario_Premium

teste-Gerenciador_Emprestimo: $(BUILD_DIR)/Test_Gerenciador_Emprestimo
	./$(BUILD_DIR)/Test_Gerenciador_Emprestimo

teste-Gerenciador_Pedidos: $(BUILD_DIR)/Test_Gerenciador_Pedidos
	./$(BUILD_DIR)/Test_Gerenciador_Pedidos

teste-Usuario: $(BUILD_DIR)/Test_Usuario
	./$(BUILD_DIR)/Test_Usuario

teste-Validador: $(BUILD_DIR)/Test_Validador
	./$(BUILD_DIR)/Test_Validador

## =============================
## LIMPEZA
## =============================
.PHONY: clean

clean:
	rm -f $(BUILD_DIR)/*
	rm -f $(EXECUTAVEL)
	rm -f relatorio*
	find . -type f \( \
		-name "*.gcda" -o \
		-name "*.gcno" -o \
		-name "*.gcov" \
	\) -delete