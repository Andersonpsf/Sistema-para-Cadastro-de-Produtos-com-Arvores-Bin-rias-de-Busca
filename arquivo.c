#include <string.h>
#include <stdio.h>
#include <stdlib.h>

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
Funcao: limparBuffer
Descricao: Limpa caracteres residuais do buffer de entrada (stdin).
Parametros:
    Nenhum.
Retorna:
    Nenhum.
*/
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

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
Funcao: insereNo
Descricao: Insere um produto na ABB respeitando a ordenacao pelo codigo.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
    novo    ponteiro para o no a ser inserido.
Retorna:
    Ponteiro para a raiz da subarvore atualizada.
*/
No* insereNo(No* raiz, No* novo) {
    if (raiz == NULL) {
        return novo;
    }

    if (novo->codigo < raiz->codigo) {
        raiz->esquerda = insereNo(raiz->esquerda, novo);
    } else if (novo->codigo > raiz->codigo) {
        raiz->direita = insereNo(raiz->direita, novo);
    } else {
        printf("\n[ERRO] O codigo %d ja esta cadastrado no sistema!\n", novo->codigo);
        free(novo);
    }
    return raiz;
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
Funcao: cadastrarInfo
Descricao: Solicita e valida os dados do produto com o usuario e insere na arvore.
Parametros:
    raiz    ponteiro para a raiz da arvore.
Retorna:
    Ponteiro para a raiz da arvore atualizada.
*/
No* cadastrarInfo(No* raiz) {
    int codigo, qtd, garantia;
    float preco;
    char marca[50];
    char categoria[40];
    char descricao[50];
    No* novoNo;
    
    printf("\n--- Cadastro de Produto ---\n");
    printf("Codigo do produto (inteiro positivo): ");
    if (scanf("%d", &codigo) != 1 || codigo <= 0) {
        printf("[ERRO] Codigo invalido! Deve ser um numero inteiro positivo.\n");
        limparBuffer();
        return raiz;
    }

    if (busca(raiz, codigo) != NULL) {
        printf("[ERRO] O codigo %d ja esta cadastrado no sistema!\n", codigo);
        limparBuffer();
        return raiz;
    }
    
    limparBuffer();
    printf("Descricao do produto: ");
    fgets(descricao, sizeof(descricao), stdin);
    descricao[strcspn(descricao, "\n")] = 0;
    
    printf("Quantidade em estoque: ");
    if (scanf("%d", &qtd) != 1 || qtd < 0) {
        printf("[ERRO] Quantidade invalida! Nao pode ser negativa.\n");
        limparBuffer();
        return raiz;
    }
    
    printf("Preco do produto (R$): ");
    if (scanf("%f", &preco) != 1 || preco < 0) {
        printf("[ERRO] Preco invalido! Nao pode ser negativo.\n");
        limparBuffer();
        return raiz;
    }
    
    limparBuffer();
    printf("Marca do produto: ");
    fgets(marca, sizeof(marca), stdin);
    marca[strcspn(marca, "\n")] = 0;
    
    printf("Categoria do produto: ");
    fgets(categoria, sizeof(categoria), stdin);
    categoria[strcspn(categoria, "\n")] = 0;
    
    printf("Garantia do produto (meses): ");
    if (scanf("%d", &garantia) != 1 || garantia < 0) {
        printf("[ERRO] Garantia invalida! Nao pode ser negativa.\n");
        limparBuffer();
        return raiz;
    }
    
    novoNo = criaNo(codigo, descricao, qtd, preco, marca, categoria, garantia);
    printf("[OK] Produto cadastrado com sucesso!\n");
    return insereNo(raiz, novoNo);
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
        /* Caso 1: No sem filhos (folha) */
        if (raiz->esquerda == NULL && raiz->direita == NULL) {
            free(raiz);
            return NULL;
        }
        /* Caso 2: No com apenas um filho */
        else if (raiz->esquerda == NULL) {
            temp = raiz->direita;
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        /* Caso 3: No com dois filhos */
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
        printf("| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d | Gar: %d m |\n",
               raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade, raiz->garantia_meses);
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
        printf("| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d | Gar: %d m |\n",
               raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade, raiz->garantia_meses);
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
        printf("| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d | Gar: %d m |\n",
               raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade, raiz->garantia_meses);
    }
}

/*
Funcao: estoqueCritico
Descricao: Lista em ordem crescente produtos cuja quantidade seja inferior ao valor informado.
Parametros:
    raiz           ponteiro para a raiz da subarvore.
    quant          valor limite informado pelo usuario.
    encontrados    ponteiro para contabilizar quantos itens foram encontrados.
Retorna:
    Nenhum.
*/
void estoqueCritico(No* raiz, int quant, int *encontrados) {
    if (raiz != NULL) {
        estoqueCritico(raiz->esquerda, quant, encontrados);
        if (raiz->quantidade < quant) {
            printf("| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d |\n",
                   raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade);
            (*encontrados)++;
        }
        estoqueCritico(raiz->direita, quant, encontrados);
    }
}

/*
Funcao: faixaPreco
Descricao: Lista em ordem crescente produtos cujo preco esteja dentro do intervalo [min, max].
Parametros:
    raiz           ponteiro para a raiz da subarvore.
    min            valor minimo do intervalo.
    max            valor maximo do intervalo.
    encontrados    ponteiro para contabilizar quantos itens foram encontrados.
Retorna:
    Nenhum.
*/
void faixaPreco(No* raiz, float min, float max, int *encontrados) {
    if (raiz != NULL) {
        faixaPreco(raiz->esquerda, min, max, encontrados);
        if (raiz->preco >= min && raiz->preco <= max) {
            printf("| %-6d | %-25s | %-12s | R$ %-8.2f | Qtd: %-4d |\n",
                   raiz->codigo, raiz->descricao, raiz->marca, raiz->preco, raiz->quantidade);
            (*encontrados)++;
        }
        faixaPreco(raiz->direita, min, max, encontrados);
    }
}

/*
Funcao: verificaBalanceamentoPassoAPasso
Descricao: Percorre a arvore em pos-ordem calculando a altura de cada no (em nos)
e exibindo seu fator de balanceamento (hEsq - hDir) de forma tabular.
Parametros:
    raiz           ponteiro para a raiz da subarvore.
    balanceada     ponteiro para flag (1 se toda a arvore estiver balanceada, 0 caso contrario).
Retorna:
    A altura da subarvore atual (em nos, onde arvore vazia = 0).
*/
int verificaBalanceamentoPassoAPasso(No* raiz, int *balanceada) {
    int alturaEsq, alturaDir, fb;

    if (raiz == NULL) {
        return 0;
    }

    alturaEsq = verificaBalanceamentoPassoAPasso(raiz->esquerda, balanceada);
    alturaDir = verificaBalanceamentoPassoAPasso(raiz->direita, balanceada);

    fb = alturaEsq - alturaDir;

    if (abs(fb) > 1) {
        *balanceada = 0;
    }

    printf("| Cod: %-5d | %-18s | hEsq: %-2d | hDir: %-2d | FB: %+2d | %s |\n",
           raiz->codigo,
           raiz->descricao,
           alturaEsq,
           alturaDir,
           fb,
           (abs(fb) <= 1 ? "OK" : "DESBALANCEADO"));

    return 1 + (alturaEsq > alturaDir ? alturaEsq : alturaDir);
}

/*
Funcao: exibirBalanceamento
Descricao: Exibe o diagnostico passo-a-passo de cada no e o resultado final da arvore.
Parametros:
    raiz    ponteiro para a raiz da arvore.
Retorna:
    Nenhum.
*/
void exibirBalanceamento(No* raiz) {
    int balanceada = 1;
    int alturaTotalNos;

    if (raiz == NULL) {
        printf("\nArvore vazia.\n");
        return;
    }

    printf("\n--- Analise de Balanceamento (Folhas -> Raiz) ---\n");
    printf("Formula: FB = hEsq - hDir (Valido: -1, 0, +1)\n\n");

    alturaTotalNos = verificaBalanceamentoPassoAPasso(raiz, &balanceada);

    printf("\n--- Resultado Final ---\n");
    /* Subtrai 1 para exibir a altura em numero de arestas (padrao da disciplina) */
    printf("Altura total da arvore: %d\n", alturaTotalNos - 1);
    if (balanceada) {
        printf("Status: A arvore ESTA balanceada!\n");
    } else {
        printf("Status: A arvore NAO esta balanceada!\n");
    }
}

/*
Funcao: liberarArvore
Descricao: Libera toda a memoria alocada dinamicamente para os nos da arvore em pos-ordem.
Parametros:
    raiz    ponteiro para a raiz da subarvore.
Retorna:
    Nenhum.
*/
void liberarArvore(No* raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esquerda);
        liberarArvore(raiz->direita);
        free(raiz);
    }
}

