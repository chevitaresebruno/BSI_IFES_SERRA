#include "./shared.c"

#ifndef MAIN_VIEW_AUTO_C
#define MAIN_VIEW_AUTO_C 0

Aluno* autoAddAluno(FILE* f)
{
    char nome[20];
    int matricula;
    double nota;

    fscanf(f, " %s", nome);
    fscanf(f, " %d", &matricula);
    getchar();
    fscanf(f, " %lf", &nota);
    getchar();

    return newAln(newStrCpt(20, nome), matricula, nota/100);
}

Aluno* autoGetAlunoMat(BinaryTreeAvl* bt, FILE* f)
{
    int matricula;
    Aluno* aux;
    Aluno* r;

    fscanf(f, " %d", &matricula);
    getchar();
    aux = getAlunoRandom(matricula);
    if(aux == NULL)
        return NULL;

    r = btSearch(bt, aux);
    alnFree(aux);
    return r;
}

Aluno* autoGetAlunoNome(BinaryTreeAvl* bt, FILE* f)
{
    char nome[20];
    String* s;
    Aluno* r;

    fscanf(f, " %s", nome);
    getchar();

    s = newStrCpt(20, nome);
    if(s == NULL)
        return NULL;
    
    r = btSearchBy(bt, s, alnCmpNome);
    strFree(s);

    return r;
}

Aluno* autoPopAlunoMat(BinaryTreeAvl* bt, FILE* f)
{
    int matricula;
    Aluno* aux;
    Aluno* r;

    fscanf(f, " %d", &matricula);
    aux = getAlunoRandom(matricula);
    if(aux == NULL)
        return NULL;

    r = btaPop(bt, aux);
    alnFree(aux);
    return r;   
}

Aluno* autoPopAlunoNome(BinaryTreeAvl* bt, FILE* f)
{
    char nome[20];
    String* s;
    Aluno* r;

    fscanf(f, " %s", nome);
    s = newStrCpt(20, nome);
    if(s == NULL)
        return NULL;

    r = batPopBy(bt, s, alnCmpNome);
    strFree(s);

    return r;
}

void mainViewAuto(BinaryTreeAvl** tree)
{
    int aux; /* option / numero de alunos */
    int i;
    Aluno* aln = NULL;
    SimpleLinkedQueue* q = NULL;
    FILE* f;
    BinaryTreeAvl* bt = *tree;

    f = fopen("./test/comandos.txt", "r");
    if(f == NULL)
        return;

    if(bt == NULL)
        goto MEMORY_ERROR_LABEL;

    while(1)
    {
        fscanf(f, " %d", &aux);

        switch (aux)
        {
            case 1:
                fscanf(f, " %d", &aux);
                for(i = 0; i < aux; i++)
                {
                    aln = autoAddAluno(f);
                    if(aln == NULL)
                        goto MEMORY_ERROR_LABEL;
                    btaAdd(bt, aln);
                }
                break;
            case 2:
                q = btWInOrder(bt);
                if(q == NULL)
                    break;
                slqForeach(q, printAlunoStatus);
                slqNFree(q);
                break;

            case 3:
                aln = autoGetAlunoMat(bt, f);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                    printAlunoStatus(aln);
                break;
            case 4:
                aln = autoGetAlunoNome(bt, f);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                    printAlunoStatus(aln);
                break;
            case 5:
                printf("\nEXIT\n");
                fclose(f);
                return;
            case 6:
                aln = autoPopAlunoMat(bt, f);
                if(aln == NULL)
                    printf("remerr: Aluno nao encontrado\n");
                else
                {
                    printf("Aluno Removido");
                    printAlunoStatus(aln);
                    alnFree(aln);
                }
                break;
            case 7:
                aln = autoPopAlunoNome(bt, f);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                {
                    printf("Aluno Removido: ");
                    printAlunoStatus(aln);
                    alnFree(aln);
                }
                break;
            case 8:
                construirArvore(tree);
                break;
            case 9:
                break;
            default:
                printf("Use somente os digitos 1, 2, 3, 4, 5, 6, 7, 8 ou 9.\n");
                break;
        }
    }

    MEMORY_ERROR_LABEL:
    fclose(f);
    btaFFree(bt, alnFree);
    if(q != NULL)
        slqNFree(q);

    printf("Memory Allocation Error\n");
}

#endif