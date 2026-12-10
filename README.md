# Séries Históricas de Dados — Mega Sena

Programa em C que carrega o histórico de concursos da Mega Sena a partir de um arquivo CSV e responde a perguntas sobre esses dados.

## Origem do trabalho

- **Disciplina:** Estrutura de Dados I A (203662)
- **Curso:** Engenharia de Computação — UEPG
- **Ano:** 2025
- **Atividade:** “Séries históricas de dados”, do Google Classroom, entregue em 7 de junho de 2025 com nota 100/100. A atividade pedia definir um TAD para uma série histórica de dados, definir perguntas específicas sobre ela e implementar as consultas.
- **Autoria:** trabalho individual, conforme indicado na atividade.
- **Arquivo original:** `Série Históricas de Dados.c` (nome sem acento neste repositório: `series-historicas-dados.c`).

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

## Como executar

O programa espera um arquivo `mega_sena.csv` no mesmo diretório, com cabeçalho e linhas no formato `concurso;data;dezena1;dezena2;dezena3;dezena4;dezena5;dezena6`.

```bash
gcc series-historicas-dados.c -o series-historicas-dados
./series-historicas-dados
```

## Observação

O arquivo publicado aqui corresponde ao arquivo entregue no Classroom. O arquivo original não tinha comentários, portanto não houve alteração de conteúdo.
