#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


//definição fixa do máximo de equipes
#define MAX_EQUIPES 50

//definição fixa do máximo de problemas que podem ser solucionadas
#define MAX_PROBLEMAS 14

//Tamanho máximo de nomes de organizações (equipes e instituições)
#define TAM_MAX_NOME_ORG 51

//Tamanho máximo de nomes próprios
#define TAM_MAX_NOME_PRO 101

//Tamanho máximo da avaliação do Judge
#define TAM_MAX_AVALIACAO_JUDGE 5

// Estrutura que armazena o desempenho de cada problema.
struct Problema {
    //Letra que identifica o problema a ser submetido
    char letra_problema;

    //número de tentativas que a equipe realizou
    int tentativas = 0;

    //se o problema foi resolvido ou não.
    bool resolvido = false;

    //armazenar o tempo, em minutos, de quanto tempo a equipe levou para fazer essa submissao
    int tempo_total_submissao = 0;
};

// Estrutura que armazena os dados de cada equipe.
struct Equipe {
    //armazena o nome da equipe
    char nome[TAM_MAX_NOME_ORG];

    //armazena qual instituição a equipe está vinculada
    char instituicao[TAM_MAX_NOME_ORG];

    //armazena os integrantes da equipe. [3] -> armazena quantos integrantes serão cadastrados. 
    //[TAM_MAX_NOME_PRO] -> armazena uma quantidade de espaço para cada integrante cadastrar seu nome.

    char integrantes[3][TAM_MAX_NOME_PRO];

    //interliga com o struct problema
    // vetor com 14 estruturas do tipo problema, representando as questoes de A ate N.
    // cada posicao armazena as tentativas, o status de resolucao e o tempo de aceite de uma questao especifica para a equipe.
    Problema problemas[MAX_PROBLEMAS];
};

//Troca o \n no final de uma string atribuida através de fgets para \0, evitando problemas futuros.
void apaga_enter(char string[]) {
    string[strlen(string)-1] = '\0';
}

//Faz uma string ficar com letra maiuscula em todos seus caracteres
void string_to_upper(char string[]) {
    int tamanho = strlen(string);

    for (int i = 0; i<tamanho; i++)
        string[i] = toupper(string[i]);
}

//Observação: todas as funções necessitam da struct equipe para pegar os dados necessários, 
//do vetor equipes[] para guardar ou buscar as equipes e quantidades para contar quantas equipes existem

//nomeia_problema vai atribuir de A até N aos 14 problemas que uma equipe precisa resolver, dessa forma garantindo que todos
//problemas tenham uma chave identificadora char preenchida. Ela só será chamada no ato de cadastrar uma equipe.
void nomeia_problema(Equipe &equipe_atual) {  
    //O Código ASCII de A é 65, de B 66. Com isso consigo preencher todos caracteres de cada problema sem ter que escrever 14 linhas de atribuição de char
    char ascii = 'A';

    //Percorro os 14 problemas da equipe.
    for(int i = 0; i < MAX_PROBLEMAS; i++) {
        equipe_atual.problemas[i].letra_problema = ascii + i; //Atribuo 'A' (65) a primeira letra (65+0). Depois 'A'+1 (65+1 = 66 = 'B') e assim em diante, até chegar em N.
    }

}

// LIMPEZA DO BUFFER DO CONSOLE
//Função para limpar o buffer do console
void limpa_buffer() {
    int coleta_lixo;
    while ((coleta_lixo = getchar()) != '\n' && coleta_lixo != EOF);
}

// CADASTRO DE EQUIPES


