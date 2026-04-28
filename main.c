#include <stdio.h>
#include <stdlib.h>

#define MAX 20

// tabuleiro[i] guarda em qual coluna a rainha da linha i foi colocada
int tabuleiro[MAX];
int n;
int total = 0;

/*
 * Verifica se é seguro colocar uma rainha na linha 'linha', coluna 'col'.
 * Compara com todas as rainhas já posicionadas nas linhas anteriores.
 */
int ehValido(int linha, int col) {
    for (int i = 0; i < linha; i++) {

        // Checa se já tem rainha nessa coluna
        if (tabuleiro[i] == col)
            return 0;

        // Checa diagonal: se a diferença entre colunas for igual à diferença
        // entre linhas, significa que estão na mesma diagonal
        if (abs(tabuleiro[i] - col) == abs(i - linha))
            return 0;
    }
    return 1; // nenhum conflito, posição ok
}

/*
 * Mostra o tabuleiro no terminal com 'Q' nas rainhas e '.' nos espaços vazios.
 * Só serve pra visualizar a solução encontrada.
 */
void mostrarTabuleiro() {
    printf("--- Solucao %d ---\n", total);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (tabuleiro[i] == j)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
    printf("\n");
}

/*
 * Função principal do backtracking.
 * Tenta posicionar uma rainha em cada coluna da 'linha' atual.
 * Chama a si mesma para a próxima linha quando encontra uma posição válida.
 */
void posicionarRainha(int linha) {

    // Condição de parada: chegou além da última linha,
    // isso significa que todas as N rainhas foram colocadas com sucesso
    if (linha == n) {
        total++;
        mostrarTabuleiro();
        return;
    }

    for (int col = 0; col < n; col++) {

        // Testa se essa coluna é uma opção válida para a rainha atual
        if (ehValido(linha, col)) {

            // Faz a escolha: coloca a rainha nessa posição
            tabuleiro[linha] = col;

            // Avança: tenta resolver a próxima linha com essa escolha feita
            posicionarRainha(linha + 1);

            // Retrocesso acontece aqui quando a chamada acima retorna:
            // o loop continua e tabuleiro[linha] vai ser sobrescrito
            // pela próxima tentativa, descartando a escolha anterior
        }
    }
    // Se o for terminar sem achar nada, a função retorna sozinha
    // e o backtrack sobe um nível na recursão
}

int main() {
    printf("Quantas rainhas? N = ");
    scanf("%d", &n);
    printf("\n");

    posicionarRainha(0); // começa tentando preencher a linha 0

    printf("Total de solucoes para N=%d: %d\n", n, total);
    return 0;
}
