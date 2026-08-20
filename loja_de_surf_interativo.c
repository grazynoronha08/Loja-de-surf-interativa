#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/// LISTA DUPLAMENTE ENCADEADA – PRODUTOS A VENDA
typedef struct NO {
    int codigo;
    char tipo[20];
    char descricao[100];
    float preco;
    struct NO* prox;
    struct NO* ant;
} NO;

NO* inicio = NULL;
NO* fim = NULL;
int tam = 0;

void add(int codigo, char* tipo, char* descricao, float preco) {
    NO* novo = malloc(sizeof(NO));
    novo->codigo = codigo;
    strcpy(novo->tipo, tipo);
    strcpy(novo->descricao, descricao);
    novo->preco = preco;
    novo->prox = NULL;
    novo->ant = NULL;

    if (inicio == NULL) { //vazia
        inicio = novo;
        fim = novo;
    } else if (preco < inicio->preco) { //add inicio
        novo->prox = inicio;
        inicio->ant = novo;
        inicio = novo;
    } else {
        NO* aux = inicio;
        while (aux->prox != NULL && aux->prox->preco <= preco)
            aux = aux->prox;

        novo->prox = aux->prox;
        novo->ant = aux;

        if (aux->prox != NULL)
            aux->prox->ant = novo;
        else
            fim = novo;

        aux->prox = novo;
    }
    tam++;
}
NO* remover(int codigo){
    NO *lixo = inicio;
    while (lixo && lixo->codigo != codigo){
        lixo = lixo->prox;
    }
    if (!lixo) return NULL;
    
    if(inicio->codigo == codigo){ //remover do inicio
        lixo = inicio;
        inicio = inicio->prox;
        inicio->ant = NULL;
    } else if(fim->codigo == codigo){ //fim - aqui vc deve percorrer a lista até a penultima posição e remover o ultimo! 
        lixo = fim;
        fim = fim->ant;
        fim->prox = NULL;
    } else{ //meio - aqui vc deve percorrer a lista até a posição desejada e remover o no!
        lixo = inicio;
        while(lixo->codigo != codigo){
            lixo = lixo->prox;
        }
        lixo->ant->prox = lixo->prox;
        lixo->prox->ant = lixo->ant;
    }
    tam--;
    return lixo;
}

void imprimir() {
    printf("\n--- Lista de Pecas ---\n");
    NO* aux = inicio;
    for(int i=0; i<tam; i++){
        printf("\nPRODUTO A VENDA! Dados:\n");
        printf("Codigo: %d\n", aux->codigo);
        printf("Tipo: %s\n", aux->tipo);
        printf("Descricao: %s\n", aux->descricao);
        printf("Preco: %.2f\n", aux->preco);
        printf("==============================================\n");
        aux = aux->prox;
    }
    printf("Tamanho da lista: %d\n", tam);
}

/// LISTA SIMPLES DE CÓDIGOS (DENTRO DA CAIXA)
typedef struct NO_COD_PROD{
    int codigo;
    struct NO_COD_PROD* prox;
}NO_COD_PROD;

typedef struct LISTA_COD_PROD{
    NO_COD_PROD* inicio;
    NO_COD_PROD* fim;
    int tam;
}LISTA_COD_PROD;

LISTA_COD_PROD* constroi_lista(){
    LISTA_COD_PROD* lista = malloc(sizeof(LISTA_COD_PROD));
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tam = 0;
    return lista;
}

void add_lista_cod_prod(LISTA_COD_PROD* lista, int codigo){
    NO_COD_PROD* novo = malloc(sizeof(NO_COD_PROD));
    novo->codigo = codigo;
    novo->prox = NULL;
    if (lista->inicio == NULL){ //lista passada por parametro esta vazia 
        lista->inicio = novo;
        lista->fim = novo;
    } else{
        lista->fim->prox = novo;
        lista->fim = novo;
    }
    lista->tam++;
    
}

/// PILHA DE CAIXAS (ESTOQUE)

typedef struct CAIXA{
    int codigo_caixa;
    //dentro da caixa lista encadiada(não dupla)
    LISTA_COD_PROD* lista_cod_prod;
}CAIXA;

typedef struct NO_PILHA{
    CAIXA* caixa;
    struct NO_PILHA* prox;
}NO_PILHA;