//função criada para verificar se os integrantes estão com nomes no padrão pedido
bool validar_nome_integrantes(char nome[]){
    //comprimento do nome
    int tamanho_nome = strlen(nome);

    //remover o enter, pois se apertar enter, todos os nomes serão invalidados 
    if(tamanho_nome > 0 && nome[tamanho_nome - 1] == '\n'){
        //identifica o enter
        nome[tamanho_nome - 1] = '\0';
        // o nome ficou um caractere menor
        tamanho_nome--;          
    }

    //contador de espaços
    int espaco = 0;

    //condição para remover o \o se existir

    //condição para retornar falso se o nome do integrante for menor que 5 e maior que 100
    if(strlen(nome) < 5 || strlen(nome) > TAM_MAX_NOME_PRO){
        return false;
    }

    //laço para ler cada caractere
    for(int i = 0; i < tamanho_nome; i++){
    //vê se no nome tem algum espaço para contar no contador
        if(nome[i] == ' '){
            espaco++;
        } 
       
        //condição para verificar se o nome digitado não tem letra, nem espaços, nem apóstrofos, nem hifens
        if(!isalpha(nome[i]) && nome[i] != ' ' && nome[i] != '-' && nome[i] && '\'' ){
            return false;
        }
    }   
    //condição para que retorne false se não tiver nenhum espaço
        if(espaco == 0){
            return false;
        }

    return true;
}

//função para validar se existe alguma equipe de mesmo nome
int validar_nome_equipe(Equipe equipes[], int quantidade){
    char sim_nao;  
    //ver se existe algum nome de equipe igual
        for(int i = 0; i < quantidade; i++){
            //strcmp retorna 0 se os dois nomes forem iguais
            if(strcmp(equipes[quantidade].nome, equipes[i].nome )== 0){
                printf("Nome de equipe já existente. Deseja atualizar os dados da equipe?(S ou N)\n");
                scanf(" %c", &sim_nao);

                //loop se o usuário digitar alguma letra ou algo diferente de S ou N
                while(sim_nao != 'S' && sim_nao != 's' && sim_nao != 'N' &&sim_nao != 'n'){
                    printf("Resposta Incorreta. Digite S ou N\n");
                    scanf(" %c", &sim_nao);
                }

                limpa_buffer();

                if(sim_nao == 'S' ||sim_nao == 's'){
                    return i; //retorna aonde é a posição que será alterada
                }else if(sim_nao == 'N' || sim_nao == 'n'){
                    //Obs.: não foi utilizado 0 e 1 por conta das posições do vetor 0 e 1.
                    //Por isso, os returns estão como -1 e -2, mas poderiam ser, por exemplo, -5, -6
                    return -2; //existe, porém não quer atualizar
                }
            }
            
        }
        //nome novo, porque quando se encontra algo e não retorna, retorna -1.  
        //Por isso, nós pensamos em colocar -1 para quando não retornar nada, ser uma opção de nome novo
        return -1; 
    }
    
    


//função para perguntar se o usuário quer voltar para o menu
int perguntar_voltar(){
    char voltar = 0;

    printf("Deseja voltar ao menu? (S ou N): \n");
        scanf(" %c", &voltar);

    while(voltar != 'S' && voltar != 's' && voltar != 'N' && voltar != 'n'){
        printf("Resposta incorreta. Digite S ou N");
        scanf(" %c", &voltar);
    }
    //serve para quando o usuário colocar S ou s, ele guarda a equipe e vai direto para a main para voltar para a função
    if(voltar == 'S' || voltar == 's'){
        return 1;
    }
    return 0;
}

//Função responsável por retornar a posição de uma equipe, procurando pelo nome da equipe.
int encontra_posicao_equipe(Equipe equipes[], char nome_equipe[], int quantidade_de_equipes) {
    //Percorre toda a lista de equipes, até encontrar uma equipe com nome igual ao nome procurado.
    for (int posicao_atual = 0; posicao_atual<quantidade_de_equipes; posicao_atual++)
        if (strcmp(equipes[posicao_atual].nome, nome_equipe) == 0)
            return posicao_atual; //Assim que encontra a posição que tem a equipe com mesmo nome procurado, retorna essa posição.

    return -1; //Se não encontrar a posição retorna -1, informando que a equipe não está cadastrada.
}


