#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


typedef struct No {
	int codigo; // Codigo de busca
	float preco;
	char descricao[50];
	int quantidade;
	
	char marca[50];
	char categoria[40];
	int garantia_meses;
	
	struct No *esquerda;
	struct No *direita; 
	} No;
	
/*
Funcao: criaNo
Descricao: Aloca dinamicamente um novo no e inicializa seus campos.
Parametros:
	codigo      identificador unico do produto.
    desc        texto descritivo do produto.
    qtd         quantidade em estoque.
    preco       preco unitario do produto.
    marca       fabricante do produto.
    cat         categoria do produto.
    garantia    garantia em meses.
Retorna:
    Ponteiro para o novo no alocado.
*/
No* criaNo(int codigo, char desc[], int qtd, float preco, char marca[], char cat[], int garantia) {
	No* novo = (No*)malloc(sizeof(No));
    if (novo == NULL) {
        printf("[ERRO] Memoria insuficiente!\n");
        exit(1);
    }
    novo->codigo = codigo;
    strcpy(novo->descricao, desc);
    novo->quantidade = qtd;
    novo->preco = preco;
    strcpy(novo->marca, marca);
    strcpy(novo->categoria, cat);
    novo->garantia_meses = garantia;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

	
/*
Funcao: insere
Descricao: Insere um produto na ABB respeitando a ordenacao pelo codigo.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
    novo    ponteiro para o no a ser inserido.
Retorna:
    Ponteiro para a raiz da subarvore atualizada.
*/
No* insere(No* raiz, No* novo) {
    if (raiz == NULL) {
        return novo;
    }

    if (novo->codigo < raiz->codigo) {
        raiz->esquerda = insere(raiz->esquerda, novo);
    } else if (novo->codigo > raiz->codigo) {
        raiz->direita = insere(raiz->direita, novo);
    } else {
        printf("\n[ERRO] O codigo %d ja esta cadastrado no sistema!\n", novo->codigo);
        free(novo);
    }
    return raiz;
}

/*
Funcao: cadastrarInfo
Descricao: O usuário insere as informações do produto, chama a função criar No
e insere na arvore.
Parametros:
	codigo      identificador unico do produto.
    desc        texto descritivo do produto.
    qtd         quantidade em estoque.
    preco       preco unitario do produto.
    marca       fabricante do produto.
    cat         categoria do produto.
    garantia    garantia em meses.
Retorna:
    Ponteiro para a raiz da subarvore atualizada..
*/

No* cadastrarInfo(No* raiz){
	int codigo, qtd, garantia;
	float preco;
	char marca[50];
	char categoria[40];
	char descricao[50];
	
	printf("Código do produto (unico): ");
	scanf("%d", &codigo);
	
	printf("Descricao do produto: ");
	scanf("%s", descricao);
	
	printf("Quantidade do produto: ");
	scanf("%d", &qtd);
	
	printf("Preco do produto: ");
	scanf("%f", &preco);
	
	printf("Marca do produto: ");
	scanf("%s", marca);
	
	printf("Categoria do produto: ");
	scanf("%s", categoria);
	
	printf("Garantia do produto: ");
	scanf("%d", &garantia);
	
	No* novoNo = criaNo(codigo, descricao, qtd, preco, marca, categoria, garantia);
	return insere(raiz, novoNo);
}	


/*
Funcao: busca
Descricao: Pesquisa um produto na ABB atraves da chave de codigo.
Parametros:
    raiz      ponteiro para a raiz da subarvore.
    codigo    chave de busca.
Retorna:
    Ponteiro para o no encontrado ou NULL se nao existir.
*/
No* busca(No* raiz, int codigo) {
    if (raiz == NULL || raiz->codigo == codigo) {
        return raiz;
    }
    if (codigo < raiz->codigo) {
        return busca(raiz->esquerda, codigo);
    }
    return busca(raiz->direita, codigo);
    
}


/*
Funcao: menorValor
Descricao: Encontra o no com menor codigo em uma subarvore.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
Retorna:
    Ponteiro para o no com menor valor.
*/
No* menorValor(No* raiz) {
    No* atual = raiz;
    while (atual != NULL && atual->esquerda != NULL) {
        atual = atual->esquerda;
    }
    return atual;
}


/*
Funcao: removeNo
Descricao: Remove um no da ABB tratando casos sem filhos, 1 filho ou 2 filhos.
Parametros:
    raiz      ponteiro para a raiz da subarvore.
    codigo    codigo do produto a ser removido.
Retorna:
    Ponteiro para a raiz da subarvore modificada.
*/
No* removeNo(No* raiz, int codigo) {
    No* temp;

    if (raiz == NULL) {
        return NULL;
    }

    if (codigo < raiz->codigo) {
        raiz->esquerda = removeNo(raiz->esquerda, codigo);
    } else if (codigo > raiz->codigo) {
        raiz->direita = removeNo(raiz->direita, codigo);
    } else {
        // Caso 1: No sem filhos (folha) 
        if (raiz->esquerda == NULL && raiz->direita == NULL) {
            free(raiz);
            return NULL;
        }
        // Caso 2: No com apenas um filho 
        else if (raiz->esquerda == NULL) {
            temp = raiz->direita;
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        // Caso 3: No com dois filhos
        temp = menorValor(raiz->direita);
        raiz->codigo = temp->codigo;
        strcpy(raiz->descricao, temp->descricao);
        raiz->quantidade = temp->quantidade;
        raiz->preco = temp->preco;
        strcpy(raiz->marca, temp->marca);
        strcpy(raiz->categoria, temp->categoria);
        raiz->garantia_meses = temp->garantia_meses;

        raiz->direita = removeNo(raiz->direita, temp->codigo);
    }
    return raiz;
}


/*
Funcao: emOrdem
Descricao: Percorre e exibe a arvore em ordem crescente pelo codigo.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
Retorna:
    Nenhum.
*/
void emOrdem(No* raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esquerda);
        printf("| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d |\n",
               raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade);
        emOrdem(raiz->direita);
    }
}


