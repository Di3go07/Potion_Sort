#include "game.h"
#include "custom.h"
#include "matriz.c"
#include <string.h>

#define LARGURA 36

char menu(){
	char op;

	linhaHorizontal(BOX2_SE, BOX2_H, BOX2_SD, LARGURA);
	printf("  " BOX2_V TEXTO_AMARELO ESTILO_NEGRITO);
	imprimirCentralizado("MENU", LARGURA);
	printf(COR_RESET BOX2_V "\n");
	linhaHorizontal(BOX2_TE, BOX2_H, BOX2_TD, LARGURA);
	linhaDoQuadro("N", "Novo jogo");
	linhaDoQuadro("C", "Carregar jogo");
	linhaDoQuadro("R", "Visualizar ranking");
	linhaDoQuadro("S", "Salvar");
	linhaDoQuadro("A", "Ajuda");
	linhaDoQuadro("X", "Sair");
	linhaHorizontal(BOX2_IE, BOX2_H, BOX2_ID, LARGURA);
	printf("Escolha uma opção: ");
	if(scanf(" %c", &op) != 1)
		return 'x';

	return op;
}

void salvarRanking(Ranking r){
	FILE* fptr;

	fptr = fopen("./ranking.dat", "r+b");

	//verifica se existe ranking. Caso não, cria o primeiro valor
	if(!fptr){
		fptr = fopen("./ranking.dat", "wb");
		int n = fwrite(&r, sizeof(Ranking), 1, fptr);
        	if(!n){
	                error("Dados perdidos ao salvar.");
        	}
		fclose(fptr);
		return;
	}

	//buscando em qual indice do ranking o movimento está
	Ranking tmp;
    long offset = 0;
    long total  = 0;
    while (fread(&tmp, sizeof tmp, 1, fptr) == 1) {
        total++;
        if (tmp.movimentos <= r.movimentos)
            offset += sizeof(Ranking); //incrementa quantas posições estão acima no ranking
    }

	//le os jogos acima no ranking
	long bytes_cauda = (long)total * sizeof(Ranking) - offset;
    void *cauda = NULL;
    if (bytes_cauda > 0) {
        cauda = malloc((size_t)bytes_cauda);
        if (!cauda) {
			fclose(fptr);
			error("Memória.");
			return;
		}
        fseek(fptr, offset, SEEK_SET); //pula as posições 
        fread(cauda, 1, (size_t)bytes_cauda, fptr); //salva os jogos acima
    }

	//escreve o ranking novo e os demais
	fseek(fptr, offset, SEEK_SET);
    	if (fwrite(&r, sizeof r, 1, fptr) != 1) {
        	free(cauda);
			fclose(fptr);
			error("Dados perdidos.");
			return;
    	}
    	if (bytes_cauda > 0)
        	fwrite(cauda, 1, (size_t)bytes_cauda, fptr);

    	free(cauda);
	fclose(fptr);
}

Jogo novoJogo(){
	int nivel;
	char nome[51];
	Jogo jogo = {0};

	//NOME DO JOGADOR
	limparTela();
	limparBuffer();
	printf(ESTILO_NEGRITO "Insira seu nome: " COR_RESET);
	if(!fgets(nome, sizeof(nome), stdin))
		return jogo;
	nome[strcspn(nome, "\n")] = '\0';

	//SELEÇÃO DE DIFICULDADE
	do{
		limparTela();
		linhaHorizontal(BOX2_SE, BOX2_H, BOX2_SD, LARGURA);
        printf("  " BOX2_V TEXTO_AMARELO ESTILO_NEGRITO);
        imprimirCentralizado("Niveis", LARGURA);
        printf(COR_RESET BOX2_V "\n");
        linhaHorizontal(BOX2_TE, BOX2_H, BOX2_TD, LARGURA);
        linhaDoQuadro("1", "Facil");
        linhaDoQuadro("2", "Medio");
        linhaDoQuadro("3", "Dificil");
        linhaHorizontal(BOX2_IE, BOX2_H, BOX2_ID, LARGURA);

		printf("Escolha uma dificuldade: ");
		if(scanf(" %d", &nivel) != 1){
			if(feof(stdin))
				return jogo;
			limparBuffer();
			error("Escolha uma dificuldade válida.");
			continue;
		}
		if (nivel != 1 && nivel != 2 && nivel != 3){
			limparBuffer();
			error("Escolha uma dificuldade válida.");
		}
	}while (nivel != 1 && nivel != 2 && nivel != 3);

	int n; //numero de tubos no jogo
	char nivel_char; 
	switch(nivel){
		case 1:
			n = 5;
			nivel_char = 'F';
			break;
        case 2:
			n = 7;
			nivel_char = 'M';
            break;
        case 3:
			n = 9;
			nivel_char = 'D';
            break;
	}

	//PRÉ-SAVE DO JOGO
	strcpy(jogo.nome, nome);
	jogo.nivel = nivel_char;

	//TELA DE ÍNICIO
	limparBuffer();
        limparTela();
        printf(" " TEXTO_CIANO " Bem vindo, %s \n "COR_RESET" ", nome);
        mensagem("Tudo pronto para começar!");
	limparTela();

	//JOGO
    int** mtz = criarMatriz(n);
    if(mtz == NULL){
       	error("Erro ao alocar matriz.");
            return jogo;
    }

	mtz = preencherMatriz(mtz, n);
	jogo.matriz = mtz;

	int mov = 0;
	do{
		imprimeMatriz(mtz, n);
		mtz = editaMatriz(mtz, n);
		if(mtz == NULL)
			return jogo;
		mov++;
		jogo.movimentos = mov;
		jogo.matriz = mtz;
		limparTela();
	}while(!verificaVitoria(mtz, n));

	caixaVitoria("Parabens! Voce ajudou o Alquimista!", mov);

	//CONSTRUÇÃO DO RANKING
	Ranking r;
	strcpy(r.nome, nome);
	r.nivel = nivel_char;
	r.movimentos = mov;

	salvarRanking(r);

	return jogo;
}

