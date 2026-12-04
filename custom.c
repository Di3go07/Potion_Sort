#include "custom.h"

void linhaHorizontal(const char *esq, const char *meio, const char *dir, int tracos) {
    printf("  %s", esq);
    repetir(meio, tracos);
    printf("%s\n", dir);
}

void imprimirCentralizado(const char *texto, int largura) {
    int tamanho = 0;
    int esquerda, direita;

    while (texto[tamanho] != '\0')
        tamanho++;
    esquerda = (largura - tamanho) / 2;
    direita  = largura - tamanho - esquerda;
    repetir(" ", esquerda);
    printf("%s", texto);
    repetir(" ", direita);
}

void linhaDoQuadro(const char *rotulo, const char *valor) {
    printf("  " BOX2_V " " TEXTO_CIANO "%-3s" COR_RESET "- %-29s " BOX2_V "\n",
           rotulo, valor);
}

void linhaRanking(const char *nome, char nivel, int movimentos) {
	printf("  " BOX2_V " %-8.8s ", nome);
	switch(nivel){
		case 'F':
		case 'f':
			printf(" "TEXTO_VERDE"  %7c "COR_RESET" ", nivel);
			break;
		case 'M':
		case 'm':
            printf(" "TEXTO_AZUL"  %7c "COR_RESET" ", nivel);
			break;
		case 'D':
		case 'd':
            printf(" "TEXTO_VERMELHO"  %7c "COR_RESET" ", nivel);
			break;
	}
	printf(" %8d mov " BOX2_V " \n", movimentos);
}


void caixaVitoria(const char *mensagem, int movimentos) {
    int tamanho = 0;
    while (mensagem[tamanho] != '\0')
        tamanho++;

    char linha2[128];
    int len2 = snprintf(linha2, sizeof(linha2),
                        "Voce fez %d movimentos", movimentos);

    int len1 = tamanho + 2;
    int len2b = len2 + 2;
    int largura = (len1 > len2b) ? len1 : len2b;

    printf("  " BOX_ARRED_SE);
    repetir(BOX_H, largura);
    printf(BOX_ARRED_SD "\n");
    printf("  " BOX_V " %s", mensagem);
    repetir(" ", largura - len1);
    printf(" " BOX_V "\n");
    printf("  " BOX_V " %s", linha2);
    repetir(" ", largura - len2b);
    printf(" " BOX_V "\n");
    printf("  " BOX_ARRED_IE);
    repetir(BOX_H, largura);
    printf(BOX_ARRED_ID "\n");
}

void blocoTexto(char *mensagem, int n, int largura){
    for(int i = 0; i < n; i++){
	if(i % largura == 0 && mensagem[i] == ' ')
		continue;
        putchar(mensagem[i]);
        if((i + 1) % largura == 0){ //quebra a linha se chegou no limite de caracter
        	if(mensagem[i] != ' ' && mensagem[i+1] != ' ')
			printf("-"); //hifém para separar palavras quebradas
		printf("\n");
	}
    }
    if(n % largura != 0)
    	putchar('\n');
}
