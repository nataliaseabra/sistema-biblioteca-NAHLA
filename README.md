# NAHLA - Sistema de Biblioteca

## Sumário

- [Sobre](#sobre-o-projeto)
- [Estrutura](#estrutura-do-projeto)
- [Funcionalidades](#funcionalidades)
- [Instalação](#como-instalar)
- [Equipe](#autores)

## Sobre o projeto

Este é um sistema de gestão de uma biblioteca universitária que visa atender às demandas dos alunos e funcionários operantes do sistema.

Durante este processo, ele engloba a perspectiva do usuário do sistema como um aluno, o qual consegue buscar um livro, solicitar a reserva deste, verificar a data de devolução, entre outras funções, e também como um bibliotecário, em que ele obtém um controle dos exemplares atuais no local, podendo adicionar, remover ou verificar informações desejadas, e dos usuários atualmente cadastrados no sistema.

## Estrutura do Projeto

<details>
<summary>📂 2026-2-METATURMA-grupo11/</summary>

<details>
<summary>📂 build/ — Arquivos gerados durante a compilação</summary>

- Arquivos `.o` e `.d`
- Executável `NAHLA`

</details>

<details>
<summary>📂 dados/ — Dados do sistema</summary>

- Diretório destinado ao armazenamento de dados

</details>

<details>
<summary>📂 design/ — Documentação e imagens</summary>

- Cartao CRC.pdf
- User_Stories.pdf

<details>
<summary>📂 imagens/</summary>

- codigo_limpo.png
- engenharia_software_moderna.png
- geometria_analitica_algebra_linear.png
- principios_praticas_cpp.png

</details>
</details>

<details>
<summary>📂 include/ — Arquivos de cabeçalho</summary>

- Acervo_Livro.hpp
- Acervo_Pessoas.hpp
- Bibliotecario.hpp
- Funcionario_Premium.hpp
- Gerenciador_Emprestimo.hpp
- Gerenciador_Pedidos.hpp
- Livro.hpp
- Professor.hpp
- Usuario.hpp
- Validador.hpp

<details>
<summary>📂 BD/ — Cabeçalhos do banco de dados</summary>

- Banco_de_dados.hpp
- Conexao_bd.hpp
- Conversor_Data.hpp

</details>

<details>
<summary>📂 Telas/ — Cabeçalhos da interface gráfica</summary>

- FuncoesUteis.hpp
- TelaGerenciarBiblioteca.hpp
- TelaGerenciarEmprestimos.hpp
- TelaGerenciarPedidos.hpp
- TelaLogin.hpp
- TelaMeuPerfil.hpp
- TelaMeusEmprestimos.hpp
- TelaMeusPedidos.hpp
- TelaPedirLivro.hpp
- TelaUsuario.hpp

</details>
</details>

<details>
<summary>📂 sql/ — Scripts SQL</summary>

- Criar_tabelas.sql

</details>

<details>
<summary>📂 src/ — Implementações das classes</summary>

- Acervo_Livro.cpp
- Acervo_Pessoas.cpp
- Bibliotecario.cpp
- Funcionario_Premium.cpp
- Gerenciador_Emprestimo.cpp
- Gerenciador_Pedidos.cpp
- Livro.cpp
- Professor.cpp
- Usuario.cpp
- Validador.cpp
- main.cpp

<details>
<summary>📂 BD/ — Implementação do banco de dados</summary>

- Banco_de_dados.cpp
- Conexao_bd.cpp
- Conversor_Data.cpp

</details>

<details>
<summary>📂 Telas/ — Implementação da interface gráfica</summary>

- FuncoesUteis.cpp
- TelaGerenciarBiblioteca.cpp
- TelaGerenciarEmprestimos.cpp
- TelaGerenciarPedidos.cpp
- TelaLogin.cpp
- TelaMeuPerfil.cpp
- TelaMeusEmprestimos.cpp
- TelaMeusPedidos.cpp
- TelaPedirLivro.cpp
- TelaUsuario.cpp

</details>
</details>

<details>
<summary>📂 tests/ — Testes automatizados</summary>

- Test_AcervoLivro.cpp
- Test_AcervoPessoas.cpp
- Test_Bibliotecario.cpp
- Test_Funcionario_Premium.cpp
- Test_Gerenciador_Emprestimo.cpp
- Test_Gerenciador_Pedidos.cpp
- Test_Livro.cpp
- Test_Main.cpp
- Test_Usuario.cpp
- Test_Validador.cpp
- doctest.h

</details>
</details>

## Funcionalidades

- Registrar Reserva
- Solicitar Renovação de Reserva
- Registrar Devolução
- Verificar Histórico de Reservas
- Buscar Usuário
- Adicionar Livro
- Remover Livro
- Buscar Livro
- Gerenciar estoque de Livros

## Como instalar

*Passo a passo utilizando o terminal Linux/WSL.*

**1. Clone o repositório através do comando:**

```bash
git clone https://github.com/pds2-dcc-ufmg/2026-2-METATURMA-grupo11.git
```

**2. Entre na pasta com o comando:**

```bash
cd 2026-2-METATURMA-grupo11
```

**3. Compile e execute o projeto com o comando:**

```bash
make run
```
**3. Acesse o sistema com os seguintes logins:
O id informado é para solicitação de livros;
Entrar como Aluno Pós Gradução
Login: 2026046789
Senha: 2026046789

Entrar como Aluno
Login: 2025046789
Senha: 2025046789

Entrar como Professor
Id: 12
Login: 202404678901
Senha: 202404678901

Entrar como Bibliotecario
Id: 13
Login: 202304678902
Senha: 202304678902

Entrar como Funcionario Comum
Login: 202204678903
Senha: 202204678903



> **Observação:** a compilação requer um ambiente Linux/WSL com as dependências de desenvolvimento necessárias para o projeto.


## Autores

- Aline
- Arthur
- Henrique
- Letícia
- Natalia