typedef struct PILHA{
    NO_PILHA* topo;
    int tam;
}PILHA;

PILHA* constroi_pilha(){
    PILHA* p = malloc(sizeof(PILHA));
    p->topo = NULL;
    p->tam = 0;
    return p;
}


CAIXA* constroi_caixa(int codigo){
    CAIXA* caixa = malloc(sizeof(CAIXA));
    caixa->codigo_caixa = codigo;
    caixa->lista_cod_prod = constroi_lista();
    return caixa;
}

void add_pilha(PILHA* pilha, CAIXA* caixa){
    NO_PILHA* novo = malloc(sizeof(NO_PILHA));
    novo->caixa = caixa;
    novo->prox = NULL;
    //passo 2: onde este NO novo irá ser  colocado na pilha?
    if(pilha->topo == NULL){ //pilha vazia
        pilha->topo = novo;
    }else{ //pilha nao esta vazia
        // add no topo!
        novo->prox = pilha->topo;
        pilha->topo = novo;
    }
    pilha->tam++;
}

void remover_pilha(PILHA* pilha){  //remover do inicio
    if(pilha->tam > 0){
        NO_PILHA* lixo = pilha->topo;
        pilha->topo = pilha->topo->prox;
        free(lixo);
        pilha->tam--;
    }
}

void adicionar_estoque(PILHA* pilha, int codigo_prod, int limite, int cod_caixa) {
    if (!pilha->topo || pilha->topo->caixa->lista_cod_prod->tam == limite) {
        CAIXA* nova = constroi_caixa(cod_caixa);
        add_lista_cod_prod(nova->lista_cod_prod, codigo_prod);
        add_pilha(pilha, nova);
    } else {
        add_lista_cod_prod(pilha->topo->caixa->lista_cod_prod, codigo_prod);
    }
}
int remover_codigo_caixa(PILHA* pilha, int codigo) {
    if (pilha->topo == NULL) return 0;

    NO_COD_PROD* atual = pilha->topo->caixa->lista_cod_prod->inicio;
    NO_COD_PROD* ant = NULL;

    while (atual != NULL) {
        if (atual->codigo == codigo) {
            if (ant == NULL)
                pilha->topo->caixa->lista_cod_prod->inicio = atual->prox;
            else
                ant->prox = atual->prox;

            free(atual);
            pilha->topo->caixa->lista_cod_prod->tam--;
            return 1;
        }
        ant = atual;
        atual = atual->prox;
    }
    return 0;
}

void imprimir_estoque_categoria(PILHA* pilha, char* nome) { // colocar na ordem de preço
    printf("\n========== ESTOQUE DE %s ==========\n", nome);

    if (pilha->topo == NULL) {
        printf("Estoque vazio.\n");
        return;
    }

    NO_PILHA* aux_pilha = pilha->topo;
    int total_caixas = 0;

    while (aux_pilha != NULL) {
        total_caixas++;

        printf("\nCaixa %d\n", aux_pilha->caixa->codigo_caixa);
        printf("Quantidade de produtos: %d\n",
               aux_pilha->caixa->lista_cod_prod->tam);

        NO_COD_PROD* cod = aux_pilha->caixa->lista_cod_prod->inicio;

        while (cod != NULL) {
            NO* prod = inicio;

            while (prod != NULL && prod->codigo != cod->codigo) {
                prod = prod->prox;
            }

            if (prod != NULL) {
                printf("\nCodigo: %d", prod->codigo);
                printf("\nTipo: %s", prod->tipo);
                printf("\nDescricao: %s", prod->descricao);
                printf("\nPreco: R$ %.2f\n", prod->preco);
                printf("----------------------------------\n");
            }

            cod = cod->prox;
        }

        aux_pilha = aux_pilha->prox;
    }

    printf("\nTOTAL DE CAIXAS: %d\n", total_caixas);
}

