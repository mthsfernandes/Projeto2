#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/keyboard.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define OFFSET_X 489
#define OFFSET_Y 69

#define COLUNAS ((1433 - OFFSET_X) / 67)
#define LINHAS  ((1010 - OFFSET_Y) / 67)

#define MAX_COBRA 100

#define TOTAL_OPCOES 3

#define MAX_RANK 10

typedef enum{
    MENU,
    JOGAR,
    NOME_USUARIO,
    JOGANDO,
    GAME_OVER,
    RANKING
}EstadoJogo;

typedef struct {
    int sx, sy, sw, sh;
}Sprite;

typedef struct {
    int x, y;
}Posicao;

typedef enum {
    CIMA,
    BAIXO,
    ESQUERDA,
    DIREITA
}Direcao;

typedef struct {
    Posicao pos;
    Direcao direcao;
}Segmento;

typedef struct {
    Segmento* corpo;
    int tamanho;
    int capacidade;
    int crescer;
    Direcao direcao;
    float velocidade;
}Cobra;

typedef struct {
    char nome[16];
    int melhor_pontuacao;
}Jogador;

//variáveis;
Cobra cobra;
Cobra* c = &cobra;
int mapa[LINHAS][COLUNAS];
bool game_over = false;
bool rodando = true;
int TAM = 67;
Posicao maca;
int macas_comidas = 0;
int ultimo_aumento = 0;
int opcao_menu = 0;
const char* opcoes_menu[] = { "JOGAR","MELHOR PONTUACAO","FECHAR" };
int espessura = 3;
char nome_jogador[16] = "";
int tamanho_nome = 0;
Jogador rank[MAX_RANK];
int encontrado = 0;
int total;

void mover_cobra() {
    //move o corpo;
    for (int i = c->tamanho - 1; i > 0; i--) {
        c->corpo[i] = c->corpo[i - 1];
    }

    //move a cabeça;
    if (cobra.direcao == DIREITA) {
        c->corpo[0].pos.x++;
        c->corpo[0].direcao = cobra.direcao;
    }
    else if (cobra.direcao == ESQUERDA) {
        c->corpo[0].pos.x--;
        c->corpo[0].direcao = cobra.direcao;
    }
    else if (cobra.direcao == CIMA) {
        c->corpo[0].pos.y--;
        c->corpo[0].direcao = cobra.direcao;
    }
    else if (cobra.direcao == BAIXO) {
        c->corpo[0].pos.y++;
        c->corpo[0].direcao = cobra.direcao;
    }
}

void spwan_maca() {
    bool em_cima;
    do {
        em_cima = false;
        maca.x = rand() % COLUNAS;
        maca.y = rand() % LINHAS;
        for (int i = 0; i < c->tamanho; i++) {
            if (c->corpo[i].pos.x == maca.x && c->corpo[i].pos.y == maca.y) {
                em_cima = true;
                break;
            }
        }

    } while (em_cima);
}

void atualizar_jogo() {

    // colisão com corpo;
    for (int i = 1; i < c->tamanho; i++) {
        if (c->corpo[0].pos.x == c->corpo[i].pos.x && c->corpo[0].pos.y == c->corpo[i].pos.y) {
            game_over = true;
        }
    }

    // colisão com maçã;
    if (c->corpo[0].pos.x == maca.x && c->corpo[0].pos.y == maca.y) {
        cobra.crescer++;
        macas_comidas++;

        spwan_maca();
    }

    // colisão com parede;
    if (c->corpo[0].pos.x < 0 || c->corpo[0].pos.x >= COLUNAS ||
        c->corpo[0].pos.y < 0 || c->corpo[0].pos.y >= LINHAS) {
        game_over = true;
    }
}

