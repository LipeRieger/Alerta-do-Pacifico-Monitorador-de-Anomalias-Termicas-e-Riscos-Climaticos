#include <stdio.h> //Biblioteca padrao de entrada/saida e arquivos
#include <stdlib.h> //Biblioteca de alocacao dinamica, encerramento e numeros aleatorios
#include <string.h> //Inclui manipulacao de cadeias de caracteres
#include <time.h> //Inclui time() (usado para gerar uma semente variavel com o relogio)

typedef enum { //Cria um tipo enumerado para representar estados climaticos por nomes
    LA_NINA, //Constante 0: resfriamento anomalo das aguas
    NEUTRO, //Constante 1: condicao normal sem El Nino ou La Nina
    EL_NINO_MODERADO, //Constante 2: aquecimento moderado associado ao El Nino
    EL_NINO_FORTE //Constante 3: aquecimento forte associado ao El Nino
} FaseENSO; //Nome final do tipo enumerado definido pelo typedef

typedef struct { //Cria um tipo estruturado chamado BoiaOceanica para agrupar dados de uma boia
    char regiao[50]; //Vetor de caracteres (ate 49 letras + '\0') para o nome da regiao monitorada
    float tempAtual; //Temperatura superficial da agua do mar
    float mediaHistorica; //Temperatura media historica de referencia da regiao
    float anomalia; //Diferenca calculada entre a temperatura atual e a media historica
    FaseENSO fase; //Classificacao da condicao oceanica obtida a partir da anomalia
} BoiaOceanica; //Nome final da estrutura definida pelo typedef

void avaliarBoia(BoiaOceanica *b) { //Funcao sem retorno que recebe um ponteiro (passagem por referencia) da boia
    b->anomalia = b->tempAtual - b->mediaHistorica; //Calcula a anomalia e grava no campo anomalia da struct apontada por b

    if (b->anomalia <= -0.5) { //Verifica se a anomalia indica faixa La Nina (-0,5 C ou menor)
        b->fase = LA_NINA; //Define a fase da boia como LA_NINA
    } else if (b->anomalia < 0.5) { //Verifica se a anomalia indica faixa neutra (entre -0,5 C e 0,5 C)
        b->fase = NEUTRO; //Define a fase da boia como NEUTRO
    } else if (b->anomalia < 1.5) { //Verifica se a anomalia indica faixa El Nino moderado (entre 0,5 C e 1,5 C)
        b->fase = EL_NINO_MODERADO; //Define a fase da boia como EL_NINO_MODERADO
    } else { //Verifica se a anomalia indica faixa El Nino forte (1,5 C ou maior) 
        b->fase = EL_NINO_FORTE; //Define a fase da boia como EL_NINO_FORTE
    }
}

const char* nomeFase(FaseENSO fase) { //Funcao que converte um valor do enum FaseENSO em texto
    switch (fase) { //Seleciona o texto correspondente ao valor de fase
        case LA_NINA: return "La Nina"; //Retorna "La Nina" quando a fase e LA_NINA
        case NEUTRO: return "Neutro"; //Retorna "Neutro" quando a fase e NEUTRO
        case EL_NINO_MODERADO: return "El Nino Moderado"; //Retorna "El Nino Moderado" quando a fase e EL_NINO_MODERADO
        case EL_NINO_FORTE: return "El Nino Forte"; //Retorna "El Nino Forte" quando a fase e EL_NINO_FORTE
        default: return "Desconhecido"; //Retorno de seguranca caso receba um valor fora do enum
    }
}

void salvarRelatorio(BoiaOceanica *boias, int qtd) { //Funcao que grava o relatorio em arquivo texto
    FILE *arq = fopen("relatorio_elninho.txt", "w"); //Abre ou cria o arquivo relatorio_elninho.txt para escrita
    if (arq == NULL) { //Verifica se fopen falhou
        printf("Erro ao criar o arquivo de relatorio.\n"); //Exibe mensagem em caso de erro
        return; //Encerra a funcao salvarRelatorio antecipadamente
    }

    fprintf(arq, "=== RELATORIO DE MONITORAMENTO OCEANICO (EL NINO) ===\n\n"); //Escreve o cabecalho principal no arquivo
    for (int i = 0; i < qtd; i++) { //Percorre todas as regioes escolhidas no vetor, de 0 ate qtd - 1
        fprintf(arq, "Regiao: %s\n", boias[i].regiao); //Grava o nome da regiao i
        fprintf(arq, "Temp. Atual: %.2f C | Media Historica: %.2f C\n", boias[i].tempAtual, boias[i].mediaHistorica); //Grava temperatura atual e media historica
        fprintf(arq, "Anomalia: %+.2f C | Status: %s\n", boias[i].anomalia, nomeFase(boias[i].fase)); //Grava anomalia com sinal e nome da fase
        if (boias[i].fase == EL_NINO_MODERADO || boias[i].fase == EL_NINO_FORTE) { //Verifica se ha alerta de El Nino moderado ou forte
            fprintf(arq, "ALERTA CLIMATICO: Risco elevado de chuvas intensas e eventos extremos!\n"); //Grava mensagem de alerta climatico
        }
        fprintf(arq, "-----------------------------------------------------\n"); //Grava uma linha separadora entre regioes
    }

    fclose(arq); //Fecha o arquivo e salva/finaliza a gravacao
    printf("\nArquivo 'relatorio_elninho.txt' gerado com sucesso!\n"); //Informa ao usuario que o arquivo foi criado
}