/*
Funcao: preOrdem
Descricao: Percorre e exibe os nos da arvore em pre-ordem.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
Retorna:
    Nenhum.
*/
void preOrdem(No* raiz) {
    if (raiz != NULL) {
        printf("[Cod: %d | %s] ", raiz->codigo, raiz->descricao);
        preOrdem(raiz->esquerda);
        preOrdem(raiz->direita);
    }
}


/*
Funcao: posOrdem
Descricao: Percorre e exibe os nos da arvore em pos-ordem.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
Retorna:
    Nenhum.
*/
void posOrdem(No* raiz) {
    if (raiz != NULL) {
        posOrdem(raiz->esquerda);
        posOrdem(raiz->direita);
        printf("[Cod: %d | %s] ", raiz->codigo, raiz->descricao);
    }
}
/*
Funcao: estoqueCritico
Descricao: Lista produtos cuja quantidade seja inferior ao valor informado pelo usuario
Parametros:
    raiz    ponteiro para a raiz da subarvore.
    quant   valor informado pelo usuario
Retorna:
    Nenhum.
*/
void estoqueCritico(No* raiz, int quant){

	if(raiz!=NULL){
		if(raiz->quantidade<quant){
			
			printf("\n| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d |\n",
               raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade);
		} 
			estoqueCritico(raiz->esquerda,quant);
        	estoqueCritico(raiz->direita, quant);	
		}
	}

/*Funcao: faixaPreco
Descricao: Listar produtos cujo preço esteja dentro de um intervalo (mínimo e máximo) fornecido pelo
usuário
Parametros:
    raiz    ponteiro para a raiz da subarvore.
    min   valor minimo do intervalo 
    max	  valor maximo do intervalo
Retorna:
    Nenhum.*/	

void faixaPreco(No* raiz, float min, float max){
	if(raiz!=NULL){
		if(raiz->preco>=min && raiz->preco<=max){
			printf("\n Prod: | %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d |\n",
               raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade);
		}
		faixaPreco(raiz->esquerda,min, max);
        faixaPreco(raiz->direita, min, max);
	} 
}

/*Funcao: menu
Descricao: Mostra as opcoes do menu e retorna a opcao escolhida pelo
usuário
Parametros:
    nenhum
Retorna:
    Opcao.*/	
int menu(){
	int opcao;
	printf("\n====== MENU ======\n");
	printf("\n1 - Criar No");
	printf("\n2 - Buscar Produto");
	printf("\n3 - Remove No");
	printf("\n4 - Buscar menor Valor");
	printf("\n5 - Exibicao de Produtos em Faixa de Preco ");
	printf("\n6 - Exibicao de Produtos em Estoque Critico ");
	printf("\n7 - Exibir produtos (preOrdem, emOrdem e posOrdem)");
	printf("\n0 - Sair do programa\n");
	printf("\nInsira uma das opcoes acima: ");
	scanf("%d", &opcao);
	return opcao;
	
}

/*Funcao: exibirProdutoOuMensagem
Descricao: Verifica se o produto foi encontrado, se sim exibe o produto, caso contrario
mostra uma mensagem (indica que a arvore está vazia ou que o produto não foi encontrado)
Parametros:
    raiz    ponteiro para a raiz da subarvore.
    mensagem  mensagem caso o produto não seja encontrado ou a arvore esteja vazia
Retorna:
    nenhum.*/
void exibirProdutoOuMensagem(No* raiz, char mensagem[]){
	if(raiz!=NULL){
		printf("\nProduto Encontrado!!\n");
		printf("\n Prod: | %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d |\n",
        raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade);
	} else{
		printf("\n%s\n", mensagem);
		}
}

int main(){
	No* raiz = NULL;
	No* pesquisado = NULL;
	int opcao, codigo, quant;
	float min, max;
	do{
		opcao = menu();
		switch(opcao){
			case 1:
				raiz = cadastrarInfo(raiz);
				break;
			case 2:
				printf("\nCodigo do Produto para ser pesquisado: ");
				scanf("%d", &codigo);
				pesquisado = busca(raiz, codigo);
				exibirProdutoOuMensagem(pesquisado, "Produto nao encontrado!!");
					
				break;
			case 3:
				printf("\nCodigo do produto a ser removido: ");
				scanf("%d", &codigo);
				raiz = removeNo(raiz, codigo);
				break;
			case 4: 
				pesquisado = menorValor(raiz);
				exibirProdutoOuMensagem(pesquisado, "Arvore vazia!!");
				break;
			case 5:
				printf("\nPreco minimo: ");
				scanf("%f", &min);
				printf("\nPreco maximo: ");
				scanf("%f", &max);
				if(min>max){
					printf("\nValores invalidos!!");
				} else{
					faixaPreco(raiz, min,max);
				}
				break;
			case 6:
				printf("\nProdutos cuja quantidade é inferior a: ");
				scanf("%d", &quant);
				estoqueCritico(raiz, quant);
				break;
			case 7:
				printf("\n Em ordem:\n");
				emOrdem(raiz);
				printf("\n Pre ordem:\n");
				preOrdem(raiz);
				printf("\n Pos ordem:\n");
				posOrdem(raiz);
				break;
			case 0:
				printf("\nSaindo do programa...");
				break;
			default:
				printf("\nOpcao Invalida!!\n"); 	
				break;
		}
	} while(opcao!=0);
	
	return 0;
}
