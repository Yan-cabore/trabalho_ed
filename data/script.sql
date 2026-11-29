

INSERT INTO tipo_pet (codigo, descricao) VALUES (1, 'Cachorro');
INSERT INTO tipo_pet (codigo, descricao) VALUES (2, 'Gato');
INSERT INTO tipo_pet (codigo, descricao) VALUES (3, 'Papagaio');

INSERT INTO pessoa (codigo, nome, fone, data_nascimento, endereco) VALUES (10, 'Ana Silva', '9999-1111', '15/04/1995', 'Rua A, 123');
INSERT INTO pessoa (codigo, nome, fone, data_nascimento, endereco) VALUES (20, 'Carlos Souza', '9999-2222', '20/08/1988', 'Rua B, 456');
INSERT INTO pessoa (codigo, nome, fone, data_nascimento, endereco) VALUES (30, 'Bruno Lima', '9999-3333', '10/01/2000', 'Rua C, 789');

INSERT INTO pet (codigo, codigo_pes, nome, codigo_tipo_pet) VALUES (101, 10, 'Rex', 1);
INSERT INTO pet (codigo, codigo_pes, nome, codigo_tipo_pet) VALUES (102, 20, 'Mingau', 2);
INSERT INTO pet (codigo, codigo_pes, nome, codigo_tipo_pet) VALUES (103, 10, 'Bob', 1);

INSERT INTO pessoa (codigo, nome, fone, data_nascimento, endereco) VALUES (10, 'Ana Duplicada', '0000-0000', '01/01/2000', 'Rua X');
INSERT INTO pet (codigo, codigo_pes, nome, codigo_tipo_pet) VALUES (104, 99, 'Thor', 1);
DELETE FROM pessoa WHERE codigo = 10;

SELECT * FROM pessoa;
SELECT * FROM pessoa ORDER BY nome;
SELECT * FROM pet ORDER BY nome;
SELECT * FROM tipo_pet ORDER BY descricao;

UPDATE pet SET nome = 'Rex II' WHERE codigo = 101;
DELETE FROM pet WHERE codigo = 102;
DELETE FROM pessoa WHERE codigo = 20;