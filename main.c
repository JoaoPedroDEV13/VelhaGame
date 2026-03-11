#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

// Define o nome do arquivo onde os dados dos jogadores são armazenados
#define FILENAME "Jogadores.txt"

typedef struct {
    char apelido[30];
    char email[50];
    char senha[20];
    int score;
} Jogador;
// Protótipos das funções usadas no programa
void gotoxy(int x, int y);
void atualizarScore(Jogador *jogador);
void menuJogo(Jogador *jogadorLogado);
void telaConfig();
void modoJogo3(Jogador *jogadorLogado);
void telaCores();

////------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}


//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

int verificarVitoria(char tab[3][3], char simb) {
	
	int i = 0;
	
    for (i = 0; i < 3; i++) {
        if ((tab[i][0] == simb && tab[i][1] == simb && tab[i][2] == simb) || // linhas
            (tab[0][i] == simb && tab[1][i] == simb && tab[2][i] == simb)) // colunas
            return 1;
    }
    //Diagonais
    if ((tab[0][0] == simb && tab[1][1] == simb && tab[2][2] == simb) ||
        (tab[0][2] == simb && tab[1][1] == simb && tab[2][0] == simb))
        return 1;

    return 0;
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void atualizarScore(Jogador *jogador) {
    FILE *file = fopen(FILENAME, "rb+");
    Jogador temp;
    
    if (!file) return;

    while (fread(&temp, sizeof(Jogador), 1, file)) {
        if (strcmp(temp.email, jogador->email) == 0) {
            fseek(file, -(int)sizeof(Jogador), SEEK_CUR);// Volta uma posição no arquivo
            fwrite(jogador, sizeof(Jogador), 1, file);// Atualiza os dados
            break;
        }
    }
    fclose(file);
 }



//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

// Inicializa o tabuleiro vazio
void inicializarTabuleiro(char t[3][3]) {
	
	int i, j;
	
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            t[i][j] = ' ';
}
//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------
// Função que mascara a senha com '*'
void mascararSenha(char *senha, int tamanhoMax) {
    int i = 0;
    char ch;

    while (1) {
        ch = getch();
        if (ch == 13) { // Enter
            senha[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8) { // Backspace
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < tamanhoMax - 1) {
            senha[i++] = ch;
            printf("*");
        }
    }
}
//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void salvarJogador(Jogador jogador) {
    FILE *file = fopen(FILENAME, "ab");
    if (!file) {
        printf("Erro ao abrir arquivo!");
        return;
    }
    fwrite(&jogador, sizeof(Jogador), 1, file);
    fclose(file);
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void novoJogador() {
    int opcao;
    Jogador jogador;

    do {
        system("cls");
        gotoxy(0, 0);
        
		
		printf("============================================================================\n");
        printf("==============================  Novo Jogador  ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                 Apelido:                                               ==\n");
        printf("==                 Email:                                                 ==\n");
        printf("==                 Senha:                                                 ==\n");
        printf("==                                                                        ==\n");
        printf("==                          Escolha uma opcao:                            ==\n");
        printf("==                             1.Cadastrar                                ==\n");
        printf("==                             2.Cancelar                                 ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
		printf("============================================================================\n");
		
        gotoxy(27, 4);
        fflush(stdin);
        scanf("%29[^\n]", jogador.apelido);

        gotoxy(25, 5);
        fflush(stdin);
        scanf("%49[^\n]", jogador.email);   

        gotoxy(25, 6);
        mascararSenha(jogador.senha, 20);

        gotoxy(46, 8);
        fflush(stdin);
        scanf("%d", &opcao);

        if (opcao == 1) {
            salvarJogador(jogador);
            system("cls");
            gotoxy(0,16);
            printf("Jogador cadastrado com sucesso!!\n");
            return;
        } else if (opcao == 2) {
            system("cls");
            gotoxy(0,16);
            printf("Cadastro de novo jogador cancelado!\n");
            return;
        } else {
            printf("Opcao Invalida, tente Novamente\n\n");
            
        }
    } while (1);
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void telaLogin() {
    Jogador jogador, temp;
    int opcao, login_sucesso = 0;
    char tecla;

    FILE *file = fopen(FILENAME, "rb");
    if (!file) {
        printf("Erro ao abrir o arquivo! Nenhum jogador cadastrado.\n");
        system("pause");
        return;
    }

    do {
        
        gotoxy(0, 0);
        printf("============================================================================\n");
        printf("==============================   VELHA GAME   ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                     Email:                                             ==\n");
        printf("==                     Senha:                                             ==\n");
        printf("==                                                                        ==\n");
        printf("==                           Escolha uma opcao:                           ==\n");
        printf("==                               1.Entrar                                 ==\n");
        printf("==                               2.Voltar                                 ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
        printf("============================================================================\n");

        gotoxy(29, 4);
        fflush(stdin);
        scanf("%49[^\n]", jogador.email);

        gotoxy(29, 5);
        mascararSenha(jogador.senha, 20);
        
        gotoxy(48, 7);
        fflush(stdin);
        scanf("%d", &opcao);
        
        
        if (opcao < 1 || opcao > 2){
        	gotoxy(0, 16);
        	printf("Opcao invalida, tente novamente.");
        	while (getchar() != '\n');
		}

        if (opcao == 1) {
            while (fread(&temp, sizeof(Jogador), 1, file)) {
                if (strcmp(temp.email, jogador.email) == 0 && strcmp(temp.senha, jogador.senha) == 0) {
                    login_sucesso = 1;
                    break;
                }
            }
            fclose(file);

            if (login_sucesso) {
                system("cls");
                menuJogo(&temp);
                return;
            } else {
            	gotoxy(0,16);
                printf("\n Erro: Email ou senha incorretos.\n");
                system("pause");
            }
        } else if (opcao == 2) {
            fclose(file);
            system("cls");
            return;
        } else {
            printf("\n Opcao Invalida, tente novamente.\n");
        }
    } while (1);
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------


void telaPrincipal() {
    int opcao;
    do {
    
        gotoxy(0, 0);
        printf("============================================================================\n");
        printf("==============================   VELHA GAME   ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                            1. Novo Jogador                             ==\n");
        printf("==                            2. Jogar                                    ==\n");
        printf("==                            3. Configuracoes                            ==\n");
        printf("==                            4. Sair                                     ==\n");
        printf("==                                                                        ==\n");
        printf("==                          Escolha uma opcao:                            ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
		printf("============================================================================\n");
		
        gotoxy(46, 9);
        fflush(stdin);
        scanf("%d", &opcao);
        
        if(opcao < 1 || opcao > 4){
        	gotoxy(0, 16);
        	printf("Opcao invalida, tente novamente.");
        	while (getchar() != '\n');
        	
		}
        
        
        if (opcao == 1) {
        	system("cls");
            novoJogador();
        } else if (opcao == 2) {
        	system("cls");
            telaLogin();
        } else if (opcao == 3) {
        	system("cls");
            telaConfig();
        } else if (opcao == 4){
            system("cls");
            printf("Saindo...");
		   	exit(0);
        }
    } while (1);
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void mostrarTabuleiro(char t[3][3]) {
    system("clear || cls");
    printf("============================================================================\n");
    printf("==============================   VELHA GAME   ==============================\n");
    printf("============================================================================\n");
    printf("==                                                                        ==\n");
    printf("==                                                                        ==\n");
    printf("==                            0       1        2                          ==\n");
    printf("==                                |       |                               ==\n");
    printf("==                   0        %c   |   %c   |   %c                           ==\n", t[0][0], t[0][1], t[0][2]);
    printf("==                       _________|_______|_________                      ==\n");
    printf("==                                |       |                               ==\n");
    printf("==                   1        %c   |   %c   |   %c                           ==\n", t[1][0], t[1][1], t[1][2]);
    printf("==                       _________|_______|_________                      ==\n");
    printf("==                                |       |                               ==\n");
    printf("==                   2        %c   |   %c   |   %c                           ==\n", t[2][0], t[2][1], t[2][2]);
    printf("==                                |       |                               ==\n");
    printf("==                                                                        ==\n");
    printf("==                                                                        ==\n");
    printf("==                          Linha     |     coluna                        ==\n");
    printf("==                                                                        ==\n");
    printf("============================================================================\n");
    printf("============================================================================\n");
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------


//                    ponteiro para struct jogador
void telaPVP(Jogador *jogadorLogado){
	
	Jogador jogador2 = {"Convidado", "-", "-", 0};// Jogador 2 é um convidado (sem cadastro)
	char jogarNovamente;
	
	  do {
	  	// Inicializa o tabuleiro com as variaveis
        char tab[3][3];
        int jogadas = 0, ganhou = 0;
        int vez = 0, linha, coluna;
        char simbolo;

        inicializarTabuleiro(tab); // Exibe tabuleiro atualizado

        while (!ganhou && jogadas < 9) {
            mostrarTabuleiro(tab);
            // Exibe o nome do jogador da vez e solicita linha/coluna
            printf("\nVez de %s (%c): ", 
                   (vez == 0 ? jogadorLogado->apelido : jogador2.apelido), 
                   (vez == 0 ? 'X' : 'O'));
            gotoxy(35,17);       
            scanf("%d", &linha);
            while (getchar() != '\n');
            gotoxy(41,17);
           	scanf("%d", &coluna);
           	while (getchar() != '\n'); // Limpa buffer
			
			  // Valida se a jogada é válida
            if (linha >= 0 && linha <= 2 && coluna >= 0 && coluna <= 2 && tab[linha][coluna] == ' ') {
                simbolo = (vez == 0) ? 'X' : 'O'; // Define o símbolo do jogador da vez
                tab[linha][coluna] = simbolo; // Marca no tabuleiro
                jogadas++;
  				// Verifica se houve vitória
                if (verificarVitoria(tab, simbolo)) {
                    mostrarTabuleiro(tab);
                    printf("\n%s Venceu!!!\n", (vez == 0) ? jogadorLogado->apelido : jogador2.apelido);
                    if (vez == 0)
                        jogadorLogado->score += 10;  // Adiciona pontos se jogador 1 ganhar
                        atualizarScore(jogadorLogado);
                    ganhou = 1;
                } else {
                    vez = 1 - vez;
                }
            } else {
            	gotoxy(0, 25);
                printf("Jogada inválida! Tente novamente.\n");

            }
        }

        if (!ganhou) {
            mostrarTabuleiro(tab);
            printf("\nEmpate!\n");
        }

       
        printf("\nDeseja jogar novamente? (s/n): ");
        scanf(" %c", &jogarNovamente);

    } while (jogarNovamente == 's' || jogarNovamente == 'S');
	
	if(jogarNovamente == 'n' || jogarNovamente == 'N'){
		system("cls");
		menuJogo(jogadorLogado);
	}
		

	
}

void telaPVM(Jogador *jogadorLogado){
	
	Jogador maquina = {"Máquina", "-", "-", 0};
	char jogarNovamente;
	
	do {
        char tab[3][3];
        int jogadas = 0, ganhou = 0;
        int vez = 0, linha, coluna;
        char simbolo;

        inicializarTabuleiro(tab);

        while (!ganhou && jogadas < 9) {
            mostrarTabuleiro(tab);

            if (vez == 0) { // Jogador
                gotoxy(35,17);
                scanf("%d", &linha);
                while (getchar() != '\n');
                gotoxy(41,17);
                scanf("%d", &coluna);
                while (getchar() != '\n');
            } else { // Máquina (jogada aleatória)
                do {
                    linha = rand() % 3;
                    coluna = rand() % 3;
                } while (tab[linha][coluna] != ' ');
                
            }
			// Valida jogada
            if (linha >= 0 && linha <= 2 && coluna >= 0 && coluna <= 2 && tab[linha][coluna] == ' ') {
                simbolo = (vez == 0) ? 'X' : 'O';
                tab[linha][coluna] = simbolo;
                jogadas++;

                if (verificarVitoria(tab, simbolo)) {
                    mostrarTabuleiro(tab);
                    if (vez == 0) {
                        printf("\n%s venceu!\n", jogadorLogado->apelido);
                    } else {
                        printf("\nMaquina venceu!\n");
                    }
                    ganhou = 1;
                } else {
                    vez = 1 - vez;
                }
            } else if (vez == 0) {
                gotoxy(0, 25);
                printf("Jogada inválida! Tente novamente.\n");
            }
        }

        if (!ganhou) {
            mostrarTabuleiro(tab);
            printf("\nEmpate!\n");
        }


        printf("\nDeseja jogar novamente? (s/n): ");
        scanf(" %c", &jogarNovamente);

    } while (jogarNovamente == 's' || jogarNovamente == 'S');

    if (jogarNovamente == 'n' || jogarNovamente == 'N') {
        system("cls");
        menuJogo(jogadorLogado);
    }
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void menuJogo(Jogador *jogadorLogado){
	int opcao;
	do{	
		
        gotoxy(0, 0);
        printf("============================================================================\n");
        printf("==============================   VELHA GAME   ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                            1.Jogador vs Jogador                        ==\n");
        printf("==                            2.Jogador vs Maquina                        ==\n");
        printf("==                            3.Ganhe em 5 rodadas                        ==\n");
        printf("==                            4.Ranqueamento                              ==\n");
        printf("==                            5.Sair                                      ==\n");
        printf("==                          Escolha uma opcao:                            ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
		printf("============================================================================\n");
		gotoxy(46, 9);
		scanf("%d", &opcao);
		
		if(opcao < 1 || opcao > 5){
			gotoxy(0, 16);
			printf("Opcao invalida, tente novamente.");
			while (getchar() != '\n');
		}
		if(opcao == 1){
			system("cls");
			telaPVP(jogadorLogado);	
		}else if(opcao == 2){
			system("cls");
			telaPVM(jogadorLogado);
		}else if (opcao == 3){
			system("cls");
			modoJogo3(jogadorLogado);
		}else if(opcao == 4){
			system("cls");
			mostrarRanking();
		}else if(opcao == 5){
			system("cls");
			telaPrincipal();
			break;
		}
		
	}while(1);
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void telaConfig(){
	
	int opcao;
	
	do{
		gotoxy(0, 0);
        printf("============================================================================\n");
        printf("==============================   VELHA GAME   ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                            1.Cores                                     ==\n");
        printf("==                            2.Excluir conta                             ==\n");
        printf("==                            3.voltar                                    ==\n");
        printf("==                                                                        ==\n");
        printf("==                                                                        ==\n");
        printf("==                          Escolha uma opcao:                            ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
		printf("============================================================================\n");
		gotoxy(46, 9);
		scanf("%d", &opcao);
		
		if (opcao < 1 || opcao > 3){
			gotoxy(0,19);
			printf("Opcao invalida, tente novamente.");
			while (getchar() != '\n');
		}
		
		if(opcao == 1){
			system("cls");
			telaCores();
		} else if(opcao == 2){
			system("cls");
			excluirConta();
		} else if (opcao == 3){
			system("cls");
			break;
			telaPrincipal();
		}
		
	}while(1);
	
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------
void modoJogo3(Jogador *jogadorLogado) {
    Jogador maquina = {"Máquina", "-", "-", 0};
    char jogarNovamente;

    do {
        char tab[3][3];
        int jogadas = 0;
        int linha, coluna;
        char simbolo;
        int venceu = 0;

        inicializarTabuleiro(tab);

        while (jogadas < 5) { // Limite de jogadas totais = 5
            mostrarTabuleiro(tab);

            // Jogador sempre joga primeiro
            gotoxy(35,17);
            scanf("%d", &linha);
            while (getchar() != '\n');
            gotoxy(41,17);
            scanf("%d", &coluna);
            while (getchar() != '\n');

            if (linha >= 0 && linha < 3 && coluna >= 0 && coluna < 3 && tab[linha][coluna] == ' ') {
                tab[linha][coluna] = 'X';
                jogadas++;

                if (verificarVitoria(tab, 'X')) {
                    mostrarTabuleiro(tab);
                    printf("\nParabéns %s! Voce venceu em %d jogadas!\n", jogadorLogado->apelido, jogadas);
                    jogadorLogado->score += 20; // Recompensa maior pela dificuldade
                    atualizarScore(jogadorLogado);
                    venceu = 1;
                    break;
                }

                // Se ainda tiver jogadas restantes, a máquina joga
                if (jogadas < 5) {
                    do {
                        linha = rand() % 3;
                        coluna = rand() % 3;
                    } while (tab[linha][coluna] != ' ');
                    tab[linha][coluna] = 'O';
                    jogadas++;

                    if (verificarVitoria(tab, 'O')) {
                        mostrarTabuleiro(tab);
                        printf("\nA Maquina venceu!\n");
                        maquina.score += 10;
                        venceu = 1;
                        break;
                    }
                }
            } else {
                gotoxy(15, 25);
                printf("Jogada invalida! Tente novamente.\n");
            }
        }

        if (!venceu) {
            mostrarTabuleiro(tab);
            printf("\nFim de jogo! Voce nao venceu dentro de 5 jogadas.\n");
        }

        printf("\nDeseja jogar novamente? (s/n): ");
        scanf(" %c", &jogarNovamente);

    } while (jogarNovamente == 's' || jogarNovamente == 'S');

    if (jogarNovamente == 'n' || jogarNovamente == 'N') {
        system("cls");
        menuJogo(jogadorLogado);
    }
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------

void mostrarRanking(Jogador *jogadorLogado) {
    FILE *file = fopen(FILENAME, "rb");
    if (!file) {
        printf("Erro ao abrir o arquivo de jogadores.\n");
        system("pause");
        return;
    }
    
    int opcao;

    Jogador jogadores[100];
    int count = 0;

    while (fread(&jogadores[count], sizeof(Jogador), 1, file)) {
        count++;
    }
    fclose(file);
    int i ;
    int j;
    // Ordena por score decrescente
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (jogadores[j].score > jogadores[i].score) {
                Jogador temp = jogadores[i];
                jogadores[i] = jogadores[j];
                jogadores[j] = temp;
            }
        }
    }

    system("cls");
    gotoxy(0, 0);
    printf("============================================================================\n");
    printf("==============================   RANKING TOP 5  ============================\n");
    printf("============================================================================\n");
    printf("==             Posicao   |        Apelido        |        Pontos          ==\n");
    printf("----------------------------------------------------------------------------\n");
		
    int limite = (count < 5) ? count : 5;
    for (i = 0; i < limite; i++) {
         printf("==               %d       | %-20s  |         %4d           ==\n", 
               i + 1, jogadores[i].apelido, jogadores[i].score);
               
    }

    printf("============================================================================\n");
    printf("=============================== 1.Voltar ===================================\n");
    printf("=============================== Opcao[ ] ===================================");
    gotoxy(38,12);
    scanf("%d", &opcao);
    
    if (opcao > 1 || opcao < 1 ){
    	gotoxy(0,19);
		printf("Opcao invalida, tente novamente.");
		while (getchar() != '\n');
	}
    
    if (opcao == 1){
    	system("cls");
    	menuJogo(jogadorLogado);
	}
		
	
}

void telaCores(){
	int opcao;
	
	do{
		gotoxy(0, 0);
        printf("============================================================================\n");
        printf("==============================   VELHA GAME   ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                            1.Verde                                     ==\n");
        printf("==                            2.Azul                                      ==\n");
        printf("==                            3.Branco                                    ==\n");
        printf("==                            4.voltar                                    ==\n");
        printf("==                                                                        ==\n");
        printf("==                          Escolha uma opcao:                            ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
		printf("============================================================================\n");
		gotoxy(46, 9);
		scanf("%d", &opcao);
		
		if (opcao < 1 || opcao > 4){
			gotoxy(0,19);
			printf("Opcao invalida, tente novamente.");
			while (getchar() != '\n');
		}
		
		if(opcao == 1){
			system("color 0A");
		} else if(opcao == 2){
			system("color 0B");
		} else if (opcao == 4){
			system("cls");
			return;
			telaConfig();
		} else if (opcao == 3){
			system ("color 07");
		}
		
	}while(1);
	
}

void excluirConta(){
	
	Jogador jogador, temp;
    int opcao, encontrou = 0;

    FILE *file = fopen(FILENAME, "rb");
    FILE *tempFile = fopen("temp.txt", "wb");

    if (!file || !tempFile) {
        printf("Erro ao abrir arquivos.\n");
        system("pause");
        return;
    }
	
	do {
        
        gotoxy(0, 0);
        printf("============================================================================\n");
        printf("==============================   VELHA GAME   ==============================\n");
        printf("============================================================================\n");
        printf("==                                                                        ==\n");
        printf("==                     Email:                                             ==\n");
        printf("==                     Senha:                                             ==\n");
        printf("==                                                                        ==\n");
        printf("==                           Escolha uma opcao:                           ==\n");
        printf("==                               1.Excluir                                ==\n");
        printf("==                               2.Voltar                                 ==\n");
        printf("==                                                                        ==\n");
        printf("============================================================================\n");
        printf("============================================================================\n");

        gotoxy(29, 4);
        fflush(stdin);
        scanf("%49[^\n]", jogador.email);

        gotoxy(29, 5);
        mascararSenha(jogador.senha, 20);
        
        gotoxy(48, 7);
        fflush(stdin);
        scanf("%d", &opcao);
        
        
        if (opcao < 1 || opcao > 2){
        	gotoxy(0, 16);
        	printf("Opcao invalida, tente novamente.");
        	while (getchar() != '\n');
		}
		if (opcao == 1) {
            // Lê todos os jogadores e copia para temp, exceto o que quer excluir
            while (fread(&temp, sizeof(Jogador), 1, file)) {
                if (strcmp(temp.email, jogador.email) == 0 && strcmp(temp.senha, jogador.senha) == 0) {
                    encontrou = 1; // Achou o jogador para excluir
                } else {
                    fwrite(&temp, sizeof(Jogador), 1, tempFile);
                }
            }

            fclose(file);
            fclose(tempFile);

            if (encontrou) {
                remove(FILENAME);
                rename("temp.txt", FILENAME);
                gotoxy(0, 16);
                printf("Conta excluida com sucesso!\n");
                system("pause");
                system("cls");
                return;
            } else {
                remove("temp.txt");
                gotoxy(0, 16);
                printf("Email ou senha incorretos. Nao foi possivel excluir.\n");
                system("pause");
                system("cls");
                return;
            }

        } else if (opcao == 2) {
            fclose(file);
            fclose(tempFile);
            remove("temp.txt");
            system("cls");
            telaConfig();
            return;
        }

    } while (1);
	
}

int main() {
    telaPrincipal();
    return 0;
}




