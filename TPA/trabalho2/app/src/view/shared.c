#ifndef VIEW_SHARED_C
#define VIEW_SHARED_C 0


#include <stdio.h>
/* #include "./../../lib/inc/chs/BinaryTreeAvl.h" */
#include "./../../lib/src/chs/BinaryTreeAvl.c"
#include "./../controller/AlunoController.c"

void printAlunoStatus(void* aln)
{
    Aluno* a = (Aluno*)aln;
    if(alnValido(a) == false)
        return;

    printf("%d - %s - %.2f (%s)\n", alnGetMatricula(a), alnGetNome(a), alnGetNota(a), getAlunoStatus(a));
}

Aluno* addAluno(const int i)
{
    String* nome;
    int matricula;
    double nota;

    nome = newStr(20);
    if(nome == NULL)
        return NULL;

    printf("\nAluno%d nome: ", i);
    strScan(nome);
    printf("\nAluno%d matricula: ", i);
    scanf(" %d", &matricula);
    getchar();
    printf("\nAluno%d nota: ", i);
    scanf(" %lf", &nota);
    getchar();

    return newAln(nome, matricula, nota/100);
}

Aluno* getAlunoMat(BinaryTreeAvl* bt)
{
    int matricula;
    Aluno* aux;
    Aluno* r;

    scanf(" %d", &matricula);
    aux = getAlunoRandom(matricula);

    if(aux == NULL)
        return NULL;

    r = btSearch(bt, aux);
    alnFree(aux);
    return r;
}

Aluno* getAlunoNome(BinaryTreeAvl* bt)
{
    String* nome = newStr(20);
    Aluno* r;
    if(nome == NULL)
        return NULL;
    strScan(nome);

    r = btSearchBy(bt, nome, alnCmpNome);
    strFree(nome);

    return r;
}

Aluno* popAlunoMat(BinaryTreeAvl* bt)
{
    int matricula;
    Aluno* aux;
    Aluno* r;

    scanf(" %d", &matricula);
    aux = getAlunoRandom(matricula);
    if(aux == NULL)
        return NULL;

    r = btaPop(bt, aux);
    alnFree(aux);
    return r;   
}

Aluno* popAlunoNome(BinaryTreeAvl* bt)
{
    String* nome = newStr(20);
    Aluno* r;
    if(nome == NULL)
        return NULL;
    strScan(nome);

    r = batPopBy(bt, nome, alnCmpNome);
    strFree(nome);

    return r;
}

void construirArvore(BinaryTreeAvl** bt)
{
    FILE *arquivo;
    int matricula;
    char nome[20];
    double nota;
    Aluno* a;

    if(*bt != NULL)
        btaFFree(*bt, alnFree);

    *bt = newBTAvl(alnCmpAln);
    if(*bt == NULL)
        goto ERROR;


    arquivo = fopen("./test/arvore.txt", "r");
    if (arquivo == NULL)
    {
        printf("Erro de Acesso");
        return;
    }

    while (fscanf(arquivo, "%d %s %lf", &matricula, nome, &nota) == 3)
    {
        a = newAln(newStrCpt(20, nome), matricula, nota);
        if(a == NULL)
            goto ERROR;
        btaAdd(*bt, a);   
    }

    fclose(arquivo);
    printf("Arvore Criada.\n");
    return;
    ERROR:
        printf("Erro de Memória");
}
#endif