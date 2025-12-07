#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
# define QTD_LIVROS 50
# define QTD_USUARIOS 100
# define QTD_EMPRESTIMOS 200

typedef enum {
    DISPONIVEL,
    EMPRESTADO
} statusDisponibilidade;

typedef enum {
    ATIVO,
    DEVOLVIDO
} statusEmprestimo;

struct infoLivro {
    int codigo;
    char titulo[101];
    char autor[81];
    char editora[61];
    int ano_publicacao;
    int livros_disponiveis;
    int livros_emprestados;
    int totalLivros;
    statusDisponibilidade status;
    int qtdEmprestimos;
};

struct infoUsuario {
    int matricula;
    char nome[101];
    char curso[51];
    char telefone[16];
    char dataCadastro[12];
};

struct infoEmprestimo {
    int codigoEmprestimo;
    int codigoLivro;
    int matriculaUsuario;
    char dataEmprestimo[11];
    char dataDevolucao[11];
    statusEmprestimo status;
};

int totalLivros = 0;
int totalUsuarios = 0;
int totalEmprestimos = 0;

struct infoLivro acervo[QTD_LIVROS];
struct infoUsuario usuarios[QTD_USUARIOS];
struct infoEmprestimo emprestimos[QTD_EMPRESTIMOS];

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void carregarLivros() {
    FILE *arquivo = fopen("livros.txt", "r");

    if (arquivo == NULL) return;

    char linha[200];

    while (fgets(linha, sizeof(linha), arquivo)) {
        sscanf(linha, "%d;%[^;];%[^;];%[^;];%d;%d;%d;%d;%d;%d\n", &acervo[totalLivros].codigo,
               acervo[totalLivros].titulo,
               acervo[totalLivros].autor, acervo[totalLivros].editora, &acervo[totalLivros].ano_publicacao,
               &acervo[totalLivros].livros_disponiveis, &acervo[totalLivros].livros_emprestados,
               &acervo[totalLivros].totalLivros,
               &acervo[totalLivros].status, &acervo[totalLivros].qtdEmprestimos);

        totalLivros++;
    }
    fclose(arquivo);
}

void carregarUsuarios() {
    FILE *arquivo = fopen("usuarios.txt", "r");

    if (arquivo == NULL) return;

    char linha[200];

    while (fgets(linha, sizeof(linha), arquivo)) {
        sscanf(linha, "%d;%[^;];%[^;];%[^;];%[^;]\n", &usuarios[totalUsuarios].matricula, usuarios[totalUsuarios].nome,
               usuarios[totalUsuarios].curso, usuarios[totalUsuarios].telefone,
               usuarios[totalUsuarios].dataCadastro);

        totalUsuarios++;
    }
    fclose(arquivo);
}

void carregarEmprestimos() {
    FILE *arquivo = fopen("emprestimos.txt", "r");
    if (arquivo == NULL) return;

    char linha[100];
    while (fgets(linha, sizeof(linha), arquivo)) {
        sscanf(linha, "%d;%d;%d;%[^;];%[^;];%d\n", &emprestimos[totalEmprestimos].codigoEmprestimo,
               &emprestimos[totalEmprestimos].codigoLivro, &emprestimos[totalEmprestimos].matriculaUsuario,
               emprestimos[totalEmprestimos].dataEmprestimo, emprestimos[totalEmprestimos].dataDevolucao,
               &emprestimos[totalEmprestimos].status);

        totalEmprestimos++;
    }

    fclose(arquivo);
}

void inicializarSistema() {
    printf("Carregando sitema de dados...\n");
    carregarLivros();
    carregarUsuarios();
    carregarEmprestimos();
    printf("Sistema carregado!\n");
}

void dataAtual(char *data) {
    time_t segundos;
    time(&segundos);

    struct tm *dataAtual = localtime(&segundos);

    sprintf(data, "%02d/%02d/%d", dataAtual->tm_mday, dataAtual->tm_mon + 1, dataAtual-> tm_year + 1900);
}

struct tm cadastrarData() {
    struct tm data;
    int dia, mes, ano;

    scanf("%d %d %d", &dia, &mes, &ano);

