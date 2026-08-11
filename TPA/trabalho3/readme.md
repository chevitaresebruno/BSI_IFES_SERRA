# Código simples e com algumas warning.
## Boa parte feita com o chatgpt (inclusive com o readme.md)

## Testando o código:
Existem duas formas de testar o código. A primeira é simplesmente executar o código e seguir os inputs do menu.

A segunda forma e montar um arquivo de teste em txt com os comandos a serem executados (bem melhor). Após a execução de todos os comandos do arquivo, você pode continuar seguindo o uso do aplicativo normalmente via teclado.

| **Comando**    | **Forma de Uso**                      | **Exemplo**               | **Descrição**                                                 |
| -------------- | ------------------------------------- | ------------------------- | ------------------------------------------------------------- |
| `addCurso`     | `addCurso <nome> <cargaHoraria>`      | `addCurso Programacao 80` | Adiciona um curso com o nome e carga horária especificada     |
| `remCurso`     | `remCurso <nome>`                     | `remCurso Programacao`    | Remove um curso pelo nome                                     |
| `addDep`       | `addDep <cursoOrigem> <cursoDestino>` | `addDep Programacao ED`   | Adiciona uma dependência entre dois cursos                    |
| `remDep`       | `remDep <cursoOrigem> <cursoDestino>` | `remDep Programacao ED`   | Remove a dependência entre dois cursos                        |
| `listarCiclos` | `listarCiclos`                        | `listarCiclos`            | Lista cursos que participam de ciclos de dependência          |
| `listarOrdem`  | `listarOrdem`                         | `listarOrdem`             | Lista uma ordem possível dos cursos (sem violar dependências) |
| `import` | `import <filePath>` | `import ./input/myFile.txt` | Executa os comandos existentes no arquivo passado para importar (útil para melhorar a organização das entredas) |