int main() { //Funcao principal
    srand(time(NULL)); //Inicializa a semente do gerador aleatorio utilizando o tempo atual

    const char *opcoes[] = { //Vetor com as regioes oceanicas
        "Nino_1_2", //Opcao 1: costa do Peru e Equador
        "Nino_3", //Opcao 2: Pacifico leste-central
        "Nino_3_4", //Opcao 3: Pacifico central (referencia principal)
        "Nino_4" //Opcao 4: Pacifico oeste
    };
    float mediasHistoricas[] = { //Vetor com a temperatura media historica de referencia de cada regiao
        23.5, //Media de referencia para Nino_1_2
        25.7, //Media de referencia para Nino_3
        27.0, //Media de referencia para Nino_3_4
        28.5 //Media de referencia para Nino_4
    };
    int totalOpcoes = 4; //Numero total de regioes disponiveis

    BoiaOceanica *boias = NULL; //Ponteiro para o vetor dinamico de regioes escolhidas, iniciado como NULL
    int qtd = 0; //Contador de quantas regioes o usuario ja escolheu
    int escolha; //Variavel para armazenar o numero digitado pelo usuario

    printf("=== MONITORAMENTO DE TEMPERATURA DO MAR (EL NINO) ===\n"); //Exibe o titulo do programa
    for (int i = 0; i < totalOpcoes; i++) //Laco para listar as regioes e suas medias de referencia
        printf("%d - %s (Media ref.: %.1f C)\n", i + 1, opcoes[i], mediasHistoricas[i]); //Mostra numero, nome e media de cada regiao
        
    printf("0 - Finalizar escolha e gerar relatorio\n\n"); //Mostra a opcao de encerrar a selecao

    while (1) { //Laco infinito controlado pelo break quando o usuario digitar 0
        printf("Escolha uma regiao (1 a %d) ou 0 para finalizar: ", totalOpcoes); //Solicita a escolha ao usuario
        scanf("%d", &escolha); //Le o numero escolhido pelo usuario

        if (escolha == 0) { //Verifica se o usuario deseja encerrar a escolha de regioes
            break; //Sai do laco while
        }

        if (escolha < 1 || escolha > totalOpcoes) { //Verifica se o numero digitado esta fora das opcoes validas
            printf("Opcao invalida! Tente novamente.\n"); //Avisa que o numero nao existe no menu
            continue; //Volta para o inicio do laco while sem alocar nada
        }

        BoiaOceanica *temp = (BoiaOceanica *) realloc(boias, (qtd + 1) * sizeof(BoiaOceanica)); //Redimensiona dinamicamente o vetor na RAM para caber mais uma regiao
        if (temp == NULL) { //Verifica se o realloc falhou por falta de memoria
            printf("Erro de alocacao de memoria.\n"); //Informa erro de memoria insuficiente
            free(boias); //Libera o que ja havia sido alocado anteriormente
            return 1; //Encerra o programa retornando codigo de erro
        }
        boias = temp; //Atualiza o ponteiro principal com o novo endereco alocado

        int idx = escolha - 1; //Converte a opcao do menu para o indice do vetor
        strcpy(boias[qtd].regiao, opcoes[idx]); //Copia o nome da regiao escolhida para a nova posicao do vetor
        boias[qtd].mediaHistorica = mediasHistoricas[idx]; //Atribui a media historica correspondente a regiao
        float variacao = ((rand() % 41) - 15) / 10.0; //Gera variacao decimal entre -1,5 e +2,5
        boias[qtd].tempAtual = boias[qtd].mediaHistorica + variacao; //Calcula a temperatura atual somando a variacao sorteada a media historica

        avaliarBoia(&boias[qtd]); //Chama avaliarBoia passando o endereco da regiao recem-adicionada por referencia
        printf("-> %s adicionada! (Media: %.1f C)\n", boias[qtd].regiao, boias[qtd].mediaHistorica); //Confirma na tela a regiao e a media usada
        qtd++; //Incrementa o contador de regioes escolhidas
    }

    if (qtd == 0) { //Verifica se o usuario digitou 0 logo de inicio
        printf("Nenhuma regiao selecionada. Encerrando.\n"); //Informa que nada foi monitorado
        return 0; //Encerra o programa
    }

    printf("\n=== RESULTADOS DO MONITORAMENTO ===\n"); //Exibe o cabecalho do resumo
    for (int i = 0; i < qtd; i++) { //Percorre apenas as regioes escolhidas para imprimir os resultados
        printf("[%s] Atual: %.2f C | Media: %.2f C | Anomalia: %+.2f C -> %s\n", //Formato de exibicao de cada regiao
               boias[i].regiao, boias[i].tempAtual, boias[i].mediaHistorica, //Argumentos de regiao, temperatura atual e media historica
               boias[i].anomalia, nomeFase(boias[i].fase)); //Argumentos de anomalia e nome por extenso da fase
    }

    salvarRelatorio(boias, qtd); //Chama a funcao para gravar o relatorio completo em relatorio_elninho.txt

    free(boias); //Libera a memoria alocada dinamicamente com realloc antes de encerrar o programa
    return 0; //Finaliza o programa indicando execucao bem-sucedida
}