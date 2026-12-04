#ifndef GAME_H
#define GAME_H

typedef struct {
	char nome[51];
	char nivel;
	int movimentos;
} Ranking;

typedef struct {
	char nome[51];
	char nivel;
	int movimentos;
	int** matriz;
} Jogo;

//menu() imprime o menu na tela e retorna a opção selecionada pelo usuário
char menu();

//instrucoes() imprime um texto apresentando o jogo e explicando seus comandos
void instrucoes();

//visualizarRanking() imprime a tabela de ranking em ordem decrescente, resgatando do arquivo binário com as informações
void visualizarRanking();

//novoJogo() prepara o jogo resgatando informações como as opções escolhidas e dados do jogador. Retorna para a main dos dados do jogo
Jogo novoJogo();

//jogada() controla o fluxo de jogadas. Recebe a matriz original e retorna uma matriz a cada mudança no jogo
int** jogada();

//salvarRanking recebe os dados e salva as informações no ranking. O arquivo é binário e organizado na ordem decrescente, maior pontuação primeiro.
void salvarRanking(Ranking r);

//salvarJogo() armazena as informações atuais em um arquivo. Retorna 0 caso o jogo tenha sido salvo, 1 se apresentar falhas
int salvarJogo(Jogo jogo);

//verificaVitoria() a cada jogada, recebe a matriz e verifica se é uma condição de vitória. Retorna 0 caso o jogador tenha ganho, 1 caso não.
int verificaVitoria(int** mtz, int n);

//carregarJogo() recebe um arquivo. Caso válido, recupera as informações para carregar o jogo que está em andamento. Caso inválido, pede outro nome de arquivo - 0 para sair.
Jogo carregaJogo();

//ajuda() carrega uma página com as instruções do jogo
void ajuda();

#endif