//função determinada para cadastrar as equipes
int cadastrar_equipe(Equipe equipes[], int &quantidade){

    
    printf("\n========================================\n");
    printf("            CADASTRAR EQUIPE               \n");
    printf("========================================\n");

    // limpa_buffer();

    //variável que diz que o loop continuará, somente irá parar para ir para a função perguntar_voltar se retornar 1
    int voltar_menu  = 0;

    //indica a posição do vetor aonde os dados serão gravados
    int posicao;
    //diz que enquanto o usuário não der S ou s, o código continua, se apertar essa opção, ele voltará ao menu com as opções
    while(voltar_menu == 0){
        printf("DEBUG: quantidade ao entrar = %d\n", quantidade);

        //Limpa o buffer do console
        limpa_buffer();

        if(quantidade >= MAX_EQUIPES){
            printf("Limite de equipes máximas atingido!");
            //serve para que pare de gravar as equipes no vetor quando o valor é chegado ao limite
            return quantidade;
        }

        //parte para digitar o nome da equipe
        printf("Digite o nome da equipe: ");
        //o vetor equipes guarda as informações dela, quantidades serve para escolher uma posição no vetor e o nome serve para o user
        //escrever o nome da equipe
        fgets(equipes[quantidade].nome, TAM_MAX_NOME_ORG, stdin );
        apaga_enter(equipes[quantidade].nome);
        printf("\n");

        //função para validar corretamente se o nome da equipe está declarado dentro dos termos previstos
        posicao = validar_nome_equipe(equipes, quantidade);
        //condição que colocará vazio se o usuário não quer atualizar o cadastro
        if(posicao == -2){
            equipes[quantidade].nome[0] = '\0';
            printf("Operação cancelada\n");
            voltar_menu = perguntar_voltar();
            continue;
        }else if(posicao == -1){
            //nome novo: grava na posicao livre
            posicao = quantidade;             
        }else{
            //atualizacao: limpa o nome lido na posicao livre
            equipes[quantidade].nome[0] = '\0';  
        }
        

        //parte para escolher a instituição da equipe
        printf("Escolha a instituicao da sua equipe: ");
        //o vetor equipes guarda as informações dela, quantidades serve para escolher uma posição no vetor e a instituição serve para o user
        //escolher qual instituição
        fgets(equipes[quantidade].instituicao, TAM_MAX_NOME_ORG, stdin );
        apaga_enter(equipes[quantidade].instituicao);
        printf("\n");

        
        
            //parte para pegar o nome de cada integrante do grupo
            //o laço é utilizado para delimitar que podem só ser adicionados até 3 integrantes
            for (int integrante = 0; integrante < 3; integrante++) {
                //indica que o nome não foi validado ainda
                bool valido = false;
                while(valido == false){
                    printf("Nome do integrante %d: ", integrante + 1);
                    //o vetor equipes guarda as informações dela, quantidades serve para escolher uma posição no vetor e a
                    // variável 'integrante' serve para que possa guardar cada integrante do grupo no vetor
                    fgets(equipes[quantidade].integrantes[integrante], TAM_MAX_NOME_PRO, stdin);
                    apaga_enter(equipes[quantidade].integrantes[integrante]);
                    printf("\n");

                    //puxar a função de validação do nome
                    valido = (validar_nome_integrantes(equipes[posicao].integrantes[integrante]));
                    
                    //condição de aviso se o valido ainda for false.
                    if(valido == false){
                        printf("Nome invalido. Utilize somente letras, hifen, apostofo e espaços. Deve conter, no minimo, de 5 a 100 caracteres, com nome e sobrenome.\n");
                    }
                }
            }
        

        //verifica a posição de acordo com a quantidade
        if (posicao == quantidade){
            //serve para gravar na posição livre, equipe nova
            //O último passo no cadastro de uma equipe é a atribuição das letras de identificação dos problemas.
            nomeia_problema(equipes[quantidade]);

            //somador que indica que existe mais uma equipe
            quantidade++;
            printf("Dados Cadastrados com sucesso\n");
        }
        else {
            //grava numa posição já existente
            printf("Dados Atualizados com sucesso\n");
        }
        voltar_menu = perguntar_voltar();
        
    }
    //serve para retornar um valor definido que a variável está armazenando das equipes, sem ele, não seria armazenado uma equipe
    //para uma consulta de instituição, por exemplo
    return quantidade;
}
// -------------------------------------


//BUSCA DE INSTITUIÇÃO