    data.tm_mday = dia;
    data.tm_mon = mes - 1;
    data.tm_year = ano - 1900;
    data.tm_hour = 0;
    data.tm_min = 0;
    data.tm_sec = 0;
    data.tm_isdst = -1;

    if (mktime(&data) == -1) {
        printf("Error: não foi possível processar a data.");
    }
    return data;
}

void cadastrarDataEmprestimo(char *data, char *devolucao) {
    struct tm dataEmprestimo;
    dataEmprestimo = cadastrarData();
    strftime(data, 11, "%d/%m/%Y", &dataEmprestimo);

    dataEmprestimo.tm_mday += 7;

    mktime(&dataEmprestimo);
    strftime(devolucao, 11, "%d/%m/%Y", &dataEmprestimo);
}

void cadastrarLivro() {
    char *caminho = "livros.txt";
    FILE *arquivo;
    char disponibilidade[12];

    if (totalLivros < QTD_LIVROS) {
        limparBuffer();
        printf("Inciando cadastro do livro...\n");
        acervo[totalLivros].codigo = totalLivros + 1;

        printf("Titulo: ");
        fgets(acervo[totalLivros].titulo, 101, stdin);
        acervo[totalLivros].titulo[strcspn(acervo[totalLivros].titulo, "\n")] = '\0';

        printf("Autor: ");
        fgets(acervo[totalLivros].autor, 81, stdin);
        acervo[totalLivros].autor[strcspn(acervo[totalLivros].autor, "\n")] = '\0';

        printf("Editora: ");
        fgets(acervo[totalLivros].editora, 61, stdin);
        acervo[totalLivros].editora[strcspn(acervo[totalLivros].editora, "\n")] = '\0';

        printf("Ano de publicação: ");
        scanf("%d", &acervo[totalLivros].ano_publicacao);
        limparBuffer();
        do {
            printf("Livros disponíveis: ");
            scanf("%d", &acervo[totalLivros].livros_disponiveis);
            limparBuffer();

            if (acervo[totalLivros].livros_disponiveis <= 0)
                printf(
                    "O valor digitado não pode ser menor ou igual a 0\n");
        } while (acervo[totalLivros].livros_disponiveis <= 0);

        acervo[totalLivros].livros_emprestados = 0;
        acervo[totalLivros].qtdEmprestimos = 0;

        if (acervo[totalLivros].livros_disponiveis == 0) acervo[totalLivros].status = 1;
        else acervo[totalLivros].status = 0;

        acervo[totalLivros].totalLivros = acervo[totalLivros].livros_disponiveis + acervo[totalLivros].
                                          livros_emprestados;

        arquivo = fopen(caminho, "a");
        if (arquivo == NULL) {
            printf("Erro ao abrir o arquivo.");
        }

        fprintf(arquivo, "%d;%s;%s;%s;%d;%d;%d;%d;%d;%d\n", acervo[totalLivros].codigo, acervo[totalLivros].titulo,
                acervo[totalLivros].autor, acervo[totalLivros].editora, acervo[totalLivros].ano_publicacao,
                acervo[totalLivros].livros_disponiveis, acervo[totalLivros].livros_emprestados,
                acervo[totalLivros].totalLivros,
                acervo[totalLivros].status, acervo[totalLivros].qtdEmprestimos);

        if (acervo[totalLivros].status == 0)
            strcpy(disponibilidade, "Disponível");
        else
            strcpy(disponibilidade, "Emprestado");

        fclose(arquivo);

        printf("acervo salvo com sucesso!\n");
        printf("Código: %d\n", acervo[totalLivros].codigo);
        printf("Titulo: %s\n", acervo[totalLivros].titulo);
        printf("Autor: %s\n", acervo[totalLivros].autor);
        printf("Editora: %s\n", acervo[totalLivros].editora);
        printf("Ano de publicação: %d\n", acervo[totalLivros].ano_publicacao);
        printf("Total de livros: %d\n", acervo[totalLivros].totalLivros);
        printf("Livros disponíveis: %d\n", acervo[totalLivros].livros_disponiveis);
        printf("Livros empretados: %d\n", acervo[totalLivros].livros_emprestados);
        printf("Status: %s\n", disponibilidade);
        printf("Arquivo gravado em : %s\n", caminho);

        totalLivros++;
    } else printf("Sistema cheio, aumente o armazenamento ou apague algum registro para prosseguir");
}