void crescer_cobra() {
    if (cobra.crescer > 0 && c->tamanho < MAX_COBRA) {

        Segmento cauda = c->corpo[c->tamanho - 1];

        Segmento novo = cauda;

        if (cauda.direcao == DIREITA) novo.pos.x--;
        else if (cauda.direcao == ESQUERDA) novo.pos.x++;
        else if (cauda.direcao == CIMA) novo.pos.y++;
        else if (cauda.direcao == BAIXO) novo.pos.y--;

        c->corpo[c->tamanho] = novo;

        c->tamanho++;
        cobra.crescer--;
    
    }
}
void processar_input(ALLEGRO_EVENT event, EstadoJogo* estado) {
    if (event.type != ALLEGRO_EVENT_KEY_DOWN) return;

    // Menu;
    if (*estado == MENU) {

        if (event.keyboard.keycode == ALLEGRO_KEY_UP) {
            opcao_menu--;
            if (opcao_menu < 0) opcao_menu = TOTAL_OPCOES - 1;
        }

        else if (event.keyboard.keycode == ALLEGRO_KEY_DOWN) {
            opcao_menu++;
            if (opcao_menu >= TOTAL_OPCOES) opcao_menu = 0;
        }

        else if (event.keyboard.keycode == ALLEGRO_KEY_ENTER) {

            if (opcao_menu == 0) {
                *estado = NOME_USUARIO;
                tamanho_nome = 0;
                nome_jogador[0] = '\0';

            }

            else if (opcao_menu == 1) {
                *estado = RANKING;
            }

            else if (opcao_menu == 2) {
                exit(0);
            }
        }

        return;
    }
    //Tela para inserir o nome do usuario;
    if (*estado == NOME_USUARIO) {

        if (event.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && tamanho_nome > 0) {
            tamanho_nome--;
            nome_jogador[tamanho_nome] = '\0';
        }
        else if (event.keyboard.keycode == ALLEGRO_KEY_ENTER && tamanho_nome > 0) {

            *estado = JOGANDO;

            game_over = false;
            macas_comidas = 0;
            cobra.tamanho = 3;
            cobra.direcao = ESQUERDA;
            cobra.velocidade = 5.0;
            cobra.crescer = 0;

            c->corpo[0] = (Segmento){ {8, 8}, ESQUERDA };
            c->corpo[1] = (Segmento){ {9, 8}, ESQUERDA };
            c->corpo[2] = (Segmento){ {10, 8}, ESQUERDA };
        }
     
        return;
        }
    //Retorna do ranking para o menu;
    if (*estado == RANKING) {
        if (event.keyboard.keycode == ALLEGRO_KEY_ENTER) {
            *estado = MENU;
        }
        return;
    }

    // Game Over;
    if (*estado == GAME_OVER && event.keyboard.keycode == ALLEGRO_KEY_ENTER) {
        *estado = MENU;
        game_over = false;
        return;
    }

    // Jogando;
    if (*estado != JOGANDO) return;

    if (event.keyboard.keycode == ALLEGRO_KEY_UP && cobra.direcao != BAIXO)
        cobra.direcao = CIMA;

    else if (event.keyboard.keycode == ALLEGRO_KEY_DOWN && cobra.direcao != CIMA)
        cobra.direcao = BAIXO;

    else if (event.keyboard.keycode == ALLEGRO_KEY_LEFT && cobra.direcao != DIREITA)
        cobra.direcao = ESQUERDA;

    else if (event.keyboard.keycode == ALLEGRO_KEY_RIGHT && cobra.direcao != ESQUERDA)
        cobra.direcao = DIREITA;
}

void desenhar_texto_com_borda(ALLEGRO_FONT* fonte, ALLEGRO_COLOR cor_texto, 
    ALLEGRO_COLOR cor_borda, float x, float y, int alinhamento, const char* texto) {

    al_draw_text(fonte, cor_borda, x - espessura, y, alinhamento, texto);
    al_draw_text(fonte, cor_borda, x + espessura, y, alinhamento, texto);
    al_draw_text(fonte, cor_borda, x, y - espessura, alinhamento, texto);
    al_draw_text(fonte, cor_borda, x, y + espessura, alinhamento, texto);

    al_draw_text(fonte, cor_borda, x - espessura, y - espessura, alinhamento, texto);
    al_draw_text(fonte, cor_borda, x + espessura, y - espessura, alinhamento, texto);
    al_draw_text(fonte, cor_borda, x - espessura, y + espessura, alinhamento, texto);
    al_draw_text(fonte, cor_borda, x + espessura, y + espessura, alinhamento, texto);

    al_draw_text(fonte, cor_texto, x, y, alinhamento, texto);
}

