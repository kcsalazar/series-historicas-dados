#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 3000

typedef struct {
    int concurso;
    char data[11];
    int dezenas[6];
} RegistroMegaSena;

typedef struct {
    int numero;
    int frequencia;
} Frequencia;

RegistroMegaSena* carregarDados(const char* nomeArquivo, int* total);
void frequenciaDezenas(RegistroMegaSena* registros, int total);
void mediaDezenasPorConcurso(RegistroMegaSena* registros, int total);
void listarConcursosPorIntervalo(RegistroMegaSena* registros, int total, int inicio, int fim);
void maiorSequenciaConsecutiva(RegistroMegaSena* registros, int total);
void maiorIntervaloSemSair(RegistroMegaSena* registros, int total);
void estatisticasPorMes(RegistroMegaSena* registros, int total);
void ordenarFrequencias(Frequencia* freq, int tamanho);
void exibirMenu();

int main() {
    RegistroMegaSena* registros;
    int total = 0;
    int opcao, inicio, fim;

    registros = carregarDados("mega_sena.csv", &total);
    if (registros == NULL) {
        printf("Erro ao carregar o arquivo. Verifique se o arquivo mega_sena.csv existe no mesmo diretorio.\n");
        return 1;
    }

    printf("Dados carregados com sucesso! Total de concursos: %d\n", total);

    do {
        exibirMenu();
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                frequenciaDezenas(registros, total);
                break;
            case 2:
                mediaDezenasPorConcurso(registros, total);
                break;
            case 3:
                printf("Digite o concurso inicial: ");
                scanf("%d", &inicio);
                printf("Digite o concurso final: ");
                scanf("%d", &fim);
                listarConcursosPorIntervalo(registros, total, inicio, fim);
                break;
            case 4:
                maiorSequenciaConsecutiva(registros, total);
                break;
            case 5:
                maiorIntervaloSemSair(registros, total);
                break;
            case 6:
                estatisticasPorMes(registros, total);
                break;
            case 0:
                printf("Encerrando o programa.\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    free(registros);
    return 0;
}
RegistroMegaSena* carregarDados(const char* nomeArquivo, int* total) {
    FILE* arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        return NULL;
    }

    RegistroMegaSena* registros = malloc(MAX * sizeof(RegistroMegaSena));
    if (registros == NULL) {
        fclose(arquivo);
        return NULL;
    }

    char linha[256];
    *total = 0;

    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo) && *total < MAX) {
        RegistroMegaSena r;
        char* token = strtok(linha, ";");
        if (token == NULL) continue;
        r.concurso = atoi(token);

        token = strtok(NULL, ";");
        if (token == NULL) continue;
        strcpy(r.data, token);

        for (int i = 0; i < 6; i++) {
            token = strtok(NULL, ";\n");
            if (token == NULL) break;
            r.dezenas[i] = atoi(token);
        }

        registros[*total] = r;
        (*total)++;
    }

    fclose(arquivo);
    return registros;
}

void frequenciaDezenas(RegistroMegaSena* registros, int total) {
    Frequencia freq[60];
    for (int i = 0; i < 60; i++) {
        freq[i].numero = i + 1;
        freq[i].frequencia = 0;
    }

    for (int i = 0; i < total; i++) {
        for (int j = 0; j < 6; j++) {
            int dezena = registros[i].dezenas[j];
            if (dezena >= 1 && dezena <= 60) {
                freq[dezena - 1].frequencia++;
            }
        }
    }

    ordenarFrequencias(freq, 60);

    printf("\nFrequencia das dezenas (da mais sorteada para a menos sorteada):\n");
    for (int i = 0; i < 60; i++) {
        printf("Dezena %02d: %d vezes\n", freq[i].numero, freq[i].frequencia);
    }
}