void cadastrarUsuario() {
    char *caminho = "usuarios.txt";
    FILE *arquivo;

    limparBuffer();
    printf("Iniciando cadastro do usuário...");
    usuarios[totalUsuarios].matricula = totalUsuarios + 1;

    printf("Nome: ");
    fgets(usuarios[totalUsuarios].nome, 101, stdin);
    usuarios[totalUsuarios].nome[strcspn(usuarios[totalUsuarios].nome, "\n")] = '\0';

    printf("Curso: ");
    fgets(usuarios[totalUsuarios].curso, 51, stdin);
    usuarios[totalUsuarios].curso[strcspn(usuarios[totalUsuarios].curso, "\n")] = '\0';

    printf("Telefone: ");
    fgets(usuarios[totalUsuarios].telefone, 16, stdin);
    usuarios[totalUsuarios].telefone[strcspn(usuarios[totalUsuarios].telefone, "\n")] = '\0';

    dataAtual(usuarios[totalUsuarios].dataCadastro);
    // printf("Data cadastro: ");
    // fgets(usuarios[totalUsuarios].dataCadastro, 12, stdin);
    // usuarios[totalUsuarios].dataCadastro[strcspn(usuarios[totalUsuarios].dataCadastro, "\n")] = '\0';


    arquivo = fopen(caminho, "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.");
    }

    fprintf(arquivo, "%d;%s;%s;%s;%s\n", usuarios[totalUsuarios].matricula, usuarios[totalUsuarios].nome,
            usuarios[totalUsuarios].curso, usuarios[totalUsuarios].telefone,
            usuarios[totalUsuarios].dataCadastro);


    fclose(arquivo);


    printf("Usuário salvo com sucesso!\n");
    printf("Matricula: %d\n", usuarios[totalUsuarios].matricula);
    printf("Nome: %s\n", usuarios[totalUsuarios].nome);
    printf("Curso: %s\n", usuarios[totalUsuarios].curso);
    printf("Telefone: %s\n", usuarios[totalUsuarios].telefone);
    printf("Data cadastro: %s\n", usuarios[totalUsuarios].dataCadastro);
    printf("Arquivo gravado em : %s\n", caminho);
    totalUsuarios++;
}

void atualizarLivro(int idEmp, int op) {
    int codigo, anoPubli, livrosDisp, livrosEmp, qtdLivros, status, qtdEmp;
    char titulo[101], autor[81], editora[61], linha[360];

    FILE *arqOri = fopen("livros.txt", "r");
    FILE *arqTemp = fopen("temp.txt", "w");

    if (arqOri == NULL || arqTemp == NULL) {
        printf("Erro ao abrir os arquivos");
        return;
    }

    while (fgets(linha, sizeof(linha), arqOri) != NULL) {
        sscanf(linha, "%d;%[^;];%[^;];%[^;];%d;%d;%d;%d;%d;%d\n", &codigo, titulo,
               autor, editora, &anoPubli, &livrosDisp, &livrosEmp, &qtdLivros,
               &status, &qtdEmp);

        if (livrosDisp == 0) status = 1;

        if (emprestimos[idEmp - 1].codigoLivro == codigo) {
            if (op == 3)
                fprintf(arqTemp, "%d;%s;%s;%s;%d;%d;%d;%d;%d;%d\n", codigo, titulo, autor, editora, anoPubli,
                        livrosDisp - 1, livrosEmp + 1, qtdLivros, status, qtdEmp + 1);
            if (op == 4)
                fprintf(arqTemp, "%d;%s;%s;%s;%d;%d;%d;%d;%d;%d\n", codigo, titulo, autor, editora, anoPubli,
                        livrosDisp + 1, livrosEmp - 1, qtdLivros, status, qtdEmp);
        } else fprintf(arqTemp, "%s", linha);
    }
    fclose(arqOri);
    fclose(arqTemp);
    remove("livros.txt");
    rename("temp.txt", "livros.txt");
}