void carregar_ranking (Jogador rank[]) {
    FILE* file = fopen("rank.dat", "rb");
    if (file == NULL) {

        // inicializa vazio
        for (int i = 0; i < MAX_RANK; i++) {
            strcpy(rank[i].nome, "---");
            rank[i].melhor_pontuacao = 0;
        }

        return;
    }

    fread(rank, sizeof(Jogador), MAX_RANK, file);

    fclose(file);
}

void salvar_ranking(Jogador rank[]) {

    FILE* file = fopen("rank.dat", "wb");

    if (file == NULL) {
        printf("Erro ao salvar ranking!\n");
        return;
    }

    fwrite(rank, sizeof(Jogador), MAX_RANK, file);

    fclose(file);
}

int busca_linear(Jogador rank[], char nome[]) {

    for (int i = 0; i < MAX_RANK; i++) {

        if (strcmp(rank[i].nome, nome) == 0) {
            return i;
        }
    }

    return -1;
}

void atualizar_ranking(Jogador rank[], char nome[], int pontuacao) {

    Jogador novo;

    int posicao = busca_linear(rank, nome);

    if (posicao != -1) {
        if (pontuacao > rank[posicao].melhor_pontuacao) {
            rank[posicao].melhor_pontuacao = pontuacao;
        }
    }
    else {
        strcpy(novo.nome, nome);
        novo.melhor_pontuacao = pontuacao;
        rank[MAX_RANK - 1] = novo;
    }

    //Selection Sort
    for (int i = 0; i < MAX_RANK - 1; i++) {
        for (int j = i + 1; j < MAX_RANK; j++) {
            if (rank[j].melhor_pontuacao > rank[i].melhor_pontuacao) {

                Jogador temp = rank[i];
                rank[i] = rank[j];
                rank[j] = temp;
            }
        }
    }
}