void mediaDezenasPorConcurso(RegistroMegaSena* registros, int total) {
    double soma = 0;
    int totalDezenas = 0;

    for (int i = 0; i < total; i++) {
        for (int j = 0; j < 6; j++) {
            soma += registros[i].dezenas[j];
            totalDezenas++;
        }
    }

    double media = soma / totalDezenas;
    printf("\nMedia das dezenas sorteadas: %.2f\n", media);
}
void listarConcursosPorIntervalo(RegistroMegaSena* registros, int total, int inicio, int fim) {
    printf("\nConcursos de %d a %d:\n", inicio, fim);
    for (int i = 0; i < total; i++) {
        if (registros[i].concurso >= inicio && registros[i].concurso <= fim) {
            printf("Concurso %d - Data: %s - Dezenas: ", registros[i].concurso, registros[i].data);
            for (int j = 0; j < 6; j++) {
                printf("%02d ", registros[i].dezenas[j]);
            }
            printf("\n");
        }
    }
}

void maiorSequenciaConsecutiva(RegistroMegaSena* registros, int total) {
    int maiorSequencia = 0;
    int concursoMaior = 0;

    for (int i = 0; i < total; i++) {
        int sequenciaAtual = 1;
        for (int j = 1; j < 6; j++) {
            if (registros[i].dezenas[j] == registros[i].dezenas[j - 1] + 1) {
                sequenciaAtual++;
            } else {
                if (sequenciaAtual > maiorSequencia) {
                    maiorSequencia = sequenciaAtual;
                    concursoMaior = registros[i].concurso;
                }
                sequenciaAtual = 1;
            }
        }
        if (sequenciaAtual > maiorSequencia) {
            maiorSequencia = sequenciaAtual;
            concursoMaior = registros[i].concurso;
        }
    }

    printf("\nMaior sequencia consecutiva: %d dezenas no concurso %d\n", maiorSequencia, concursoMaior);
}

void maiorIntervaloSemSair(RegistroMegaSena* registros, int total) {
    int ultimoSorteio[61];
    for (int i = 1; i <= 60; i++) {
        ultimoSorteio[i] = -1;
    }

    for (int i = 0; i < total; i++) {
        for (int j = 0; j < 6; j++) {
            ultimoSorteio[registros[i].dezenas[j]] = registros[i].concurso;
        }
    }

    int maiorIntervalo = 0;
    int dezenaMaior = 0;
    for (int i = 1; i <= 60; i++) {
        int intervalo = total > 0 ? registros[total - 1].concurso - ultimoSorteio[i] : 0;
        if (intervalo > maiorIntervalo) {
            maiorIntervalo = intervalo;
            dezenaMaior = i;
        }
    }

    printf("\nDezena com maior intervalo sem sair: %02d (%d concursos sem sair)\n", dezenaMaior, maiorIntervalo);
}

void estatisticasPorMes(RegistroMegaSena* registros, int total) {
    int meses[13] = {0};

    for (int i = 0; i < total; i++) {
        int mes;
        sscanf(registros[i].data, "%*d/%d/%*d", &mes);
        if (mes >= 1 && mes <= 12) {
            meses[mes]++;
        }
    }

    printf("\nQuantidade de concursos por mes:\n");
    for (int i = 1; i <= 12; i++) {
        printf("Mes %02d: %d concursos\n", i, meses[i]);
    }
}

void ordenarFrequencias(Frequencia* freq, int tamanho) {
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - i - 1; j++) {
            if (freq[j].frequencia < freq[j + 1].frequencia) {
                Frequencia temp = freq[j];
                freq[j] = freq[j + 1];
                freq[j + 1] = temp;
            }
        }
    }
}

void exibirMenu() {
    printf("\n=== Analise de Series Historicas - Mega Sena ===\n");
    printf("1. Frequencia das dezenas\n");
    printf("2. Media das dezenas por concurso\n");
    printf("3. Listar concursos por intervalo\n");
    printf("4. Maior sequencia consecutiva\n");
    printf("5. Maior intervalo sem sair\n");
    printf("6. Estatisticas por mes\n");
    printf("0. Sair\n");
}
