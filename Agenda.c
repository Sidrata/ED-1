#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { AGENDA_MAX = 100 };

typedef struct {
    char nome[128];
    char telefone[32];
} contato;

static void RstripCRLF(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
}

static int LerOpcaoInt(const char *prompt, int *out) {
    char linha[64];

    fputs(prompt, stdout);
    if (fgets(linha, (int)sizeof(linha), stdin) == NULL) return 0;

    char *fim = NULL;
    long v = strtol(linha, &fim, 10);
    if (fim == linha) return 0;

    while (*fim == ' ' || *fim == '\t' || *fim == '\r' || *fim == '\n') fim++;
    if (*fim != '\0') return 0;

    *out = (int)v;
    return 1;
}

static FILE *AbrirArquivoContatosLeitura(const char **caminhoUsado) {
    static const char *candidatos[] = { "contatos.csv", "output/contatos.csv" };

    for (int i = 0; i < (int)(sizeof(candidatos) / sizeof(candidatos[0])); i++) {
        FILE *arquivo = fopen(candidatos[i], "r");
        if (arquivo != NULL) {
            if (caminhoUsado != NULL) *caminhoUsado = candidatos[i];
            return arquivo;
        }
    }

    if (caminhoUsado != NULL) *caminhoUsado = NULL;
    return NULL;
}

static FILE *AbrirArquivoContatosEscrita(const char *caminhoPreferido) {
    if (caminhoPreferido != NULL) {
        FILE *arquivo = fopen(caminhoPreferido, "w");
        if (arquivo != NULL) return arquivo;
    }

    return fopen("contatos.csv", "w");
}

void CarregarContatos(contato agenda[], int *total, const char **caminhoArquivo) {
    *total = 0;

    const char *caminhoUsado = NULL;
    FILE *arquivo = AbrirArquivoContatosLeitura(&caminhoUsado);
    if (arquivo == NULL) {
        printf("[INFO] Arquivo nao encontrado. Iniciando agenda nova.\n");
        if (caminhoArquivo != NULL) *caminhoArquivo = NULL;
        return;
    }

    char cabecalho[200];
    fgets(cabecalho, 200, arquivo);

    char linha[256];
    while (fgets(linha, (int)sizeof(linha), arquivo) != NULL) {
        RstripCRLF(linha);
        if (linha[0] == '\0') continue;

        char *virgula = strchr(linha, ',');
        if (virgula == NULL) continue;

        *virgula = '\0';
        const char *nome = linha;
        const char *telefone = virgula + 1;

        strncpy(agenda[*total].nome, nome, sizeof(agenda[*total].nome) - 1);
        agenda[*total].nome[sizeof(agenda[*total].nome) - 1] = '\0';

        strncpy(agenda[*total].telefone, telefone, sizeof(agenda[*total].telefone) - 1);
        agenda[*total].telefone[sizeof(agenda[*total].telefone) - 1] = '\0';

        (*total)++;
        if (*total >= AGENDA_MAX) break;
    }

    fclose(arquivo);
    if (caminhoArquivo != NULL) *caminhoArquivo = caminhoUsado;

}

void NovoContato(contato agenda[], int *total) {
    if (*total >= AGENDA_MAX) {
        printf("\nAgenda cheia!\n");
        return;
    }

    printf("\nNome: ");
    scanf(" %127[^\n]", agenda[*total].nome);

    printf("Telefone (ex: (063)99200-0001): ");
    scanf(" %31[^\n]", agenda[*total].telefone);

    (*total)++;
    printf("Contato salvo na memoria!\n");
}

void ExibirContatos(contato agenda[], int total) {
    if (total == 0) {
        printf("\nAgenda vazia.\n");
        return;
    }
    printf("\nLISTA DE CONTATOS:\n");
    for (int i = 0; i < total; i++) {
        printf("%d. %s - %s\n", i + 1, agenda[i].nome, agenda[i].telefone);
    }
}

void SalvarCSV(contato agenda[], int total, const char *caminhoArquivo) {
    FILE *arquivo = AbrirArquivoContatosEscrita(caminhoArquivo);
    if (arquivo == NULL) {
        printf("\nErro ao abrir o arquivo!\n");
        return;
    }

    fprintf(arquivo, "Nome,Telefone\n");
    for (int i = 0; i < total; i++) {
        fprintf(arquivo, "%s,%s\n", agenda[i].nome, agenda[i].telefone);
    }

    fclose(arquivo);
    printf("\n Arquivo atualizado com sucesso!\n");
}

int main() {
    contato agenda[AGENDA_MAX];
    int totalContatos = 0;
    int opcao;
    const char *caminhoArquivo = NULL;

    CarregarContatos(agenda, &totalContatos, &caminhoArquivo);

    do {
        printf("\nMENU: \n");
        printf("1. Novo Contato\n");
        printf("2. Exibir Contatos\n");
        printf("3. Salvar p/ CSV\n");
        printf("0. Sair\n");

        if (!LerOpcaoInt("Escolha: ", &opcao)) {
            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1: 
                NovoContato(agenda, &totalContatos); 
                break;
            case 2: 
                ExibirContatos(agenda, totalContatos); 
                break;
            case 3: 
                SalvarCSV(agenda, totalContatos, caminhoArquivo); 
                break;
            case 0: 
                SalvarCSV(agenda, totalContatos, caminhoArquivo); 
                printf("Saindo...\n"); 
                break;
            default:
                printf("Opcao invalida.\n");
                break;
            
        }
    } while (opcao != 0);

    return 0;
}