//função para ordenar a busca de instituições em ordem alfabética
// void ordenar_busca_instituicao(struct equipe equipes[], int quantidade){
    
// }
//função determinada para pesquisar uma instituição
void buscar_instituicao(Equipe equipes[], int quantidade){
    //Buscar pelo nome da instituição
    char buscar[TAM_MAX_NOME_ORG];

    //ordenar a posição das equipes 
    int indice[MAX_EQUIPES];

    //quantas equipes foram encontradas
    int total = 0; 
        printf("Teste Git");
}
//----------------------------------------------------

//PARTE DE SUBMISSÃO

//registrar submissões(soluções)feitas pela equipe
void registrar_submissao(Equipe equipes[], int quantidade) {
    //Prepara o console para execução da função
    //Limpa a tela antes de exibir o menu
    system("cls");
    //Limpa o buffer antes de pedir qualquer input
    limpa_buffer();

    //Entradas do usuário para fazer o registro de uma submissão de uma equipe
    char nome_equipe[TAM_MAX_NOME_ORG];
    char letra_problema_resolvido;
    int tempo_submissao;
    char avaliacao_judge[TAM_MAX_AVALIACAO_JUDGE];

    //Inteiro usado tanto para verificar existência da equipe buscada, quanto para informar a posição da equipe em questão.
    int posicao_equipe_selecionada;

    //Quando o usuário escrever um nome de equipe inexistente, ele terá a opção de voltar ao menu inicial, evitando submissão errada.
    char continua;

    //Booleano usado para validar entradas com limite
    bool valida = false;

    //Título do menu
    printf("\n========================================\n");
    printf("           REGISTRAR SUBMISSAO          \n");
    printf("========================================\n");

    while (!valida) {
        //Pede o nome da equipe
        printf("\nDigite o nome da equipe: ");
        fgets(nome_equipe, TAM_MAX_NOME_ORG, stdin);
        apaga_enter(nome_equipe); //utilizar nas entradas de string
        limpa_buffer();

        //Faz a busca pela equipe a ser registrada e verifica se existe uma equipe com esse nome.
        posicao_equipe_selecionada = encontra_posicao_equipe(equipes, nome_equipe, quantidade);
        if (posicao_equipe_selecionada != -1)
            valida = true;
        else {
            printf("Equipe nao existe. Gostaria de voltar ao menu? (S/N) \n");
            scanf("%c", &continua);
            continua = toupper(continua);
            limpa_buffer();

            if (continua == 'S')
                return;
            else
                printf("Por favor informe um nome valido. \n");
        }
    }

    //Reseta valor de valida para fazer verificação do próximo parâmetro
    valida = false;

    //Roda até receber um caractere entre A e N
    while (!valida) {
        //Pede a letra do problema
        printf("\nDigite a letra do problema: ");
        scanf("%c", &letra_problema_resolvido);

        //Garantir que o usuário vai conseguir registrar a submissão do problema correto
        letra_problema_resolvido = toupper(letra_problema_resolvido);

        //Faz a verificação através do código ASCII
        if (letra_problema_resolvido>='A' && letra_problema_resolvido<='N')
            valida = true;
        else {
            printf("Problema invalido, por favor digite um caractere entre A e N.\n");
            limpa_buffer();
        }
    }

    //Reseta valor de valida para fazer verificação do próximo parâmetro
    valida = false;

    //Informa os minutos levados para resolver o problema
    printf("\nDigite o tempo,em minutos, levado pela equipe para resolver o problema: ");
    scanf("%d", &tempo_submissao);

    //Limpa o \n, que atrapalha o funcionamento do próximo fgets
    limpa_buffer();

    //Roda até que receba uma avaliação válida
    while (!valida) {
        //Pede a avaliação do judge
        printf("\nDigite a avaliacao do judge: ");
        fgets(avaliacao_judge, TAM_MAX_AVALIACAO_JUDGE, stdin);
        apaga_enter(avaliacao_judge);
        string_to_upper(avaliacao_judge);

        //Verifica se a avaliacao informada é válida
        if (strcmp(avaliacao_judge, "AC") == 0 || strcmp(avaliacao_judge, "PE") == 0 || strcmp(avaliacao_judge, "MLE") == 0 || strcmp(avaliacao_judge, "TLE") == 0 || strcmp(avaliacao_judge, "WA") == 0)
            valida = true;
        else
            printf("Avaliacao invalida, por favor digite uma avaliacao valida (AC, PE, MLE, TLE ou WA.\n");
    }
    int letra = letra_problema_resolvido - 'A';
    //Verifica se o problema já foi resolvido, para só então incrementar o tempo levado com a submissão sendo registrada, incrementar o número de tentativas
    //e verificar se o problema está como resolvido, para mudar a propriedade do problema para true. (Informando que foi resolvido.)
    if (equipes[posicao_equipe_selecionada].problemas[letra].resolvido == false) {
        //equipes[posicao_equipe_selecionada].problemas[letra_problema_resolvido-65].tempo_total_submissao += tempo_submissao; //ele soma todo o tempo, até as rejeitadas, não seguindo o fluxo do trabalho
        equipes[posicao_equipe_selecionada].problemas[letra].tentativas++;
        if (strcmp(avaliacao_judge, "AC") == 0 || strcmp(avaliacao_judge, "PE") == 0)
            equipes[posicao_equipe_selecionada].problemas[letra].resolvido = true;
             equipes[posicao_equipe_selecionada].problemas[letra].tempo_total_submissao = tempo_submissao;
    }
}
//----------------------------------------------------