void realizarEmprestimo(int op) {
    char *caminho = "emprestimos.txt";
    FILE *arquivo = fopen(caminho, "a");
    int codLivro, acha, i, j, matriculaAluno;
    i = 0;
    acha = 0;

    do {
        i = 0;
        printf("Digite o código do livro ou 0 para voltar ao menu: ");
        scanf("%d", &codLivro);

        while (acha == 0 && i < totalLivros) {
            if (codLivro == acervo[i].codigo) {
                emprestimos[totalEmprestimos].codigoLivro = acervo[i].codigo;
                acha = 1;
            } else i++;
        }
        if (acha == 1) printf("Titulo: %s\nAutor: %s\n", acervo[i].titulo, acervo[i].autor);
        else printf("Código não registrado\n");
    } while (acha == 0 && codLivro != 0);
    if (codLivro == 0) {
        printf("Voltando para o menu principal...");
        return;
    }
    if (acervo[codLivro - 1].livros_disponiveis > 0) {
        acervo[codLivro - 1].status = 0;

        acha = 0;

        do {
            j = 0;
            printf("Digite a matrícula do aluno ou 0 para voltar ao menu principal: ");
            scanf("%d", &matriculaAluno);

            while (acha == 0 && j < totalUsuarios) {
                if (matriculaAluno == usuarios[j].matricula) {
                    emprestimos[totalEmprestimos].matriculaUsuario = matriculaAluno;
                    acha = 1;
                } else j++;
            }
            if (acha == 1) printf("Nome do usuário: %s\n", usuarios[matriculaAluno - 1].nome);
            else printf("Usuário não cadastrado.\n");
        } while (acha == 0 && matriculaAluno != 0);
        if (matriculaAluno == 0) {
            printf("Voltando para o menu principal...\n");
            return;
        }

        emprestimos[totalEmprestimos].codigoEmprestimo = totalEmprestimos + 1;
        printf("Digite a data do empréstimo (DD MM AAAA): ");
        cadastrarDataEmprestimo(emprestimos[totalEmprestimos].dataEmprestimo,
                                emprestimos[totalEmprestimos].dataDevolucao);
        emprestimos[totalEmprestimos].status = 0;


        fprintf(arquivo, "%d;%d;%d;%s;%s;%d\n", emprestimos[totalEmprestimos].codigoEmprestimo,
                emprestimos[totalEmprestimos].codigoLivro, emprestimos[totalEmprestimos].matriculaUsuario,
                emprestimos[totalEmprestimos].dataEmprestimo, emprestimos[totalEmprestimos].dataDevolucao,
                emprestimos[totalEmprestimos].status);

        atualizarLivro(emprestimos[totalEmprestimos].codigoEmprestimo, op);

        fclose(arquivo);
        printf("Emprestimo realizado com sucesso!\n");
        printf("Código do empréstimo: %d\n", emprestimos[totalEmprestimos].codigoEmprestimo);
        printf("Código do livro: %d\n", emprestimos[totalEmprestimos].codigoLivro);
        printf("Matricula do usuário: %d\n", emprestimos[totalEmprestimos].matriculaUsuario);
        printf("Data do empréstimo: %s\n", emprestimos[totalEmprestimos].dataEmprestimo);
        printf("Data devolução: %s\n", emprestimos[totalEmprestimos].dataDevolucao);
        printf("Arquivo gravado em : %s\n", caminho);
        totalEmprestimos++;
    } else printf("Livro indisponível para empréstimo\n");
}

void atualizarData(char *data) {
    struct tm dataTempStruct = {0};
    int dia, mes, ano;

    sscanf(data, "%d/%d/%d", &dia, &mes, &ano);
    dataTempStruct.tm_mday = dia + 7;
    dataTempStruct.tm_mon = mes - 1;
    dataTempStruct.tm_year = ano - 1900;

    mktime(&dataTempStruct);

    strftime(data, 11, "%d/%m/%Y", &dataTempStruct);
}

