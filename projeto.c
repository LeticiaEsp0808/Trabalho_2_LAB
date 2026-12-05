#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

typedef struct No {
    int valor;
    float x, y;           // Posição atual na tela
    float alvoX, alvoY;   // Posição de destino para animar
    struct No* prox;
    struct No* ant;
} No;

typedef struct {
    No* inicio;
    No* fim;
    int tamanho;
} Deque;

void inicializar(Deque* d) {
    d->inicio = NULL;
    d->fim = NULL;
    d->tamanho = 0;
}

// Organiza os blocos em linha reta no meio da tela
void atualizarPosicoes(Deque* d) {
    No* atual = d->inicio;
    for (int i = 0; i < d->tamanho; i++) {
        atual->alvoX = 100.0f + (i * 90.0f);
        atual->alvoY = 300.0f;
        atual = atual->prox;
    }
}

void inserirInicio(Deque* d, int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->x = 100.0f;
    novo->y = 80.0f;

    if (d->tamanho == 0) {
        novo->prox = novo;
        novo->ant = novo;
        d->inicio = novo;
        d->fim = novo;
    } else {
        novo->prox = d->inicio;
        novo->ant = d->fim;
        d->inicio->ant = novo;
        d->fim->prox = novo;
        d->inicio = novo;
    }

    d->tamanho++;
    atualizarPosicoes(d);
    printf("Inseriu %d no INICIO (Total: %d)\n", valor, d->tamanho);
}

void inserirFim(Deque* d, int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->x = 650.0f;
    novo->y = 80.0f; //animação se movendo para baixo

    if (d->tamanho == 0) {
        novo->prox = novo;
        novo->ant = novo;
        d->inicio = novo;
        d->fim = novo;
    } else {
        novo->prox = d->inicio;
        novo->ant = d->fim;
        d->fim->prox = novo;
        d->inicio->ant = novo;
        d->fim = novo;
    }

    d->tamanho++;
    atualizarPosicoes(d);
    printf("Inseriu %d no FIM (Total: %d)\n", valor, d->tamanho);
}

void removerInicio(Deque* d) {
    if (d->tamanho == 0) {
        printf("Deque vazio!\n");
        return;
    }

    No* lixo = d->inicio;
    printf("Removeu %d do INICIO\n", lixo->valor);

    if (d->tamanho == 1) {
        d->inicio = NULL;
        d->fim = NULL;
    } else {
        d->inicio = lixo->prox;
        d->inicio->ant = d->fim;
        d->fim->prox = d->inicio;
    }

    free(lixo);
    d->tamanho--;
    atualizarPosicoes(d);
}

void removerFim(Deque* d) {
    if (d->tamanho == 0) {
        printf("Deque vazio!\n");
        return;
    }

    No* lixo = d->fim;
    printf("Removeu %d do FIM\n", lixo->valor);

    if (d->tamanho == 1) {
        d->inicio = NULL;
        d->fim = NULL;
    } else {
        d->fim = lixo->ant;
        d->fim->prox = d->inicio;
        d->inicio->ant = d->fim;
    }

    free(lixo);
    d->tamanho--;
    atualizarPosicoes(d);
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* janela = SDL_CreateWindow("Deque Circular - SDL3", 800, 500, 0);
    SDL_Renderer* tela = SDL_CreateRenderer(janela, NULL);

    Deque d;
    inicializar(&d);

    int proximoValor = 1;
    bool rodando = true;
    SDL_Event e;

    printf("Controles: [Q] Insere Inicio | [W] Insere Fim | [A] Remove Inicio | [S] Remove Fim\n");

    //teclado
    while (rodando) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                rodando = false;
            }
            if (e.type == SDL_EVENT_KEY_DOWN) {
                if (e.key.key == SDLK_Q) inserirInicio(&d, proximoValor++);
                if (e.key.key == SDLK_W) inserirFim(&d, proximoValor++);
                if (e.key.key == SDLK_A) removerInicio(&d);
                if (e.key.key == SDLK_S) removerFim(&d);
            }
        }
        // animacao e tela
        No* atual = d.inicio;
        for (int i = 0; i < d.tamanho; i++) {
            atual->x += (atual->alvoX - atual->x) * 0.1f;
            atual->y += (atual->alvoY - atual->y) * 0.1f;
            atual = atual->prox;
        }
        SDL_SetRenderDrawColor(tela, 30, 30, 35, 255);
        SDL_RenderClear(tela);

        if (d.tamanho > 0) {
            // Linhas retas entre vizinhos
            atual = d.inicio;
            SDL_SetRenderDrawColor(tela, 200, 200, 200, 255);
            for (int i = 0; i < d.tamanho - 1; i++) {
                SDL_RenderLine(tela, atual->x + 30, atual->y + 30,
                               atual->prox->x + 30, atual->prox->y + 30);
                atual = atual->prox;
            }

            // Linha amarela que liga fim e inicio
            SDL_SetRenderDrawColor(tela, 255, 215, 0, 255);
            float xIni = d.inicio->x + 30;
            float yIni = d.inicio->y;
            float xFim = d.fim->x + 30;
            float yFim = d.fim->y;
            //criaçao linha amarela que completa o ciclo
            SDL_RenderLine(tela, xFim, yFim, xFim, yFim - 50); 
            SDL_RenderLine(tela, xFim, yFim - 50, xIni, yIni - 50);
            SDL_RenderLine(tela, xIni, yIni - 50, xIni, yIni);
        }

        atual = d.inicio;
        for (int i = 0; i < d.tamanho; i++) {
            SDL_FRect bloco = { atual->x, atual->y, 60.0f, 60.0f };

            // Verde = Início | Vermelho = Fim | Azul = Meio
            if (atual == d.inicio) {
                SDL_SetRenderDrawColor(tela, 105, 222, 179, 255);
            } else if (atual == d.fim) {
                SDL_SetRenderDrawColor(tela, 255, 84, 84, 255);
            } else {
                SDL_SetRenderDrawColor(tela, 148, 200, 255, 255);
            }
            SDL_RenderFillRect(tela, &bloco);

            SDL_SetRenderDrawColor(tela, 255, 255, 255, 255);
            SDL_RenderRect(tela, &bloco);

        // Define a cor branca e digita o texto no meio do bloco
        SDL_SetRenderDrawColor(tela, 255, 255, 255, 255);
        SDL_RenderDebugTextFormat(tela, atual->x + 25.0f, atual->y + 25.0f, "%d", atual->valor);

            atual = atual->prox;
        }

        SDL_RenderPresent(tela);
        SDL_Delay(16);
    }

    while (d.tamanho > 0) {
        removerInicio(&d);
    }

    SDL_DestroyRenderer(tela);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
