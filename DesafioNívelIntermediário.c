#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h> // Para acentuação (opcional)

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Função para remover o '\n' deixado pelo fgets
void removerNewline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') s[len - 1] = '\0';
}

// Função para cadastrar os territórios
void cadastrarTerritorios(Territorio *mapa, int qtd) {
    printf("\n=== Cadastro de Territórios ===\n");
    for (int i = 0; i < qtd; i++) {
        printf("\nTerritório %d:\n", i + 1);
        printf("Nome: ");
        fgets(mapa[i].nome, 30, stdin);
        removerNewline(mapa[i].nome);

        printf("Cor (ex: vermelho, azul): ");
        fgets(mapa[i].cor, 10, stdin);
        removerNewline(mapa[i].cor);

        printf("Número de tropas: ");
        scanf("%d", &mapa[i].tropas);
        getchar(); // limpa o buffer
    }
}

// Função para exibir os territórios
void exibirTerritorios(Territorio *mapa, int qtd) {
    printf("\n=== Situação dos Territórios ===\n");
    for (int i = 0; i < qtd; i++) {
        printf("%d - %-15s | Cor: %-10s | Tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

// Função que simula o ataque entre dois territórios
void atacar(Territorio *atacante, Territorio *defensor) {
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("\n⚠️  Você não pode atacar um território da mesma cor!\n");
        return;
    }

    printf("\n🎲 Simulando batalha entre %s (atacante) e %s (defensor)...\n",
           atacante->nome, defensor->nome);

    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("Dado do atacante: %d\n", dadoAtacante);
    printf("Dado do defensor: %d\n", dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("\n💥 O atacante venceu a batalha!\n");
        strcpy(defensor->cor, atacante->cor); // defensor muda de dono
        defensor->tropas = atacante->tropas / 2; // metade das tropas do atacante
        atacante->tropas /= 2; // atacante perde metade também
    } else {
        printf("\n🛡️  O defensor resistiu ao ataque!\n");
        atacante->tropas -= 1; // atacante perde uma tropa
        if (atacante->tropas < 0) atacante->tropas = 0;
    }
}

// Função para liberar a memória
void liberarMemoria(Territorio *mapa) {
    free(mapa);
    printf("\n🧹 Memória liberada com sucesso!\n");
}

int main() {
    setlocale(LC_ALL, "Portuguese_Brazil.1252");
    srand(time(NULL)); // Garante aleatoriedade dos dados

    int qtd;
    printf("Quantos territórios deseja cadastrar? ");
    scanf("%d", &qtd);
    getchar(); // limpa buffer

    // Alocação dinâmica do vetor de territórios
    Territorio *mapa = (Territorio *)calloc(qtd, sizeof(Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }

    cadastrarTerritorios(mapa, qtd);
    exibirTerritorios(mapa, qtd);

    int op;
    do {
        printf("\n--- MENU DE ATAQUE ---\n");
        printf("1 - Realizar ataque\n");
        printf("2 - Exibir territórios\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &op);
        getchar();

        if (op == 1) {
            int iAtacante, iDefensor;
            exibirTerritorios(mapa, qtd);
            printf("\nEscolha o território atacante (índice): ");
            scanf("%d", &iAtacante);
            printf("Escolha o território defensor (índice): ");
            scanf("%d", &iDefensor);
            getchar();

            if (iAtacante >= 0 && iAtacante < qtd && iDefensor >= 0 && iDefensor < qtd) {
                atacar(&mapa[iAtacante], &mapa[iDefensor]);
            } else {
                printf("\n⚠️  Índices inválidos!\n");
            }
        } else if (op == 2) {
            exibirTerritorios(mapa, qtd);
        }
    } while (op != 0);

    liberarMemoria(mapa);
    printf("\n🏁 Programa encerrado.\n");
    return 0;
}