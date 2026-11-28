#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

#include "arvore.h"
#include "tabela.h"

void printMenu() {
	printf(
		"======================================================================"
		"\nEscolha uma opção:\n\t1 - Cadastrar Equipamento "
		"\n\t2 - Registrar Incidente\n\t3 - Consultar Equipamento e Incidente "
		"\n\t4 - Listar todos os incidentes"
		"\n\t5 - Excluir um incidente\n\t6 "
		"- Excluir um equipamento\n\t7 - Encerrar Programa"
		"\n===================================================================="
		"=="
		"\nEscolha: ");
}

int cadastrarEquipamento(NoEquipamento *vet[TAMANHO]) {
	Equipamento equipamento;
	int resultado;
	int id = 0;

	do {
		printf("Digite o ID do equipamento: ");
		scanf("%d", &id);
		if (id < 1000 || id > 9999) {
			printf("O id deve ser um número inteiro de 4 dígitos.\n");
		}
	} while (id < 1000 || id > 9999);

	equipamento.id = id;

	printf("Digite o nome do equipamento: ");
	scanf("%10s", equipamento.nome);

	resultado = inserirEquipamento(vet, equipamento);

	return resultado;
}

void cadastrarIncidente(NoEquipamento *vet[TAMANHO], Arv *arv) {
	NoArv incidente;
	NoEquipamento *eq;
	int resultado;
	int idIncidente = 0;
	int codigoEquipamento = 0;
	int gravidade = 0;

	do {
		printf("Digite o ID do incidente: ");
		scanf("%d", &idIncidente);
		if (idIncidente < 10 || idIncidente > 99) {
			printf("O ID do incidente deve ser um número de 2 dígitos.\n");
		}
	} while (idIncidente < 10 || idIncidente > 99);
	incidente.id = idIncidente;

	do {
		printf("Digite o código do equipamento: ");
		scanf(" %d", &codigoEquipamento);
		if (codigoEquipamento < 1000 || codigoEquipamento > 9999) {
			printf("O código deve ser um número de 4 dígitos.\n");
		}
	} while (codigoEquipamento < 1000 || codigoEquipamento > 9999);

	incidente.codigo_equipamento = codigoEquipamento;

	eq = buscarEquipamento(vet, incidente.codigo_equipamento);

	if (eq != NULL) {
		do {
			printf("Digite o nível de gravidade: ");
			scanf(" %d", &gravidade);
			if (gravidade > 3 || gravidade < 1) {
				printf("A gravidade deve ser um valor de 1 a 3.\n");
			}
		} while (gravidade > 3 || gravidade < 1);

		incidente.gravidade = gravidade;

		resultado = insere(arv, incidente.id, incidente.codigo_equipamento,
						   incidente.gravidade);

		if (resultado == 1) {
			int inseriu_na_tabela =
				inserirReferenciaIncidente(eq, incidente.id);
			if (!inseriu_na_tabela) {
				remover(arv, incidente.id);
				printf("Incidente já registrado para este equipamento");
			} else {
				printf("Incidente registrado.\n");
			}
		} else if (resultado == 0) {
			printf("Já existe um incidente com esse ID.\n");
		} else {
			printf("Não foi possível cadastrar: dados inválidos.\n");
		}
	} else {
		printf("\nEQUIPAMENTO NÃO ENCONTRADO\n");
	}
}

void excluirIncidente(Arv *arv, NoEquipamento *vet[TAMANHO]) {
	int idIncidente = 0;
	int achou;
	NoArv *no;
	NoEquipamento *eq;

	do {
		printf("Digite o ID do incidente: ");
		scanf("%d", &idIncidente);

		if (idIncidente < 10 || idIncidente > 99) {
			printf("O ID do incidente deve ser um número de 2 dígitos.\n");
			continue;
		}

		no = busca(arv, idIncidente);

		if (no == NULL) {
			printf("Incidente não encontrado.\n");
			break;
		}

		eq = buscarEquipamento(vet, no->codigo_equipamento);
		if (eq == NULL || !removerReferenciaIncidente(eq, idIncidente)) {
			printf("Não foi possível remover: referência do incidente "
				   "não encontrada.\n");
			break;
		}

		achou = remover(arv, idIncidente);
		if (achou) {
			printf("Incidente removido.\n");
		} else {
			inserirReferenciaIncidente(eq, idIncidente);
			printf("Não foi possível remover o incidente da árvore.\n");
		}
		break;

	} while (idIncidente < 10 || idIncidente > 99);
}

void consultarEqEIncidentes(NoEquipamento *vet[TAMANHO], Arv *arv) {
	int codigo_equipamento = 0;
	NoEquipamento *eq;

	do {
		printf("Insira o código do equipamento: ");
		scanf("%d", &codigo_equipamento);
		if (codigo_equipamento < 1000 || codigo_equipamento > 9999) {
			printf("O código do equipamento deve ser um número inteiro de 4 "
				   "dígitos.\n");
		}
	} while (codigo_equipamento < 1000 || codigo_equipamento > 9999);

	eq = buscarEquipamento(vet, codigo_equipamento);

	if (eq == NULL) {
		printf("Equipamento não encontrado\n");
	} else {
		imprimirEquipamento(*eq->equipamento);

		printf("\nINCIDENTES RELACIONADOS: \n\n");
		imprimirIncidentesEquipamento(eq, arv);
	}
}

int excluirEquipamento(NoEquipamento *vet[TAMANHO], Arv *arv) {
	int codigoEquipmanneto = 0;
	int resultado;

	do {
		printf("Digite o código do equipamento: ");
		scanf(" %d", &codigoEquipmanneto);
		if (codigoEquipmanneto < 1000 || codigoEquipmanneto > 9999) {
			printf("O código deve ser um número de 4 dígitos.\n");
		}
	} while (codigoEquipmanneto < 1000 || codigoEquipmanneto > 9999);

	resultado = excluirEq(vet, codigoEquipmanneto, arv);
	return resultado;
}

int main() {
	int escolha = -1;
	NoEquipamento *tabela[TAMANHO];
	Arv *incidentes;

	setlocale(LC_ALL, "Portuguese");
	criarTabelaHash(tabela);
	incidentes = Criar_Arvore();

	do {
		printMenu();
		scanf("%d", &escolha);

		switch (escolha) {
		case 1:
			cadastrarEquipamento(tabela);
			break;
		case 2:
			cadastrarIncidente(tabela, incidentes);
			break;
		case 3:
			consultarEqEIncidentes(tabela, incidentes);
			break;
		case 4:
			imprime_InOrder(incidentes->raiz, 0);
			break;
		case 5:
			excluirIncidente(incidentes, tabela);
			break;
		case 6:
			excluirEquipamento(tabela, incidentes);
			break;
		default:
			if (escolha != 7) {
				printf("Escolha inválida.\n");
			}
			break;
		}
	} while (escolha != 7);

	liberarTabela(tabela);
	liberaArvore(incidentes->raiz);
	free(incidentes);

	return 0;
}
