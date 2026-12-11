# Séries Históricas de Dados — Mega Sena

Programa em C que carrega o histórico de concursos da Mega Sena a partir de um arquivo CSV e responde a perguntas sobre esses dados.

## Linguagem e ferramentas

- **Linguagem:** C
- **Bibliotecas:** apenas a biblioteca padrão — `stdio.h`, `stdlib.h` e `string.h`.
- **Arquivo principal:** `series-historicas-dados.c`.

## O que foi implementado

- Tipo abstrato de dados `RegistroMegaSena` (número do concurso, data e as 6 dezenas sorteadas) e `Frequencia` (dezena e quantidade de vezes sorteada).
- Leitura de um arquivo `mega_sena.csv` (até 3000 concursos, separados por `;`), com alocação dinâmica dos registros.
- Menu interativo em terminal com as seguintes consultas:
  1. Frequência das dezenas, ordenada da mais sorteada para a menos sorteada (ordenação por bolha decrescente).
  2. Média das dezenas sorteadas.
  3. Listagem dos concursos de um intervalo informado pelo usuário.
  4. Maior sequência de dezenas consecutivas em um mesmo concurso.
  5. Dezena com maior intervalo sem sair (concursos desde a última aparição).
  6. Quantidade de concursos por mês.