void atualizarEmprestimo(int idEmp, char *dataFim, int statusEmp) {
    int codEmprestimo, matriculaUsuario, codLivro, statusEmprestimo;
    char dataEmprestimo[11];
    char dataDevolucao[11];
    char linha[200];

    if (emprestimos[idEmp - 1].status == 1) {
        printf("Não é possível estender a data ou finalizar o emprestimo pois o mesmo já esta finalizado.");
        return;
    }

    FILE *arquivoOriginal = fopen("emprestimos.txt", "r");
    FILE *arquivoTemp = fopen("temp.txt", "w");

    if (arquivoOriginal == NULL || arquivoTemp == NULL) {
        printf("Erro ao abrir os arquivos;");
        return;
    }

    while (fgets(linha, sizeof(linha), arquivoOriginal) != NULL) {
        sscanf(linha, "%d;%d;%d;%[^;];%[^;];%d\n", &codEmprestimo, &codLivro, &matriculaUsuario, dataEmprestimo,
               dataDevolucao, &statusEmprestimo);

        if (idEmp == codEmprestimo) {
            if (statusEmp == 1) {
                fprintf(arquivoTemp, "%d;%d;%d;%s;%s;%d\n", codEmprestimo, matriculaUsuario, codLivro,
                        dataEmprestimo, dataFim, statusEmp);
            }
            if (statusEmp == 0) {
                atualizarData(dataFim);
                fprintf(arquivoTemp, "%d;%d;%d;%s;%s;%d\n", codEmprestimo, matriculaUsuario, codLivro,
                        dataEmprestimo, dataFim, statusEmp);
            }
        } else fprintf(arquivoTemp, "%s", linha);
    }

    fclose(arquivoOriginal);
    fclose(arquivoTemp);
    remove("emprestimos.txt");
    rename("temp.txt", "emprestimos.txt");
}

void finalizarEmprestimo(int op) {
    int codEmprestimo;
    int i, acha = 0;
    struct tm dataTemp;

    do {
        i = 0;
        printf("Digite o código do empréstimo ou 0 para encerrar a busca: ");
        scanf("%d", &codEmprestimo);

        while (i < totalEmprestimos && acha == 0) {
            if (codEmprestimo == emprestimos[i].codigoEmprestimo) {
                acha = 1;
            } else i++;
        }

        if (acha == 0) printf("Emprésitmo não encontrado.\n");
    } while (acha == 0 && codEmprestimo != 0);

    if (codEmprestimo == 0) printf("Voltando ao menu inicial..\n.");
    else {
        printf("Empréstimo encontrado!\nAluno: %s\nTitulo do livro: %s\n",
               usuarios[emprestimos[i].matriculaUsuario - 1].nome, acervo[emprestimos[i].codigoLivro - 1].titulo);
        if (emprestimos[codEmprestimo - 1].status == 1) {
            printf("O emprestimo já foi finalizado.\n");
            return;
        }
        printf("Digite a data da devolução (DD MM AAAA): ");
        dataTemp = cadastrarData();
        strftime(emprestimos[i].dataDevolucao, 11, "%d/%m/%Y", &dataTemp);
        atualizarEmprestimo(codEmprestimo, emprestimos[i].dataDevolucao, 1);
        atualizarLivro(codEmprestimo, op);
        printf("Emprestimo finalizado!\n");
    }
}

void filtroLivroCodigo() {
    int codLivro, i, acha;

    do {
        i = 0;
        acha = 0;
        printf("Digite o código do livro ou 0 para encerrar a busca: ");
        scanf("%d", &codLivro);

        while (i < totalLivros - 1 && acha == 0) {
            if (codLivro == acervo[i].codigo) {
                printf("Livro encontrado!\n"
                       "Código: %d\n"
                       "Titulo: %s\n"
                       "Autor: %s\n",
                       acervo[i].codigo, acervo[i].titulo, acervo[i].autor);
                acha = 1;
            } else i++;
        }
        if (acha == 0) printf("Não existe livro com esse código no acervo.\n");
    } while (codLivro != 0);
}

int comparaString(char *titulo, char *termo) {
    char copiaTitulo[101];
    char copiaTermo[101];
    int i = 0;

    while (titulo[i] != '\0' && i < 101) {
        copiaTitulo[i] = tolower(titulo[i]);
        i++;
    };
    copiaTitulo[i] = '\0';

    i = 0;
    while (termo[i] != '\0' && i < 101) {
        copiaTermo[i] = tolower(termo[i]);
        i++;
    };
    copiaTermo[i] = '\0';

    if (strstr(copiaTitulo, copiaTermo) != NULL) {
        return 1;
    } else return 0;
}