int verificaVitoria(int** mtz, int n){
	int tubos_certos = 0;
	for(int i = 0; i < n; i++)
		if(mtz[0][i] == mtz[1][i] && mtz[1][i] == mtz[2][i] && mtz[2][i] == mtz[3][i])
			tubos_certos++;
	if(tubos_certos == n)
		return 1;
	return 0;
}

void visualizarRanking(){
	limparTela();

	FILE *fptr;
	fptr = fopen("./ranking.dat", "rb");

	if(!fptr){
		error("Nenhum ranking registrado.");
		return;
	}

	linhaHorizontal(BOX2_SE, BOX2_H, BOX2_SD, LARGURA);
    printf("  " BOX2_V TEXTO_AMARELO ESTILO_NEGRITO);
    imprimirCentralizado("RANKING", LARGURA);
    printf(COR_RESET BOX2_V "\n");
    linhaHorizontal(BOX2_TE, BOX2_H, BOX2_TD, LARGURA);

	Ranking r;
	while (fread(&r, sizeof(Ranking), 1, fptr) == 1) //imprime cada elemento do ranking no arquivo
		linhaRanking(r.nome, r.nivel, r.movimentos);

	linhaHorizontal(BOX2_IE, BOX2_H, BOX2_ID, LARGURA);

	fclose(fptr);
}

int salvarJogo(Jogo jogo){
	FILE *fptr;

	if(jogo.matriz == NULL){ //verifica se o jogador já iniciou algum jogo
		error("Sem um jogo salvo no cache."); 
		return 1;
	}

	// CRIA ARQUIVO DE SAVE NO DIRETÓRIO
	char filepath[35] = "./saves/";
	char file[25];
	limparBuffer();
	do{
		printf("Digite o nome do arquivo: ");
		if(!fgets(file, sizeof(file), stdin))
			return 1;
	}while(file[0] == '\n');
	file[strcspn(file, "\n")] = '\0';
	strcat(filepath, file);

	// CONFERE SE O ARQUIVO DE SAVE JÁ NÃO EXISTE
	fptr = fopen(filepath, "r");
	if(fptr){ //caso abra um arquivo, um novo com esse nome não pode ser criado
		error("Já existe um save nesse arquivo.");
		return 1;
	}

	// ARMAZENA AS INFORMAÇÕES
	fptr = fopen(filepath, "a"); //cria o arquivo e armazena as informações
	if(!fptr){
		error("Erro ao criar arquivo. Garanate que exista o diretório './saves'."); //validação do caminho
		return 1;
	}
	
	fprintf(fptr, "%s\n%c\n%d \n", jogo.nome, jogo.nivel, jogo.movimentos); //escreve as linhas
	
	int m;
	if(jogo.nivel == 'F')
		m = 5;
	else if(jogo.nivel == 'M')
		m = 7;
	else
		m = 9;
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < m; j++)
			fprintf(fptr, "%d ", jogo.matriz[i][j]); //escreve cada elemento da matriz
		fprintf(fptr, "\n"); //solta a cada linha
	}

	mensagem("Jogo salvo com sucesso.");
	fclose(fptr);
	return 0;
}

