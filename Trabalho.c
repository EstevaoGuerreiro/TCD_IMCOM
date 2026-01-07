#include <stdio.h>   /* Entrada/saída: printf, scanf, putchar, snprintf, etc. */
#include <stdlib.h>  /* Alocação/gestão de memória e utilitários: 'malloc', free, system, EXIT_* */

/*
 * Trabalho.c
 * Programa para gerenciar consumo de água em apartamentos
 * - Mantive as mensagens de saída (printf) originais para não alterar
 *   o comportamento visível ao usuário.
 * - Reorganizei includes, adicionei protótipos e reformatado para
 *   melhorar legibilidade.
 */

typedef struct {
	float consumo;
	char classificacao[20];
} apts;

/* Protótipos */
void limparTela(void);
void classificarConsumo(apts *apartamento);
void inicializacao(void);
void menu(void);

/* Implementações */
void limparTela(void)
{
#ifdef _WIN32
	system("cls");
#else
	/* fallback simples para terminais que suportam ANSI */
	printf("\x1b[2J\x1b[H");
	fflush(stdout);
#endif
}

void classificarConsumo(apts *apartamento)
{
	if (apartamento->consumo < 5.0f) {
		snprintf(apartamento->classificacao, sizeof(apartamento->classificacao), "Baixo");
	} else if (apartamento->consumo <= 10.0f) {
		snprintf(apartamento->classificacao, sizeof(apartamento->classificacao), "Medio");
	} else {
		snprintf(apartamento->classificacao, sizeof(apartamento->classificacao), "Alto");
	}
}

void inicializacao(void)
{
	const int width = 45;
	const char *lines[] = {
		"=============================================",
		"BEM-VINDO(A) AO SISTEMA DE GESTAO DE AGUA",
		"Condominio Residencial 'Primavera'",
		"============================================="
	};

	for (int i = 0; i < 4; ++i) {
		int len = 0;
		while (lines[i][len]) len++;
		int pad = (width - len) / 2;
		if (pad < 0) pad = 0;
		for (int j = 0; j < pad; ++j) putchar(' ');
		printf("%s\n", lines[i]);
	}
	printf("\n");
}

void menu(void)
{
	printf("\n1. Registrar consumo de um apartamento\n");
	printf("2. Mostrar consumo de todos os apartamentos\n");
	printf("3. Sair\n");
	/* Pergunta ao usuário qual opção ele quer */
	printf("Escolha uma opcao (1, 2, ou 3): ");
}

int main(void)
{
	limparTela();
	int num_apts = 0;
	apts *arrayapts = NULL;
	int opcao = 0; /* guarda a escolha do menu */

	/* 1) Tela inicial */
	inicializacao();

	/* 2) Pergunta quantos apartamentos (entrada simples com scanf) */
	printf("Quantos apartamentos? ");
	if (scanf("%d", &num_apts) != 1 || num_apts <= 0) {
		/* Se entrada inválida, interrompe com mensagem (comportamento anterior mantido simples) */
		printf("Entrada invalida. Encerrando.\n");
		return 1;
	}

	/* Limpa o buffer de entrada */
	int c;
	while ((c = getchar()) != '\n' && c != EOF);

	/* 3) Aloca memória para os apartamentos e inicializa
		  Faz uso da biblioteca <stdlib.h> para usar a função "malloc" */
	arrayapts = malloc((size_t)num_apts * sizeof(apts));
	if (arrayapts == NULL) {
		printf("Erro: Nao foi possivel alocar a memoria.\n");
		return 1;
	}

	for (int i = 0; i < num_apts; ++i) {
		arrayapts[i].consumo = 0.0f;
		arrayapts[i].classificacao[0] = '\0';
	}

	/* Loop principal do menu */
	while (1) {
		menu();
		if (scanf("%d", &opcao) != 1) {
			/* entrada inválida: limpa buffer e continua */
			while ((c = getchar()) != '\n' && c != EOF);
			printf("Entrada invalida!\n");
			continue;
		}

		limparTela();

		switch (opcao) {

		case 1: {
			/* Registrar consumo */
			int apt_numero = 0;
			printf("Qual o numero do apartamento (1 a %d): ", num_apts);
			if (scanf("%d", &apt_numero) != 1) {
				while ((c = getchar()) != '\n' && c != EOF);
				printf("Entrada invalida!\n");
				break;
			}

			int j = apt_numero - 1; /* Índice no array (0..n-1) */
			if (apt_numero >= 1 && apt_numero <= num_apts) {
				printf("Digite o consumo (m3) do Apt %d: ", apt_numero);
				while (1) {
					if (scanf("%f", &arrayapts[j].consumo) != 1) {
						printf("Entrada invalida!\nDigite um numero: ");
						while ((c = getchar()) != '\n' && c != EOF);
						arrayapts[j].consumo = 0.0f;
					} else {
						break;
					}
				}
				printf("Consumo de %.2f m3 registrado para o Apt %d.\n", arrayapts[j].consumo, apt_numero);
			} else {
				printf("Erro: Apartamento invalido. Digite um numero entre 1 e %d.\n", num_apts);
			}

			/* Limpa buffer residual */
			while ((c = getchar()) != '\n' && c != EOF);
			break;
		}

		case 2: {
			/* Mostrar todos os consumos */
			printf("\n--- Relatorio de Consumo Mensal ---\n");

			for (int i = 0; i < num_apts; ++i) {
				int apt_numero = i + 1;
				if (arrayapts[i].consumo == 0.0f) {
					printf("Apartamento %d: Consumo nao registrado.\n", apt_numero);
					continue;
				}

				classificarConsumo(&arrayapts[i]);
				printf("Apartamento %d: Consumo: %.2f m3 - (%s)\n", apt_numero, arrayapts[i].consumo, arrayapts[i].classificacao);
			}

			float soma = 0.0f;
			for (int i = 0; i < num_apts; ++i) soma += arrayapts[i].consumo;

			if (num_apts > 0) {
				float media = soma / num_apts;
				printf("\nMedia do consumo do condominio: %.2f m3\n", media);

				int apt_maior = 0, apt_menor = 0;
				float maior = arrayapts[0].consumo, menor = arrayapts[0].consumo;

				for (int i = 0; i < num_apts; ++i) {
					if (arrayapts[i].consumo > maior) { maior = arrayapts[i].consumo; apt_maior = i; }
					if (arrayapts[i].consumo < menor) { menor = arrayapts[i].consumo; apt_menor = i; }
				}

				printf("Maior consumo: %.2f m3 - apartamento %d\n", maior, apt_maior + 1);
				printf("Menor consumo: %.2f m3 - apartamento %d\n", menor, apt_menor + 1);
			} else {
				printf("Nenhum apartamento registrado.\n");
			}

			break;
		}

		case 3:
			printf("Saindo do sistema. Ate logo!\n");
			free(arrayapts);
			return 0;

		default:
			printf("Erro: Opcao invalida. Por favor, escolha 1, 2 ou 3.\n");
			while ((c = getchar()) != '\n' && c != EOF);
			break;
		}
	}
	return 0;
}