//PARTE EXIBIÇÃO DO PLACAR

//calcula quantos problemas foram resolvidos pela equipe. Servirá para o 1 critério de ordenação
int calcular_resolvidos(Equipe equipe_atual){
    int total = 0;

    for(int i = 0; i < MAX_PROBLEMAS; i++){
        if(equipe_atual.problemas[i].resolvido == true) //se o problema foi resolvido, somará +1
            total++;
    }
    return total;
}
//serve para calcular o tempo total que um problema foi resolvido e com suas penalidades se o mesmo não for aceito de primeira
int calcular_tempo_total(Equipe equipe_atual){
    int minutos = 0;
    for(int i = 0; i < MAX_PROBLEMAS; i++){
        if(equipe_atual.problemas[i].resolvido == true)
            //soma ao contador os minutos, mais 5(penalidade se a tentativa falhou) que é multiplicado pelo número de tentativas até acertar, descontando a que foi acertada
            minutos += equipe_atual.problemas[i].tempo_total_submissao + 5 *(equipe_atual.problemas[i].tentativas - 1);
    }
    return minutos;
}

//serve para trocar a posição das equipes pelos indices delas. funçao auxiliar da função de ordenação
void trocar_posicao(int indices[], int pos1, int pos2){
    int aux = indices[pos1];
    indices[pos1] = indices[pos2];
    indices[pos2] = aux;
}

//função para comparar se uma equipe está na posição correta de acordo com os termos estabelecidos
bool comparar_posicao_equipes(Equipe equipes[], int equipe1, int equipe2){
    int resolvidos1 = calcular_resolvidos(equipes[equipe1]);
    int resolvidos2 = calcular_resolvidos(equipes[equipe2]);

    //resolvidos1 tem mais do que resolvidos2
    if(resolvidos1 > resolvidos2)
        return true;
    
    if(resolvidos1 < resolvidos2)
        return false;

    //só chega aqui se os dois tiverem a mesma quantidade de resolvidos, que irá comparar se equipes1 tem menos minutos de resolução do que equipe2
    if(calcular_tempo_total(equipes[equipe1]) < calcular_tempo_total(equipes[equipe2]))
        return true;
    
    //se estiver tudo empatado, irá manter a ordem do cadastro
    return false;
    
}

void ordenar_equipes_placar(Equipe equipes[], int indices[], int quantidade){
    for(int fim = quantidade - 1; fim > 0; fim--){ //determina até aonde será verificado
        for(int pos_equipe = 0; pos_equipe < fim; pos_equipe++){ //compara os vizinho de posição
            bool posicao = comparar_posicao_equipes(equipes, indices[pos_equipe + 1], indices[pos_equipe]); //criado para ver se as sentenças dessa função vão retornar algo

            if(posicao == true) //se tiver alguma delas verdadeira, irá troca as equipes de posição
                trocar_posicao(indices, pos_equipe + 1, pos_equipe);
        }
    }
}