int main() {

    al_init();
    al_init_font_addon();
    al_init_image_addon();
    al_init_primitives_addon();
    al_install_keyboard();
    al_init_ttf_addon();

    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);
    ALLEGRO_DISPLAY* display = al_create_display(0, 0);
    al_set_window_position(display, 0, 0);

    ALLEGRO_EVENT_QUEUE* event_queue = al_create_event_queue();

    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_register_event_source(event_queue, al_get_display_event_source(display));

    ALLEGRO_BITMAP* sprite_cobra = al_load_bitmap("assets/cobra.png");
    ALLEGRO_BITMAP* sprite_fundo = al_load_bitmap("assets/fundo.png");
    ALLEGRO_BITMAP* sprite_maca = al_load_bitmap("assets/maca.png");
    ALLEGRO_BITMAP* sprite_curva = al_load_bitmap("assets/curva.png");
    ALLEGRO_BITMAP* sprite_fundo_game_over = al_load_bitmap("assets/fundo_game_over.png");
    ALLEGRO_BITMAP* sprite_menu = al_load_bitmap("assets/menu.png");
    ALLEGRO_BITMAP* tela_ranking = al_load_bitmap("assets/tela_ranking.png");
    ALLEGRO_BITMAP* tela_usuario = al_load_bitmap("assets/tela_usuario.png");

    if (!sprite_cobra || !sprite_fundo || !sprite_maca || !sprite_curva || !sprite_menu || !tela_ranking || !tela_usuario) {
        printf("Erro ao carregar imagem!\n");
        return -1;
    }

    c->tamanho = 3;

    c->corpo = (Segmento*)malloc(MAX_COBRA * sizeof(Segmento));
    if (!c->corpo) return -1;

    srand(time(NULL));

    c->corpo[0] = (Segmento){ {8, 8}, ESQUERDA };
    c->corpo[1] = (Segmento){ {9, 8}, ESQUERDA };
    c->corpo[2] = (Segmento){ {10, 8}, ESQUERDA };

    cobra.capacidade = MAX_COBRA;
    cobra.direcao = ESQUERDA;
    cobra.crescer = 0;
    cobra.velocidade = 5.0;

    Sprite cabeca_direita = { 988, 596, 50, 50 };
    Sprite cabeca_esquerda = { 796, 435, 50, 50 };
    Sprite cabeca_cima = { 1164, 432, 50, 50 };
    Sprite cabeca_baixo = { 627, 619, 50, 50 };

    Sprite corpo_direita = { 891, 596, 50, 50 };
    Sprite corpo_esquerda = { 888, 435, 50, 50 };
    Sprite corpo_cima = { 1164, 524, 50, 50 };
    Sprite corpo_baixo = { 627, 522, 50, 50 };

    Sprite cauda_direita = { 788, 596, 50, 50 };
    Sprite cauda_esquerda = { 996, 435, 50, 50 };
    Sprite cauda_cima = { 1164, 632, 50, 50 };
    Sprite cauda_baixo = { 627, 419, 50, 50 };

    Sprite curva1 = { 904, 484, 50, 50 };
    Sprite curva2 = { 966, 484, 50, 50 };
    Sprite curva3 = { 904, 546, 50, 50 };
    Sprite curva4 = { 966, 546, 50, 50 };

    spwan_maca();
    
    //Fontes;
    ALLEGRO_FONT* fonte = al_load_ttf_font("assets/04B_30_.ttf", 38, 0);
    ALLEGRO_FONT* fonte_maior = al_load_ttf_font("assets/04B_30_.ttf", 50, 0);
    ALLEGRO_FONT* fonte_usuario = al_load_ttf_font("assets/04B_30_.ttf", 27, 0);
    ALLEGRO_COLOR cor;

    if (!fonte || !fonte_maior || !fonte_usuario) {
        printf("Erro ao carregar fonte!\n");
        return -1;
    }

    //velocidade base da cobra;
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / cobra.velocidade);
    al_start_timer(timer);
    al_register_event_source(event_queue, al_get_timer_event_source(timer));

    EstadoJogo estado = MENU;

    carregar_ranking(rank);

    while (rodando) {
        ALLEGRO_EVENT event;
        al_wait_for_event(event_queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            break;
        }
        else if (event.type == ALLEGRO_EVENT_KEY_CHAR && estado == NOME_USUARIO) {

            if (tamanho_nome < 15 && event.keyboard.unichar >= 32 && event.keyboard.unichar <= 126) {
                nome_jogador[tamanho_nome++] = event.keyboard.unichar;
                nome_jogador[tamanho_nome] = '\0';
            }
        }
        else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {

            processar_input(event, &estado);
        }
        if (event.type == ALLEGRO_EVENT_TIMER) {

            if (estado == JOGANDO && !game_over) {

                mover_cobra();
                atualizar_jogo();
                crescer_cobra();

                if (macas_comidas % 5 == 0 && macas_comidas != 0 && macas_comidas != ultimo_aumento && cobra.velocidade < 10.0) {
                    cobra.velocidade += 1.0;
                    ultimo_aumento = macas_comidas;

                    al_destroy_timer(timer);
                    timer = al_create_timer(1.0 / cobra.velocidade);
                    al_register_event_source(event_queue, al_get_timer_event_source(timer));
                    al_start_timer(timer);
                }
            }

            if (game_over && estado == JOGANDO) {
                
                atualizar_ranking(rank, nome_jogador, macas_comidas);

                salvar_ranking(rank);
                
                estado = GAME_OVER;
            }

            al_clear_to_color(al_map_rgb(255, 255, 255));

            if (estado == MENU) {

                al_draw_bitmap(sprite_menu, 0, 0, 0);

                for (int i = 0; i < TOTAL_OPCOES; i++) {

                    if (i == opcao_menu)
                        cor = al_map_rgb(137, 201, 58); 
                    else
                        cor = al_map_rgb(255, 255, 255);

                    ALLEGRO_COLOR cor_borda = al_map_rgb(0, 0, 0);

                    desenhar_texto_com_borda(fonte_maior, cor, cor_borda, 960, 660 + i * 90, ALLEGRO_ALIGN_CENTER, opcoes_menu[i]);
                }
            }

            else if (estado == RANKING) {
                al_draw_bitmap(tela_ranking, 0, 0, 0);

                ALLEGRO_COLOR cor = al_map_rgb(255, 255, 255);
                ALLEGRO_COLOR cor_borda = al_map_rgb(0, 0, 0);
                
                for (int i = 0; i < MAX_RANK; i++) {

                    char texto[50];

                    sprintf(texto, "%s - %d", rank[i].nome, rank[i].melhor_pontuacao);

                    desenhar_texto_com_borda(fonte, cor, cor_borda, 650, 240 + i * 67, 0, texto);
                }

                desenhar_texto_com_borda(fonte, cor, cor_borda, 960, 1030, ALLEGRO_ALIGN_CENTER, "Pressione ENTER para voltar");
            }

            else if (estado == NOME_USUARIO) {

                al_draw_bitmap(tela_usuario, 0, 0, 0);

                ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);
                ALLEGRO_COLOR borda = al_map_rgb(0, 0, 0);

                desenhar_texto_com_borda(fonte_maior, branco, borda, 960, 450,
                    ALLEGRO_ALIGN_CENTER, nome_jogador);

                desenhar_texto_com_borda(fonte_usuario, branco, borda, 960, 600,
                    ALLEGRO_ALIGN_CENTER, "Pressione ENTER para continuar");
            }

            else if (estado == JOGANDO) {
                // fundo
                al_draw_bitmap_region(sprite_fundo, 0, 0, 1920, 1080, 0, 0, 0);

                al_draw_scaled_bitmap(sprite_maca, 940, 517, 40, 47, 20, 20, 70, 77, 0);

                char texto[20];
                snprintf(texto, sizeof(texto), "x %d", macas_comidas);
                ALLEGRO_COLOR cor_borda = al_map_rgb(0, 0, 0);
                cor = al_map_rgb(255, 255, 255);
                espessura = 2;
                desenhar_texto_com_borda(fonte_maior, cor, cor_borda, 110, 37, 0, texto);

                // maçã
                int px_maca = OFFSET_X + maca.x * TAM;
                int py_maca = OFFSET_Y + maca.y * TAM;

                al_draw_scaled_bitmap(sprite_maca, 940, 517, 40, 46, px_maca, py_maca, TAM, TAM, 0);

                // cobra
                for (int i = 0; i < c->tamanho; i++) {
                    ALLEGRO_BITMAP* sprite_atual = sprite_cobra;
                    int px = OFFSET_X + c->corpo[i].pos.x * TAM;
                    int py = OFFSET_Y + c->corpo[i].pos.y * TAM;

                    Sprite parte = corpo_direita;

                    if (i == 0) {
                        if (cobra.direcao == DIREITA) parte = cabeca_direita;
                        else if (cobra.direcao == ESQUERDA) {
                            parte = cabeca_direita;
                            float escalaX = (float)TAM / parte.sw;
                            float escalaY = (float)TAM / parte.sh;
                            float escala = (escalaX < escalaY) ? escalaX : escalaY;

                            float largura = parte.sw * escala;
                            float altura = parte.sh * escala;

                            float offset_x = (TAM - largura) / 2;
                            float offset_y = (TAM - altura) / 2;

                            al_draw_scaled_bitmap(sprite_atual, parte.sx, parte.sy, parte.sw, parte.sh, px + offset_x, py + offset_y, largura, altura, ALLEGRO_FLIP_HORIZONTAL);
                            continue;
                        }
                        else if (cobra.direcao == CIMA) parte = cabeca_cima;
                        else parte = cabeca_baixo;
                    }
                    else if (i == c->tamanho - 1) {

                        Direcao d = c->corpo[i - 1].direcao;

                        if (d == DIREITA) parte = cauda_direita;
                        else if (d == ESQUERDA) parte = cauda_esquerda;
                        else if (d == CIMA) parte = cauda_cima;
                        else if (d == BAIXO) parte = cauda_baixo;
                    }
                    else {
                        Posicao atual = c->corpo[i].pos;
                        Posicao anterior = c->corpo[i - 1].pos;
                        Posicao proximo = c->corpo[i + 1].pos;

                        if ((anterior.x != proximo.x) && (anterior.y != proximo.y)) {


                            if ((anterior.x < atual.x && proximo.y < atual.y) ||
                                (proximo.x < atual.x && anterior.y < atual.y)) {
                                parte = curva4;
                                sprite_atual = sprite_curva;
                            }
                            else if ((anterior.x > atual.x && proximo.y < atual.y) ||
                                (proximo.x > atual.x && anterior.y < atual.y)) {
                                parte = curva3;
                                sprite_atual = sprite_curva;
                            }
                            else if ((anterior.x < atual.x && proximo.y > atual.y) ||
                                (proximo.x < atual.x && anterior.y > atual.y)) {
                                parte = curva2;
                                sprite_atual = sprite_curva;
                            }
                            else if ((anterior.x > atual.x && proximo.y > atual.y) ||
                                (proximo.x > atual.x && anterior.y > atual.y)) {
                                parte = curva1;
                                sprite_atual = sprite_curva;
                            }
                        }


                        else {

                            if (atual.x < anterior.x) parte = corpo_esquerda;
                            else if (atual.x > anterior.x) parte = corpo_direita;
                            else if (atual.y < anterior.y) parte = corpo_cima;
                            else if (atual.y > anterior.y) parte = corpo_baixo;
                        }
                    }


                    float escalaX = (float)TAM / parte.sw;
                    float escalaY = (float)TAM / parte.sh;
                    float escala = (escalaX < escalaY) ? escalaX : escalaY;

                    float largura = parte.sw * escala;
                    float altura = parte.sh * escala;

                    float offset_x = (TAM - largura) / 2;
                    float offset_y = (TAM - altura) / 2;

                    al_draw_scaled_bitmap(sprite_atual, parte.sx, parte.sy, parte.sw, parte.sh, px + offset_x, py + offset_y, largura, altura, 0);
                }
            }
            else if (estado == GAME_OVER) {
                char mensagens[4][50] = { "GAME OVER", "Pressione", "ENTER", "para voltar ao menu!"};
                al_draw_scaled_bitmap(sprite_fundo_game_over, 0, 0, 1920, 1080, 0, 0, 1920, 1080, 0);
                ALLEGRO_COLOR cor_borda = al_map_rgb(0, 0, 0);
                cor = al_map_rgb(255, 255, 255);
                desenhar_texto_com_borda(fonte, cor, cor_borda, 960, 300, ALLEGRO_ALIGN_CENTER, mensagens[0]);
                desenhar_texto_com_borda(fonte, cor, cor_borda, 960, 600, ALLEGRO_ALIGN_CENTER, mensagens[1]);
                desenhar_texto_com_borda(fonte, cor, cor_borda, 960, 680, ALLEGRO_ALIGN_CENTER, mensagens[2]);
                desenhar_texto_com_borda(fonte, cor, cor_borda, 960, 760, ALLEGRO_ALIGN_CENTER, mensagens[3]);
                al_draw_scaled_bitmap(sprite_maca, 940, 517, 40, 47, 850, 433, 80, 87, 0);
                espessura = 2;
                char texto[50];
                strcpy(texto, "X ");
                char buffer[10];
                sprintf(buffer, "%d", macas_comidas);
                strcat(texto, buffer);
                desenhar_texto_com_borda(fonte_maior, cor, cor_borda, 1030, 460, ALLEGRO_ALIGN_CENTER, texto);
            }

            al_flip_display();
        }
    }
    free(c->corpo);

    al_destroy_bitmap(sprite_fundo);
    al_destroy_bitmap(sprite_cobra);
    al_destroy_display(display);
    al_destroy_event_queue(event_queue);

    return 0;
}