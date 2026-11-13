CREATE TABLE IF NOT EXISTS usuariosUFMG (
    login TEXT PRIMARY KEY,
    id INTEGER NOT NULL,
    nome TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS usuariosNAHLA (
    login TEXT PRIMARY KEY,
    id INTEGER NOT NULL,
    senha TEXT NOT NULL,
    nome TEXT NOT NULL,
    penalizado INT NOT NULL DEFAULT 0,
    data_penalizacao_fim TEXT,
    conta_ativa INT NOT NULL DEFAULT 1,


 FOREIGN KEY (login) REFERENCES usuariosUFMG(login)

);

INSERT OR IGNORE INTO usuariosUFMG (login, id, nome) 
VALUES
    ('2026046789',10, 'Usuario 0'),
    ('2025046789',11, 'Usuario 1'),
    ('202404678901',12, 'Usuario 2'),
    ('202304678902',13, 'Usuario 3'),
    ('202204678903',14, 'Usuario 4');

CREATE TABLE IF NOT EXISTS livros (
    ISBN TEXT PRIMARY KEY,
    titulo TEXT NOT NULL,
    autor TEXT NOT NULL,
    pais TEXT,
    editora TEXT,
    ano INTEGER,
    CDD TEXT,
    quantidade_exemplares_total INTEGER DEFAULT 0,
    quantidade_disponivel INTEGER DEFAULT 0,
    preco_unitario REAL DEFAULT 0,
    diretoriocapa TEXT,
    sinopse TEXT
);

INSERT OR IGNORE INTO livros
(ISBN, titulo, autor, pais, editora, ano, CDD, diretoriocapa)
VALUES
(
    '9788577807704',
    'Principios e Praticas de Programacao com C++',
    'Bjarne Stroustrup',
    'Brasil',
    'Bookman',
    2012,
    '005.133',
    'design/imagens/principios_praticas_cpp.png'
),
(
    '9788577804611',
    'Um Curso de Geometria Analitica e Algebra Linear',
    'Reginaldo J. Santos',
    'Brasil',
    'Imprensa Universitaria da UFMG',
    2010,
    '516.3',
    'design/imagens/geometria_analitica_algebra_linear.png'
),
(
    '9786586057375',
    'Engenharia de Software Moderna',
    'Marco Tulio Valente',
    'Brasil',
    'Independente',
    2020,
    '005.1',
    'design/imagens/engenharia_software_moderna.png'
),
(
    '9786586057310',
    'Codigo Limpo',
    'Robert C. Martin',
    'Estados Unidos',
    'Alta Books',
    2009,
    '005.1',
    'design/imagens/codigo_limpo.png'
),
(
    '9788577260362',
    'Matematica Discreta e suas Aplicacoes',
    'Kenneth H. Rosen',
    'Brasil',
    'McGraw-Hill',
    2009,
    '511.1',
    'design/imagens/matematica_discreta.png'
),
(
    '9786555584011',
    'Calculo: Volume 1',
    'James Stewart; Daniel Clegg; Saleem Watson',
    'Brasil',
    'Cengage Learning',
    2021,
    '515',
    'design/imagens/calculus.png'
);



--voce pega o usuario no acervo e acessa a lista dele para guardar o livro com esse isbn, e vice versa
CREATE TABLE IF NOT EXISTS emEspera (
    livro_isbn TEXT NOT NULL,
    usuario_login TEXT NOT NULL,

 FOREIGN KEY (usuario_login) REFERENCES usuariosNAHLA(login),
 FOREIGN KEY (livro_isbn) REFERENCES livros(isbn)
);

CREATE TABLE IF NOT EXISTS emprestimos (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    usuario_login TEXT NOT NULL,
    livro_isbn TEXT NOT NULL,
    data_emprestimo TEXT NOT NULL,
    data_devolucao TEXT NOT NULL,
    data_devolucao_real TEXT,
    ativo INTEGER NOT NULL DEFAULT 1,
    livro_danificado INTEGER NOT NULL DEFAULT 0,
    devolucao_solicitada INTEGER NOT NULL DEFAULT 0,

    FOREIGN KEY (usuario_login) REFERENCES usuariosNAHLA(login),
    FOREIGN KEY (livro_isbn) REFERENCES livros(isbn)
);    

CREATE TABLE IF NOT EXISTS pedidos (
    id_pedido INTEGER NOT NULL,
    livro_isbn TEXT NOT NULL,
    quantidade INTEGER NOT NULL,
    preco_total REAL NOT NULL,
    status TEXT NOT NULL,
    motivo_pedido_recusado TEXT,
    motivo_pedido_nao_concluido TEXT,
    funcionario_login TEXT NOT NULL,
    ja_catalogado INTEGER NOT NULL,

    FOREIGN KEY (livro_isbn) REFERENCES livros(ISBN),
    FOREIGN KEY (funcionario_login) REFERENCES usuariosNAHLA(login)
);