void filtroStringLivro(int numb) {
    char tBusca[101];
    int i = 0, acha = 0, filtrados = 0;
    char *filtro;

    limparBuffer();
    printf("Digite o termo para busca: ");
    fgets(tBusca, 101, stdin);
    tBusca[strcspn(tBusca, "\n")] = '\0';


    for (i; i < totalLivros; i++) {
        switch (numb) {
            case 2:
                filtro = acervo[i].titulo;
                break;
            case 3:
                filtro = acervo[i].autor;
                break;
            default:
                printf("Filtro indisponível");
        }
        if (comparaString(filtro, tBusca) == 1) {
            printf("Código: %d\n"
                   "Titulo: %s\n"
                   "Autor: %s\n"
                   "---------\n",
                   acervo[i].codigo, acervo[i].titulo, acervo[i].autor);
            acha = 1;
            filtrados++;
        }
    }
    if (acha == 1) printf("%d resultado(s) encontrados\n", filtrados);
    else printf("Nenhum resultado encontrado\n");
}

void pesquisarLivro() {
    int op;

    do {
        printf("Selecione o parametro para fazer a pesquisa do livro: \n"
            "1 - Pesquisa pelo código.\n"
            "2 - Pesquisa pelo titulo.\n"
            "3 - Pesquisa pelo autor. \n"
            "0 - Voltar ao menu principal.\n");
        scanf("%d", &op);

        switch (op) {
            case 0:
                printf("Voltando ao menu principal...\n");
                break;
            case 1:
                filtroLivroCodigo();
                break;
            case 2:
                filtroStringLivro(op);
                break;
            case 3:
                filtroStringLivro(op);
                break;
            default:
                printf("Opção inválida\n");
        }
    } while (op != 0);
}