void listar_por_intervalo_preco(float min, float max) {
    if (inicio == NULL) {
        printf("\nNenhum produto cadastrado.\n");
        return;
    }

    NO* aux = inicio;
    int encontrou = 0;

    printf("\n=== PRODUTOS ENTRE R$ %.2f E R$ %.2f ===\n", min, max);

    while (aux != NULL) {
        if (aux->preco >= min && aux->preco <= max) {
            printf("\nCodigo: %d", aux->codigo);
            printf("\nTipo: %s", aux->tipo);
            printf("\nDescricao: %s", aux->descricao);
            printf("\nPreco: R$ %.2f\n", aux->preco);
            printf("-------------------------------\n");
            encontrou = 1;
        }
        aux = aux->prox;
    }

    if (!encontrou) {
        printf("\nNenhum produto nesse intervalo de preco.\n");
    }
}

NO* comprar_produto(PILHA* pilha_categoria, int codigo_produto) {
    PILHA* pilha_aux = constroi_pilha();
    NO_PILHA* caixa_com_produto = NULL;
    while (pilha_categoria->topo != NULL) {
        CAIXA* caixa_atual = pilha_categoria->topo->caixa;
        if (remover_codigo_caixa(pilha_categoria, codigo_produto)) {
            caixa_com_produto = pilha_categoria->topo;
            break;
        } else {
            add_pilha(pilha_aux, pilha_categoria->topo->caixa);
            remover_pilha(pilha_categoria);
        }
    }
    if (caixa_com_produto == NULL) {
        printf("\nProduto nao encontrado no estoque.\n");
        return NULL;
    }

    if (pilha_aux->topo != NULL) {
        CAIXA* caixa_equilibrio = pilha_aux->topo->caixa;
        NO_COD_PROD* prod = caixa_equilibrio->lista_cod_prod->inicio;
        if (prod != NULL) {
            add_lista_cod_prod(
                caixa_com_produto->caixa->lista_cod_prod,
                prod->codigo
            );
            caixa_equilibrio->lista_cod_prod->inicio = prod->prox;
            free(prod);
            caixa_equilibrio->lista_cod_prod->tam--;
        }

        remover_pilha(pilha_aux);
        add_pilha(pilha_categoria, caixa_equilibrio);
    }
    while (pilha_aux->topo != NULL) {
        add_pilha(pilha_categoria, pilha_aux->topo->caixa);
        remover_pilha(pilha_aux);
    }
    NO* vendido = remover(codigo_produto);
    return vendido; 
}


/// FILA DE ENTREGA
typedef struct PEDIDO {
    NO produto;
    char nome_cliente[100];
    char cpf[15];
    char cep[10];
    char rua[100];
    int numero;
    char complemento[50];
    struct PEDIDO* prox;
} PEDIDO;


PEDIDO* inicio_fila = NULL;
PEDIDO* fim_fila = NULL;

void criar_pedido_entrega(NO produto) {
    PEDIDO* novo = malloc(sizeof(PEDIDO));
    novo->produto = produto;
    novo->prox = NULL;
    getchar(); // limpar buffer

    printf("Nome do cliente: ");
    fgets(novo->nome_cliente, 100, stdin);
    novo->nome_cliente[strcspn(novo->nome_cliente, "\n")] = '\0';

    printf("CPF (somente numeros): ");
    fgets(novo->cpf, 15, stdin);
    novo->cpf[strcspn(novo->cpf, "\n")] = '\0';

    printf("CEP (somente numeros): ");
    fgets(novo->cep, 10, stdin);
    novo->cep[strcspn(novo->cep, "\n")] = '\0';

    printf("Rua: ");
    fgets(novo->rua, 100, stdin);
    novo->rua[strcspn(novo->rua, "\n")] = '\0';

    printf("Numero: ");
    scanf("%d", &novo->numero);
    getchar();

    printf("Complemento: ");
    fgets(novo->complemento, 50, stdin);
    novo->complemento[strcspn(novo->complemento, "\n")] = '\0';
    // ENFILEIRAR
    if (inicio_fila == NULL) {
        inicio_fila = fim_fila = novo;
    } else {
        fim_fila->prox = novo;
        fim_fila = novo;
    }
    printf("\nPedido adicionado à fila de entrega!\n");
}