void ajuda(){
	limparTela();
	FILE *fptr;

	printf(ESTILO_NEGRITO);
	imprimirCentralizado("AJUDA", LARGURA * 3);
	printf(" " COR_RESET " \n\n");
	
	char filepath[] = "instrucoes.txt";
	fptr = fopen(filepath, "r");
    if(!fptr){
        error("Arquivo de instruções não foi encontrado.");
		return;
	}

	char c;
	char *caracts;
	int *qnt;
	int p = 0;
	while( (c=fgetc(fptr)) != EOF ){
		if(c == '\n')
			p++; //total de paragrafos
	}

	qnt = calloc(p, sizeof(int)); //lista de inteiros onde cada índice armazena a quantidade de caracters nos paragrafos

	rewind(fptr);

	int i = 0;
	while((c=fgetc(fptr)) != EOF ){
		if(c != '\n')
			qnt[i]++; //salva o numero de caracters por paragrafo
		else
			i++; //muda o paragrafo (proximo índice da lista)
	}

	rewind(fptr);

	for(int i = 0; i < p; i++){
		char *mensagem = malloc(qnt[i] * sizeof(char)); //string com o conteudo de cada parágrafo
		for(int j = 0; j < qnt[i]; j++)
			mensagem[j] = fgetc(fptr); //armazena cada caracter
		blocoTexto(mensagem, qnt[i], LARGURA * 3); //manda imprimir a mensagem
		free(mensagem);
		fgetc(fptr);
		printf("\n");
	}

	free(qnt);
}

Jogo carregaJogo(){
	//BUSCANDO ARQUIVO DO SAVE
	FILE *fptr;
	char filepath[35] = "./saves/";
	char file[25];
	Jogo jogo = {0};
	limparBuffer();

	do{	
		limparTela();
		printf(ESTILO_NEGRITO "Nome do arquivo: " COR_RESET);
		if(!fgets(file, sizeof(file), stdin))
			return jogo;
		file[strcspn(file, "\n")] = '\0';
		strcat(filepath, file);
		fptr = fopen(filepath, "r");
        if (!fptr){ //verifica se existe o jogo salvo
			strcpy(file, ""); //reseta os campos para não corromper o próximo envio
			strcpy(filepath, "./saves/"); 
            error("Arquivo não encontrado.");
		}
	}while(!fptr); //repete até receber um arquivo válido

	limparTela();

	//RESGATANDO INFORMAÇÕES DO JOGO
	//salva campo nome do jogador
	if (!fgets(jogo.nome, sizeof(jogo.nome), fptr)) {
        fclose(fptr);
        error("Erro ao ler nome do jogo.");
    }
    jogo.nome[strcspn(jogo.nome, "\n")] = '\0';

	//salva campo do nível
	if (fscanf(fptr, " %c", &jogo.nivel) != 1) {
        fclose(fptr);
        error("Erro ao ler nível.");
    }

	//salva campo da quantidade de movimentos
	if (fscanf(fptr, "%d", &jogo.movimentos) != 1) {
        fclose(fptr);
        error("Erro ao ler movimentos.");
    }

	//salva a matriz do jogo
	int LINHAS = 4;
	int COLUNAS;
	switch(jogo.nivel){ //le o nível do jogo para informar o número de colunas (tubos)
		case 'F':
			COLUNAS = 5;
			break;
		case 'M':
			COLUNAS = 7;
			break;
		default:
			COLUNAS = 9;
	}

	jogo.matriz = malloc(LINHAS * sizeof(int *));
    if (!jogo.matriz) { 
		fclose(fptr); 
		error("Sem memória."); 
	}
    for (int i = 0; i < LINHAS; i++) {
        jogo.matriz[i] = malloc(COLUNAS * sizeof(int));
        if (!jogo.matriz[i]) { fclose(fptr); error("Sem memória."); }
    }
	for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (fscanf(fptr, "%d", &jogo.matriz[i][j]) != 1) { //salva o valor da matriz
                fclose(fptr); //trata qualquer erro na leitura
                error("Erro ao ler a matriz.");
            }
        }
    }

	mensagem("Tudo pronto para começar.");
	limparTela();

	//INICIA O JOGO COM AS INFORMAÇÕES RESGATADAS
	do{
		imprimeMatriz(jogo.matriz, COLUNAS);
		int** mtz = editaMatriz(jogo.matriz, COLUNAS);
		if(mtz == NULL){
			fclose(fptr);
			return jogo;
		}
		jogo.matriz = mtz;
		jogo.movimentos++;
		limparTela();
	}while(!verificaVitoria(jogo.matriz, COLUNAS));
	caixaVitoria("Parabens! Voce ajudou o Alquimista!", jogo.movimentos);

	//CONSTRUÇÃO DO RANKING
	Ranking r;
	strcpy(r.nome, jogo.nome);
	r.nivel = jogo.nivel;
	r.movimentos = jogo.movimentos;

	salvarRanking(r);

	fclose(fptr);
	return jogo;
}