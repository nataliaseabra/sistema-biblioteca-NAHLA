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
    ('2024046789',12, 'Usuario 2'),
    ('2023046789',13, 'Usuario 3'),
    ('2022046789',14, 'Usuario 4');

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
    diretoriocapa TEXT
);


INSERT OR IGNORE INTO livros (ISBN, titulo, autor, pais, editora, ano, CDD, diretoriocapa) 
VALUES
    ("9788535910663","Dom Casmurro","Machado de Assis","Brasil","Garnier",1899,"869.93","design/imagens/domcasm.png"),
    ("1234567891234","titulox","autorx","paix","editorax",1900,"625.4","design/imagens/Mindful.png");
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