#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_SESSOES 4
#define NUM_POLTRONAS 15
#define POLTRONAS_POR_FILEIRA 5

typedef struct poltrona
{
    int num;
    char fileira;
    int flag_livre; 
} Poltrona;

typedef struct sala
{
    Poltrona poltronas[15];
    int num_sala;
} Sala;

typedef struct data
{
    int dia, mes, ano;
} Data;

typedef struct sessao
{
    char nomeFilme[30];
    Data dataFilme;
    int horaFilme;
    Sala salaReservada;
} Sessao;


void cadastrarPoltrona(Poltrona *p, int num, char fileira);
void inicializarSala(Sala *s, int numSala);
void cadastrarData(Data *d, int dia, int mes, int ano);
void cadastrarSessao(Sessao *s, char *filme, Data d, int hora, Sala sala);
void comprarPoltrona(Sessao *s, int posPoltrona);
void cancelarCompra(Sessao *s, int posPoltrona);

void mostrarPoltrona(Poltrona p);
void mostrarMapaSala(Sala s);
void mostrarData(Data d);
void mostrarSessao(Sessao s);


void cadastrarPoltrona(Poltrona *p, int num, char fileira)
{
    p->num = num;
    p->fileira = fileira;
    p->flag_livre = 1;
}

void inicializarSala(Sala *s, int numSala)
{
    int i;
    s->num_sala = numSala;
    for (i = 0; i < NUM_POLTRONAS; i++)
    {
        char fileira = 'A' + (i / POLTRONAS_POR_FILEIRA);
        int num = (i % POLTRONAS_POR_FILEIRA) + 1;
        cadastrarPoltrona(&s->poltronas[i], num, fileira);
    }
}

void cadastrarData(Data *d, int dia, int mes, int ano)
{
    d->dia = dia;
    d->mes = mes;
    d->ano = ano;
}

void cadastrarSessao(Sessao *s, char *filme, Data d, int hora, Sala sala)
{
    strncpy(s->nomeFilme, filme, sizeof(s->nomeFilme) - 1);
    s->nomeFilme[sizeof(s->nomeFilme) - 1] = '\0';
    s->dataFilme = d;
    s->horaFilme = hora;
    s->salaReservada = sala;
}

void comprarPoltrona(Sessao *s, int posPoltrona)
{
    if (posPoltrona < 0 || posPoltrona >= NUM_POLTRONAS)
    {
        printf("Poltrona invalida!\n");
        return;
    }
    if (s->salaReservada.poltronas[posPoltrona].flag_livre == 0)
    {
        printf("Poltrona ja ocupada nesta sessao! Escolha outra.\n");
        return;
    }
    s->salaReservada.poltronas[posPoltrona].flag_livre = 0;
    printf("Compra realizada com sucesso!\n");
}

void cancelarCompra(Sessao *s, int posPoltrona)
{
    if (posPoltrona < 0 || posPoltrona >= NUM_POLTRONAS)
    {
        printf("Poltrona invalida!\n");
        return;
    }
    if (s->salaReservada.poltronas[posPoltrona].flag_livre == 1)
    {
        printf("Esta poltrona nao foi comprada, nao ha o que cancelar.\n");
        return;
    }
    s->salaReservada.poltronas[posPoltrona].flag_livre = 1;
    printf("Compra cancelada! Poltrona liberada.\n");
}



void mostrarPoltrona(Poltrona p)
{
    printf("[%c%d:%s]", p.fileira, p.num, p.flag_livre ? "Livre" : "Ocupada");
}

void mostrarMapaSala(Sala s)
{
    int i;
    printf("\n--- MAPA DA SALA %d --- (L = Livre, X = Ocupada)\n", s.num_sala);
    printf("          TELA\n");
    for (i = 0; i < NUM_POLTRONAS; i++)
    {
        if (i % POLTRONAS_POR_FILEIRA == 0)
            printf("\n");
        printf(" %c%d[%c]", s.poltronas[i].fileira, s.poltronas[i].num,
               s.poltronas[i].flag_livre ? 'L' : 'X');
    }
    printf("\n\nPoltronas livres  : ");
    for (i = 0; i < NUM_POLTRONAS; i++)
        if (s.poltronas[i].flag_livre)
            printf("%c%d ", s.poltronas[i].fileira, s.poltronas[i].num);
    printf("\nPoltronas vendidas: ");
    for (i = 0; i < NUM_POLTRONAS; i++)
        if (!s.poltronas[i].flag_livre)
            printf("%c%d ", s.poltronas[i].fileira, s.poltronas[i].num);
    printf("\n");
}