//exibição do placar de quantas tentativas e quanto tempo foi resolvido o problema
void exibir_placar(Equipe equipes[], int quantidade) { 
    int indices[MAX_EQUIPES];
    //Prepara o console para execução da função
    //Limpa a tela antes de exibir o menu
    system("cls");
    //Limpa o buffer antes de pedir qualquer input
    limpa_buffer();

    if(quantidade == 0){
        printf("Não há equipes cadastradas!");
        limpa_buffer();
        return;
    }

    for(int i = 0; i < quantidade; i++)
        indices[i] = i;

    ordenar_equipes_placar(equipes, indices, quantidade);
   
    printf("\n==========================================================\n");
    printf("                          Placar                           \n");
    printf("==========================================================\n");

    //Larguras para cada setor do placar
    printf("%-4s %-20s %-4s %-6s ", "POS", "EQUIPE", "RES", "TEMPO");
    //colocar de A a N na exibição do placar
    for(int p = 0; p < MAX_PROBLEMAS; p++){
        printf("%c ", 'A' + p);
    }
    printf("\n");
    //POSICAO
    for(int i = 0; i < quantidade; i++){
        int ind = indices[i];
        printf("%-4d %-20.20s %-4d %-6d ", i + 1, equipes[ind].nome, calcular_resolvidos(equipes[ind]), calcular_tempo_total(equipes[ind]));

        for(int p = 0; p < MAX_PROBLEMAS; p++){
            if(equipes[ind].problemas[p].resolvido == true){ //problema já resolvido
                printf("A ");
            }else if(equipes[ind].problemas[p].tentativas > 0){ //mais de uma submissão de um problema
                printf("X ");
            }else{ //se não foi feita nenhuma submissão
                printf("- ");
            }
        }
        printf("\n");
    }
    limpa_buffer();

}
//------------------------------------------------

// Exibe o menu para o usuário e coleta a entrada do mesmo, iniciando a função desejada.
int menu(Equipe equipes[], int &quantidade_equipes) {
    
    int opcao;

    //Limpa a tela antes de imprimir o menu
    system("cls");

    //Título decorado para a interface
    printf("\n========================================\n");
    printf("       MARATONA DE PROGRAMACAO ABC\n");
    printf("========================================\n");

    //Lista de opções para o usuário
    printf("1 - Cadastrar equipe\n");
    printf("2 - Buscar por instituicao\n");
    printf("3 - Registrar submissao\n");
    printf("4 - Exibir placar\n");
    printf("0 - Sair\n");

    printf("\nEscolha uma opcao: ");
    scanf("%d", &opcao);

        switch (opcao) {
            //opção de cadastrar equipes
            case 1:
            //cada cadastro vai ser contado no quantidade_equipes
                cadastrar_equipe(equipes, quantidade_equipes);
                break;

                //opção de buscar instituição
            case 2:
                buscar_instituicao(equipes, quantidade_equipes);
                break;

                //opção de registrar submissão, ou seja, registrar por uma equipe a resolução de um problema
            case 3:
                registrar_submissao(equipes, quantidade_equipes);
                break;

                //opção que exibe o placar da competição em ordem de quem fez com mais AC ou PE, além de, para critério de desempate, que fez em menor tempo
            case 4:
                exibir_placar(equipes, quantidade_equipes);
                break;

                //Fechar o programa
            case 0:
                printf("\nEncerrando o programa...\n");

                //Limpar o \n da última entrada do usuário
                getchar();
                //Espera o \n do usuário, assim tendo tempo para o usuário ler a mensagem de erro
                getchar();
                break;

                //Caso o usuário insira uma opção inválida
            default:
                printf("\nOpcao invalida! Por favor digite uma opcao valida.\n");

                //Limpar o \n da última entrada do usuário
                getchar();
                //Espera o \n do usuário, assim tendo tempo para o usuário ler a mensagem de erro
                getchar();
                break;
        }

    return opcao;
}
//Função usada para poder evitar cadastrar_equipes em longos testes de outras funções do menu.