void filtroUsuarioMatricula() {
    int id, acha = 0, i = 0;

    printf("Digite a matricula: ");
    scanf("%d", &id);

    while (acha == 0 && i < totalUsuarios) {
        if (id == usuarios[i].matricula) {
            printf("Matricula: %d\n"
                   "Nome: %s\n"
                   "Curso: %s\n"
                   , usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
            acha = 1;
        } else i++;
    }
    if (acha == 0) printf("Nenhum usuário encontrado");
}

void filtroUsuarioNome() {
    char tBusca[101];
    int acha = 0, i = 0, encontrados = 0;

    limparBuffer();
    printf("Digite o nome do usuário:");
    fgets(tBusca, 101, stdin);
    tBusca[strcspn(tBusca, "\n")] = '\0';

    for (i; i < totalUsuarios; i++) {
        if (comparaString(usuarios[i].nome, tBusca) == 1) {
            printf("Matricula: %d\n"
                   "Nome: %s\n"
                   "Curso: %s\n"
                   "-----------\n"
                   , usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
            acha = 1;
            encontrados++;
        }
    }

    if (acha == 1) printf("%d resultados encontrados\n", encontrados);
    else printf("Nenhum resultado encontrado\n");
}

void pesquisarUsuario() {
    int op;

    do {
        printf("Selecione o parametro para fazer a pesquisa do Usuário: \n"
            "1 - Pesquisa pela matricula.\n"
            "2 - Pesquisa pelo nome.\n"
            "0 - Voltar ao menu principal.\n");
        scanf("%d", &op);

        switch (op) {
            case 0:
                printf("Voltando ao menu principal...\n");
                break;
            case 1:
                filtroUsuarioMatricula();
                break;
            case 2:
                filtroUsuarioNome();
                break;
            default:
                printf("Opção inválida\n");
        }
    } while (op != 0);
}

void listarEmprestimosAtivos() {
    int i = 0, acha = 0, ativo = 0;

    for (i; i < totalEmprestimos; i++) {
        if (emprestimos[i].status == 0) {
            printf("Código Empréstimo: %d\nMatricula aluno: %d\nNome aluno: %s\nTitulo livro: %s\n-------------\n",
                   emprestimos[i].codigoEmprestimo, emprestimos[i].matriculaUsuario,
                   usuarios[emprestimos[i].matriculaUsuario - 1].nome, acervo[emprestimos[i].codigoLivro - 1].titulo);
            acha = 1;
            ativo++;
        }
    }
    if (acha == 1) printf("%d emprestimos ativos\n", ativo);
    else printf("Nenhum empréstimo ativo.\n");
}

void livrosMaisEmprestados() {
    int i, j;
    struct infoLivro maisEmprestado[totalLivros + 1];
    struct infoLivro temp;

    for (i = 0; i < totalLivros; i++) {
        maisEmprestado[i] = acervo[i];
    }

    for (i = 0; i < totalLivros; i++) {
        for (j = i + 1; j < totalLivros; j++) {
            if (maisEmprestado[i].qtdEmprestimos < maisEmprestado[j].qtdEmprestimos) {
                temp = maisEmprestado[i];
                maisEmprestado[i] = maisEmprestado[j];
                maisEmprestado[j] = temp;
            }
        }
    }
    printf("-----LIVROS_MAIS_EMPRESTADOS------\n");
    for (i = 0; i < totalLivros; i++) {
        printf("%dº lugar\n"
               "Titulo: %s\n"
               "Quantidade de empréstimos: %d\n", i + 1, maisEmprestado[i].titulo, maisEmprestado[i].qtdEmprestimos);
    }
}

void estenderEmprestimo() {
    int codEmp, acha = 0;
    do {
        printf("Digite o código do empréstimo ou 0 para encerrar a busca: ");
        scanf("%d", &codEmp);

        if (codEmp == emprestimos[codEmp - 1].codigoEmprestimo) {
            printf("Emprestimo encontrado!\n");
            acha = 1;
        }
    } while (codEmp != 0 && acha == 0);
    if (codEmp == 0) {
        printf("Voltando ao menu principal...");
        return;
    }

    if (emprestimos[codEmp - 1].status == 1) {
        printf("Não é possível estender o prazo de empréstimo, o livro já foi devolvido.\n");
        return;
    }
    printf("Data devolução: %s\n", emprestimos[codEmp - 1].dataDevolucao);
    atualizarEmprestimo(codEmp, emprestimos[codEmp - 1].dataDevolucao, emprestimos[codEmp - 1].status);
    printf("Data extendida: %s\n", emprestimos[codEmp - 1].dataDevolucao);
}

void funcoesAvancadas() {
    int op;
    printf("Funções avançadas\n");
    do {
        printf("1 - Livros mais emprestados.\n"
            "2 - Estender empréstimo.\n"
            "0 - Voltar para o menu principal\n");
        scanf("%d", &op);

        switch (op) {
            case 1:
                livrosMaisEmprestados();
                break;
            case 2:
                estenderEmprestimo();
                break;
            default:
                printf("Opção incorreta");
        }
    } while (op != 0);
}

int main(void) {
    int op;

    inicializarSistema();
    do {
        printf("Bem vindo ao sistema de gerenciamento da bilioteca, escolha o que deseja fazer: \n"
            "1 - Cadastrar acervo\n"
            "2 - Cadastrar usuário\n"
            "3 - Realizar empréstimo\n"
            "4 - Realizar devolução\n"
            "5 - Pesquisar livros\n"
            "6 - Pesquisar usuários\n"
            "7 - Listar emprestimos ativos\n"
            "8 - Funcionalidades avançadas\n"
            "0 - Encerrar programa\n");
        scanf("%d", &op);

        switch (op) {
            case 0:
                printf("Encerrando o programa...");
                break;
            case 1:
                cadastrarLivro();
                break;
            case 2:
                cadastrarUsuario();
                break;
            case 3:
                realizarEmprestimo(op);
                break;
            case 4:
                finalizarEmprestimo(op);
                break;
            case 5:
                pesquisarLivro();
                break;
            case 6:
                pesquisarUsuario();
                break;
            case 7:
                listarEmprestimosAtivos();
                break;
            case 8:
                funcoesAvancadas();
                break;
            default:
                printf("Opção inválida\n");
        }
    } while (op != 0);

    return 0;
}