void mostrarData(Data d)
{
    printf("%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

void mostrarSessao(Sessao s)
{
    printf("Filme: %s | Data: ", s.nomeFilme);
    mostrarData(s.dataFilme);
    printf(" | Hora: %02dh | Sala: %d\n", s.horaFilme, s.salaReservada.num_sala);
}


int lerInteiro()
{
    int n;
    while (scanf("%d", &n) != 1)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Entrada invalida. Digite um numero: ");
    }
    return n;
}

int mostrarMenu()
{
    int opcao;
    printf("\n========================================\n");
    printf("     SISTEMA DE CONTROLE DE CINEMA      \n");
    printf("========================================\n");
    printf("1. Listar todas as sessoes\n");
    printf("2. Comprar poltrona (Opcao 7.a)\n");
    printf("3. Cancelar compra de poltrona (Opcao 7.b)\n");
    printf("4. Sair\n");
    printf("Escolha uma opcao: ");
    opcao = lerInteiro();
    return opcao;
}

void listarSessoes(Sessao sessoes[])
{
    int i;
    printf("\n--- SESSOES ---\n");
    for (i = 0; i < NUM_SESSOES; i++)
    {
        printf("%d) ", i + 1);
        mostrarSessao(sessoes[i]);
    }
}

int escolherSessao(Sessao sessoes[])
{
    int escolha;
    listarSessoes(sessoes);
    printf("Escolha a sessao (1-%d): ", NUM_SESSOES);
    escolha = lerInteiro();
    if (escolha < 1 || escolha > NUM_SESSOES)
    {
        printf("Sessao invalida!\n");
        return -1;
    }
    return escolha - 1;
}

int escolherPoltrona()
{
    int escolha;
    printf("Escolha a poltrona (1 a %d, contando A1=1 ... A5=5, B1=6 ... C5=15): ", NUM_POLTRONAS);
    escolha = lerInteiro();
    return escolha - 1;
}

int main()
{
    int opcao, idx;

    Sessao sessoes[NUM_SESSOES];

    char *filmes[NUM_SESSOES] = {"Duna: Parte Dois", "Divertida Mente 2", "Oppenheimer", "Interestelar"};
    int horas[NUM_SESSOES] = {14, 16, 19, 21};
    int i;
    for (i = 0; i < NUM_SESSOES; i++)
    {
        Data d;
        Sala sala;
        cadastrarData(&d, 1, 9, 2026);
        inicializarSala(&sala, i + 1);
        cadastrarSessao(&sessoes[i], filmes[i], d, horas[i], sala);
    }

    do
    {
        opcao = mostrarMenu();
        switch (opcao)
        {
        case 1:
            listarSessoes(sessoes);
            for (i = 0; i < NUM_SESSOES; i++)
            {
                printf("\n>> Sessao %d: %s", i + 1, sessoes[i].nomeFilme);
                mostrarMapaSala(sessoes[i].salaReservada);
            }
            break;

        case 2: 
            idx = escolherSessao(sessoes);
            if (idx == -1)
                break;
            mostrarMapaSala(sessoes[idx].salaReservada);
            comprarPoltrona(&sessoes[idx], escolherPoltrona());
            mostrarMapaSala(sessoes[idx].salaReservada); 
            break;

        case 3: 
            idx = escolherSessao(sessoes);
            if (idx == -1)
                break;
            printf("Filme da sessao: %s\n", sessoes[idx].nomeFilme);
            mostrarMapaSala(sessoes[idx].salaReservada);
            cancelarCompra(&sessoes[idx], escolherPoltrona());
            mostrarMapaSala(sessoes[idx].salaReservada); 
            break;

        case 4:
            printf("Encerrando o sistema. Ate logo!\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 4);

    return 0;
}