//FUNÇÕES SOMENTE PARA TESTE DE CÓDIGO, SOMENTE ISSO E NADA MAIS
//preenche o desempenho de um problema (p: 0 = A, 1 = B, ...)
void definir_problema(Equipe equipes[], int pos, int p, int tentativas, bool resolvido, int tempo){
    equipes[pos].problemas[p].tentativas = tentativas;
    equipes[pos].problemas[p].resolvido = resolvido;
    equipes[pos].problemas[p].tempo_total_submissao = tempo;
}

//cria uma equipe com dados fixos
void criar_equipe_teste(Equipe equipes[], int pos, const char nome[], const char instituicao[]){
    strcpy(equipes[pos].nome, nome);
    strcpy(equipes[pos].instituicao, instituicao);
    strcpy(equipes[pos].integrantes[0], "Ana Souza");
    strcpy(equipes[pos].integrantes[1], "Bruno Lima");
    strcpy(equipes[pos].integrantes[2], "Carla Dias");
    nomeia_problema(equipes[pos]);
}

//devolve quantas equipes foram criadas
int preencher_teste(Equipe equipes[]){
    //0) zeta: A aceito aos 20 (1 tentativa), B aceito aos 50 (3 tentativas), C so rejeitado
    criar_equipe_teste(equipes, 0, "zeta", "UNIRIO");
    definir_problema(equipes, 0, 0, 1, true, 20);
    definir_problema(equipes, 0, 1, 3, true, 50);
    definir_problema(equipes, 0, 2, 4, false, 0);

    //1) alfa: A aos 30 e B aos 40, os dois de primeira
    criar_equipe_teste(equipes, 1, "alfa", "UNIRIO");
    definir_problema(equipes, 1, 0, 1, true, 30);
    definir_problema(equipes, 1, 1, 1, true, 40);

    //2) beta: A aos 10
    criar_equipe_teste(equipes, 2, "beta", "UFRJ");
    definir_problema(equipes, 2, 0, 1, true, 10);

    //3) gama: A aos 10 (empate total com beta)
    criar_equipe_teste(equipes, 3, "gama", "UFRJ");
    definir_problema(equipes, 3, 0, 1, true, 10);

    //4) delta: nenhuma submissao
    criar_equipe_teste(equipes, 4, "delta", "USP");

    //5) omega: os 14 problemas aceitos aos 10 min, de primeira
    criar_equipe_teste(equipes, 5, "omega", "USP");
    for(int p = 0; p < MAX_PROBLEMAS; p++)
        definir_problema(equipes, 5, p, 1, true, 10);

    //6) sigma: so uma submissao rejeitada no D
    criar_equipe_teste(equipes, 6, "sigma", "UNIRIO");
    definir_problema(equipes, 6, 3, 2, false, 0);

    //7) kappa: A aos 5 (3 tentativas) e E aos 100 (2 tentativas)
    criar_equipe_teste(equipes, 7, "kappa", "UFRJ");
    definir_problema(equipes, 7, 0, 3, true, 5);
    definir_problema(equipes, 7, 4, 2, true, 100);

    return 8;
}
//--------------------------------------------------
//Declaração da main
int main(){
    //Declara a variável(struct) equipes, do tipo equipe.
    Equipe equipes[MAX_EQUIPES];

    // variável para ser um contador de quantas equipes foram cadastradas até o momento de execução do código
    int quantidade_equipes = 0;

      //Não precisar ficar adicionando equipes sempre que for testar o código.
    quantidade_equipes = preencher_teste(equipes);
    //Declara variável continua e atribui 1 pra garantir que o menu será impresso, futuramente ela armazenará
    //a opção do usuário no menu.
    int continua = 1;

    //Continua imprimindo o menu até que o usuário não queira mais
    while (continua != 0)
        continua = menu(equipes, quantidade_equipes); //Muda o valor de continua para a opção selecionada pelo usuário no menu
}