/*
Funcao: menu
Descricao: Mostra as opcoes do menu e retorna a opcao escolhida pelo usuario.
Parametros:
    Nenhum.
Retorna:
    Opcao escolhida (inteiro) ou -1 caso a entrada seja invalida.
*/
int menu() {
    int opcao;
    printf("\n==============================================\n");
    printf("   TECHBYTE INFORMATICA - CONTROLE DE ESTOQUE\n");
    printf("==============================================\n");
    printf("1 - Cadastrar Produto\n");
    printf("2 - Buscar Produto por Codigo\n");
    printf("3 - Remover Produto por Codigo\n");
    printf("4 - Buscar Produto de Menor Codigo\n");
    printf("5 - Exibicao de Produtos em Faixa de Preco\n");
    printf("6 - Exibicao de Produtos em Estoque Critico\n");
    printf("7 - Exibir Produtos (Em-Ordem, Pre-Ordem e Pos-Ordem)\n");
    printf("8 - Verificar se a Arvore esta Balanceada\n");
    printf("0 - Sair do programa\n");
    printf("----------------------------------------------\n");
    printf("Insira uma das opcoes acima: ");
    
    if (scanf("%d", &opcao) != 1) {
        limparBuffer();
        return -1;
    }
    return opcao;
}

/*
Funcao: exibirProdutoOuMensagem
Descricao: Verifica se o produto foi encontrado, se sim exibe os dados completos,
caso contrario mostra uma mensagem de aviso.
Parametros:
    raiz        ponteiro para o no encontrado.
    mensagem    mensagem caso o produto nao seja encontrado ou a arvore esteja vazia.
Retorna:
    Nenhum.
*/
void exibirProdutoOuMensagem(No* raiz, char mensagem[]) {
    if (raiz != NULL) {
        printf("\n--- Produto Encontrado ---\n");
        printf("Codigo: %d\n", raiz->codigo);
        printf("Descricao: %s\n", raiz->descricao);
        printf("Marca: %s\n", raiz->marca);
        printf("Categoria: %s\n", raiz->categoria);
        printf("Preco: R$ %.2f\n", raiz->preco);
        printf("Quantidade: %d unid.\n", raiz->quantidade);
        printf("Garantia: %d meses\n", raiz->garantia_meses);
    } else {
        printf("\n%s\n", mensagem);
    }
}

