CREATE TABLE IF NOT EXISTS usuarios (
    idGeral INTEGER PRIMARY KEY,
    idtipo INT NOT NULL,
    login TEXT NOT NULL UNIQUE,
    senha TEXT NOT NULL,
    nome TEXT NOT NULL
);

INSERT OR IGNORE INTO usuarios (id, login, senha, nome) 
VALUES
    (10, '2026046789', 'pass10', 'Usuario 0'),
    (11, '2025046789', 'pass11', 'Usuario 1'),
    (12, '2024046789', 'pass12', 'Usuario 2'),
    (13, '2023046789', 'pass13', 'Usuario 3'),
    (14, '2022046789', 'pass14', 'Usuario 4');