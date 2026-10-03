CC = g++
CFLAGS = -std=c++11 -Wall

BUILD_DIR = ./build
INCLUDE_DIR = ./include
SRC_DIR = ./src

all : main

${BUILD_DIR}/Acervo_Livro.o : ${INCLUDE_DIR}/Acervo_Livro.hpp ${INCLUDE_DIR}/Livro.hpp ${SRC_DIR}/Acervo_Livro.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Acervo_Livro.cpp -o ${BUILD_DIR}/Acervo_Livro.o

${BUILD_DIR}/Acervo_Pessoas.o : ${INCLUDE_DIR}/Acervo_Pessoas.hpp ${INCLUDE_DIR}/Usuario.hpp ${SRC_DIR}/Acervo_Pessoas.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Acervo_Pessoas.cpp -o ${BUILD_DIR}/Acervo_Pessoas.o											

${BUILD_DIR}/Emprestimo.o : ${INCLUDE_DIR}/Emprestimo.hpp ${INCLUDE_DIR}/Livro.hpp ${INCLUDE_DIR}/Usuario.hpp ${SRC_DIR}/Emprestimo.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Emprestimo.cpp -o ${BUILD_DIR}/Emprestimo.o

${BUILD_DIR}/Livro.o : ${INCLUDE_DIR}/Livro.hpp ${INCLUDE_DIR}/Acervo_Livro.hpp ${SRC_DIR}/Livro.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Livro.cpp -o ${BUILD_DIR}/Livro.o

${BUILD_DIR}/Usuario.o : ${INCLUDE_DIR}/Usuario.hpp ${INCLUDE_DIR}/Livro.hpp ${SRC_DIR}/Usuario.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Usuario.cpp -o ${BUILD_DIR}/Usuario.o

${BUILD_DIR}/Funcionario.o : ${INCLUDE_DIR}/Funcionario.hpp ${INCLUDE_DIR}/Usuario.hpp ${INCLUDE_DIR}/Acervo_Livro.hpp ${SRC_DIR}/Funcionario.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Usuario.cpp -o ${BUILD_DIR}/Funcionario.o

${BUILD_DIR}/Bibliotecario.o : ${INCLUDE_DIR}/Bibliotecario.hpp ${INCLUDE_DIR}/Funcionario.hpp ${SRC_DIR}/Bibliotecario.cpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/Bibliotecario.cpp -o ${BUILD_DIR}/Bibliotecario.o

${BUILD_DIR}/main.o :  ${INCLUDE_DIR}/Acervo_Livro.hpp ${INCLUDE_DIR}/Acervo_Pessoas.hpp ${INCLUDE_DIR}/Emprestimo.hpp ${INCLUDE_DIR}/Livro.hpp ${INCLUDE_DIR}/Usuario.hpp ${INCLUDE_DIR}/Funcionario.hpp ${INCLUDE_DIR}/Bibliotecario.hpp
	${CC} ${CFLAGS} -I ${INCLUDE_DIR} -c ${SRC_DIR}/main.cpp -o ${BUILD_DIR}/main.o

main : ${BUILD_DIR}/main.o ${BUILD_DIR}/Acervo_Livro.o ${BUILD_DIR}/Acervo_Pessoas.o ${BUILD_DIR}/Emprestimo.o ${BUILD_DIR}/Livro.o ${BUILD_DIR}/Usuario.o {BUILD_DIR}/Funcionario.o ${BUILD_DIR}/Bibliotecario.o
	${CC} ${CFLAGS} ${BUILD_DIR}/main.o ${BUILD_DIR}/Acervo_Livro.o ${BUILD_DIR}/Acervo_Pessoas.o ${BUILD_DIR}/Emprestimo.o ${BUILD_DIR}/Livro.o ${BUILD_DIR}/Usuario.o -o main

clean :
	rm -f main ${BUILD_DIR}/*.o