int main() {
    No* raiz = NULL;
    No* pesquisado = NULL;
    int opcao, codigo, quant, encontrados;
    float min, max;

    raiz = insereNo(raiz, criaNo(50, "Notebook i7", 4, 4500.00, "Dell", "Computadores", 12));
    raiz = insereNo(raiz, criaNo(30, "Teclado Mec", 3, 280.00, "Redragon", "Perifericos", 12));
    raiz = insereNo(raiz, criaNo(70, "Monitor 27\"", 8, 1200.00, "LG", "Monitores", 24));
    raiz = insereNo(raiz, criaNo(20, "Mouse Gamer", 12, 150.00, "Logitech", "Perifericos", 12));
    raiz = insereNo(raiz, criaNo(40, "Webcam Full HD", 2, 320.00, "Logitech", "Acessorios", 12));
    raiz = insereNo(raiz, criaNo(60, "Headset 7.1", 15, 450.00, "HyperX", "Audio", 24));
    raiz = insereNo(raiz, criaNo(80, "SSD NVMe 1TB", 6, 580.00, "Kingston", "Armazenamento", 36));
    
    do {
        system("cls");
        opcao = menu();
        switch (opcao) {
            case 1:
                raiz = cadastrarInfo(raiz);
                break;
                
            case 2:
                printf("\nCodigo do Produto para ser pesquisado: ");
                if (scanf("%d", &codigo) != 1) {
                    printf("\n[ERRO] Codigo invalido!\n");
                    limparBuffer();
                    break;
                }
                pesquisado = busca(raiz, codigo);
                exibirProdutoOuMensagem(pesquisado, "Produto nao encontrado!!");
                break;
                
            case 3:
                if (raiz == NULL) {
                    printf("\nArvore vazia!!\n");
                    break;
                }
                printf("\nCodigo do produto a ser removido: ");
                if (scanf("%d", &codigo) != 1) {
                    printf("\n[ERRO] Codigo invalido!\n");
                    limparBuffer();
                    break;
                }
                if (busca(raiz, codigo) != NULL) {
                    raiz = removeNo(raiz, codigo);
                    printf("\n[OK] Produto removido com sucesso!\n");
                } else {
                    printf("\nProduto nao encontrado para remocao!!\n");
                }
                break;
                
            case 4: 
                pesquisado = menorValor(raiz);
                exibirProdutoOuMensagem(pesquisado, "Arvore vazia!!");
                break;
                
            case 5:
                if (raiz == NULL) {
                    printf("\nArvore vazia!!\n");
                    break;
                }
                printf("\nPreco minimo: ");
                if (scanf("%f", &min) != 1 || min < 0) {
                    printf("\n[ERRO] Preco minimo invalido!\n");
                    limparBuffer();
                    break;
                }
                printf("Preco maximo: ");
                if (scanf("%f", &max) != 1 || max < 0) {
                    printf("\n[ERRO] Preco maximo invalido!\n");
                    limparBuffer();
                    break;
                }
                if (min > max) {
                    printf("\n[ERRO] O preco minimo nao pode ser maior que o maximo!\n");
                } else {
                    encontrados = 0;
                    printf("\n--- Produtos na Faixa de Preco ---\n");
                    faixaPreco(raiz, min, max, &encontrados);
                    if (encontrados == 0) {
                        printf("Nenhum produto encontrado nesta faixa de preco.\n");
                    }
                }
                break;
                
            case 6:
                if (raiz == NULL) {
                    printf("\nArvore vazia!!\n");
                    break;
                }
                printf("\nProdutos cuja quantidade e inferior a: ");
                if (scanf("%d", &quant) != 1 || quant < 0) {
                    printf("\n[ERRO] Quantidade invalida!\n");
                    limparBuffer();
                    break;
                }
                encontrados = 0;
                printf("\n--- Produtos com Estoque Critico ---\n");
                estoqueCritico(raiz, quant, &encontrados);
                if (encontrados == 0) {
                    printf("Nenhum produto com estoque abaixo de %d unidades.\n", quant);
                }
                break;
                
            case 7:
                if (raiz == NULL) {
                    printf("\nArvore vazia!!\n");
                    break;
                }
                printf("\n--- Em-Ordem (Crescente) ---\n");
                emOrdem(raiz);
                printf("\n--- Pre-Ordem ---\n");
                preOrdem(raiz);
                printf("\n--- Pos-Ordem ---\n");
                posOrdem(raiz);
                break;
                
            case 8:
                exibirBalanceamento(raiz);
                break;
                
            case 0:
                liberarArvore(raiz);
                printf("\nMemoria liberada. Saindo do programa...\n");
                break;
                
            default:
                printf("\n[ERRO] Opcao Invalida!!\n");     
                break;
        }
        
        if (opcao != 0) {
            printf("\n");
            system("pause");
        }
    } while (opcao != 0);
    
    return 0;
}