void entregar_pedido() {
    if (inicio_fila == NULL) {
        printf("\nNenhum pedido para entrega.\n");
        return;
    }

    PEDIDO* lixo = inicio_fila;
    inicio_fila = inicio_fila->prox;

    if (inicio_fila == NULL)
        fim_fila = NULL;

    printf("\nProduto saindo para entrega...\n");
    printf("=== DADOS DO PRODUTO ===\n");
    printf("Codigo: %d\n", lixo->produto.codigo);
    printf("Tipo: %s\n", lixo->produto.tipo);
    printf("Descricao: %s\n", lixo->produto.descricao);
    printf("Preco: R$ %.2f\n", lixo->produto.preco);

    printf("\n=== DADOS DO CLIENTE ===\n");
    printf("Nome: %s\n", lixo->nome_cliente);
    printf("CPF: %s\n", lixo->cpf);
    printf("CEP: %s\n", lixo->cep);
    printf("Rua: %s, %d\n", lixo->rua, lixo->numero);
    printf("Complemento: %s\n", lixo->complemento);

    free(lixo);
}


int main() {
    int op;
    int codigo;
    char tipo[20];
    char descricao[100];
    float preco;
    int cod_caixa;
    int op_est; // operador estoque  
    int op_est_ca; // operador estoque categoria 
    int min, max;
    PILHA* p_leash = constroi_pilha();
    PILHA* p_parafina = constroi_pilha();
    PILHA* p_quilha = constroi_pilha();
    PILHA* p_deck = constroi_pilha();

    LISTA_COD_PROD* lista_parafina = NULL;
    LISTA_COD_PROD* lista_leash = NULL;
    LISTA_COD_PROD* lista_quilha = NULL;

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Adicionar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Comprar produto\n");
        printf("4 - Enviar pedido\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);

        switch (op) {

        case 1:
            printf("Codigo: ");
            scanf("%d", &codigo);
            getchar();

            printf("Tipo: ");
            fgets(tipo, 20, stdin);
            tipo[strcspn(tipo, "\n")] = '\0';

            printf("Descricao: ");
            fgets(descricao, 100, stdin);
            descricao[strcspn(descricao, "\n")] = '\0';

            printf("Preco: ");
            scanf("%f", &preco);

            if (strcmp(tipo, "Leash") == 0 || strcmp(tipo, "leash") == 0 || strcmp(tipo, "Quilha") == 0 || strcmp(tipo, "quilha") == 0 || strcmp(tipo, "Deck") == 0 || strcmp(tipo, "deck") == 0 || strcmp(tipo, "Parafina") == 0 || strcmp(tipo, "parafina") == 0){
                add(codigo, tipo, descricao, preco);
                // ===== LEASH (limite 25) =====
                if (strcmp(tipo, "Leash") == 0 || strcmp(tipo, "leash") == 0) {
    
                    if (p_leash->topo == NULL || p_leash->topo->caixa->lista_cod_prod->tam == 25) {
                        lista_leash = constroi_lista();
                        add_lista_cod_prod(lista_leash, codigo);
    
                        printf("Codigo da Caixa: ");
                        scanf("%d", &cod_caixa);
    
                        CAIXA* caixa = constroi_caixa(cod_caixa);
                        caixa->lista_cod_prod = lista_leash;
                        add_pilha(p_leash, caixa);
                    } else {
                        add_lista_cod_prod(p_leash->topo->caixa->lista_cod_prod, codigo);
                    }
    
                // ===== QUILHA (limite 10) =====
                } else if (strcmp(tipo, "Quilha") == 0 || strcmp(tipo, "quilha") == 0) {
    
                    if (p_quilha->topo == NULL || p_quilha->topo->caixa->lista_cod_prod->tam == 10) {
                        lista_quilha = constroi_lista();
                        add_lista_cod_prod(lista_quilha, codigo);
    
                        printf("Codigo da Caixa: ");
                        scanf("%d", &cod_caixa);
    
                        CAIXA* caixa = constroi_caixa(cod_caixa);
                        caixa->lista_cod_prod = lista_quilha;
                        add_pilha(p_quilha, caixa);
                    } else {
                        add_lista_cod_prod(p_quilha->topo->caixa->lista_cod_prod, codigo);
                    }
    
                // ===== DECK (limite 5) =====
                } else if (strcmp(tipo, "Deck") == 0 || strcmp(tipo, "deck") == 0) {
    
                    if (p_deck->topo == NULL || p_deck->topo->caixa->lista_cod_prod->tam == 5) {
                        LISTA_COD_PROD* lista_deck = constroi_lista();
                        add_lista_cod_prod(lista_deck, codigo);
    
                        printf("Codigo da Caixa: ");
                        scanf("%d", &cod_caixa);
    
                        CAIXA* caixa = constroi_caixa(cod_caixa);
                        caixa->lista_cod_prod = lista_deck;
                        add_pilha(p_deck, caixa);
                    } else {
                        add_lista_cod_prod(p_deck->topo->caixa->lista_cod_prod, codigo);
                    }
    
                // ===== PARAFINA (limite 50) =====
                } else if (strcmp(tipo, "Parafina") == 0 || strcmp(tipo, "parafina") == 0) {
    
                    if (p_parafina->topo == NULL || p_parafina->topo->caixa->lista_cod_prod->tam == 50) {
                        lista_parafina = constroi_lista();
                        add_lista_cod_prod(lista_parafina, codigo);
    
                        printf("Codigo da Caixa: ");
                        scanf("%d", &cod_caixa);
    
                        CAIXA* caixa = constroi_caixa(cod_caixa);
                        caixa->lista_cod_prod = lista_parafina;
                        add_pilha(p_parafina, caixa);
                    } else {
                        add_lista_cod_prod(p_parafina->topo->caixa->lista_cod_prod, codigo);
                    }
    
                }
            } else{   
                printf("Tipo invalido!\n");
            }
            break;

        case 2:
            do{
                printf("\n=== CONSULTAR ESTOQUE ===\n");
                printf("1 - Por categoria\n");
                printf("2 - Por preco\n");
                printf("Opcao: ");
                scanf("%d", &op_est);
                getchar();
                if (op_est == 1){
                    printf("\n=== CONSULTAR ESTOQUE ===\n");
                    printf("1 - Parafina\n");
                    printf("2 - Leash\n");
                    printf("3 - Quilha\n");
                    printf("4 - Deck\n");
                    printf("5 - Todas\n");
                    printf("0 - Sair\n");
                    printf("Opcao: ");
                    scanf("%d", &op_est_ca);
                    
                    switch (op_est_ca) {
                    case 1:
                    imprimir_pilha(p_parafina, "PARAFINA");
                    break;
                    case 2:
                    imprimir_pilha(p_leash, "LEASH");
                    break;
                    case 3:
                    imprimir_pilha(p_quilha, "QUILHA");
                    break;
                    case 4:
                    imprimir_pilha(p_deck, "DECK");
                    break;
                    case 5:
                    imprimir_pilha(p_parafina, "PARAFINA");
                    imprimir_pilha(p_leash, "LEASH");
                    imprimir_pilha(p_quilha, "QUILHA");
                    imprimir_pilha(p_deck, "DECK");
                    break;
                    default:
                    printf("Opcao invalida!\n");
                    break;
                    }
                } else if (op_est == 2){
                    printf("Preco minimo: ");
                    scanf("%f", &min);
                    printf("Preco maximo: ");
                    scanf("%f", &max);
                     listar_por_intervalo_preco(min, max);
                    } else {
                        printf("Opcao invalida!\n");
                    }
            } while (op_est_ca != 0);

                
            break;
        case 3:
            printf("Codigo do produto: ");
            scanf("%d", &codigo);
            NO* pedido = NULL;
            NO* aux = inicio;
            while (aux && aux->codigo != codigo)
                aux = aux->prox;
            if (!aux) {
                printf("Produto nao encontrado.\n");
                break;
            }
            if (strcmp(aux->tipo, "Leash") == 0 || strcmp(aux->tipo, "leash") == 0)
                pedido = comprar_produto(p_leash, codigo);
            else if (strcmp(aux->tipo, "Parafina") == 0 || strcmp(aux->tipo, "parafina") == 0)
                pedido = comprar_produto(p_parafina, codigo);
            else if (strcmp(aux->tipo, "Quilha") == 0 || strcmp(aux->tipo, "quilha") == 0 )
                pedido = comprar_produto(p_quilha, codigo);
            else if (strcmp(aux->tipo, "Deck") == 0 || strcmp(aux->tipo, "deck") == 0) 
                pedido = comprar_produto(p_deck, codigo);

            if (pedido != NULL) {
                criar_pedido_entrega(*pedido);
                free(pedido);
            }

            break;

        case 4:
            entregar_pedido();
            break;

        case 0:
            printf("Saindo\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (op != 0);

    return 0;
}