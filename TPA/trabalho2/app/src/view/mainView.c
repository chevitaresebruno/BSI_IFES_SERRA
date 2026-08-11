#include "./mainViewAuto.c"


void mainView()
{
    int aux; /* option / numero de alunos */
    int i;
    Aluno* aln = NULL;
    BinaryTreeAvl* bt = NULL;
    SimpleLinkedQueue* q = NULL;

    bt = newBTAvl(alnCmpAln);
    if(bt == NULL)
        goto MEMORY_ERROR_LABEL;

    printf("Selecione uma das opcoes:\n\t1 - Adicionar Alunos;\n\t2 - Exibir Resultados (Ordenar Por Matricula);\n\t3 - Buscar Aluno (Matricula); \n\t4 - Buscar Aluno (Nome);\n\t5 - Sair;\n\t6 - Remover (Nome);\n\t7 - Remover (Matricula);\n\t8 - Gerar Arvore por Arquivo; e\n\t9 - Executar Comandos por Arquivo\n");
    while(1)
    {
        scanf(" %d", &aux);

        switch (aux)
        {
            case 1:
                printf("\nNumero de Alunos: ");
                scanf(" %d", &aux);
                for(i = 0; i < aux; i++)
                {
                    aln = addAluno(i);
                    if(aln == NULL)
                    {
                        printf("Erro de memoria. Os alunos anteriores foram inseridos.");
                        break;
                    }
                    btaAdd(bt, aln);
                }
                break;
            case 2:
                q = btWInOrder(bt);
                if(q == NULL)
                    break;
                slqForeach(q, printAlunoStatus);
                slqNFree(q);
                printf("Altura da Árvore: %d\n", btHeight(bt));
                break;

            case 3:
                aln = getAlunoMat(bt);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                    printAlunoStatus(aln);
                break;
            case 4:
                aln = getAlunoNome(bt);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                    printAlunoStatus(aln);
                break;
            case 5:
                return;
            case 6:
                aln = popAlunoNome(bt);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                {
                    printf("Aluno Removido: ");
                    printAlunoStatus(aln);
                    alnFree(aln);
                }
                
                break;
            case 7:
                aln = popAlunoMat(bt);
                if(aln == NULL)
                    printf("Aluno nao encontrado\n");
                else
                {
                    printf("Aluno Removido");
                    printAlunoStatus(aln);
                    alnFree(aln);
                }
                break;
            case 8:
                construirArvore(&bt);
                break;
            case 9:
                mainViewAuto(&bt);
                break;
            default:
                printf("Use somente os digitos 1, 2, 3, 4, 5, 6, 7, 8 ou 9.\n");
                break;
        }
    }

    MEMORY_ERROR_LABEL:
    btaFFree(bt, alnFree);
    if(q != NULL)
        slqNFree(q);

    printf("Memory Allocation Error\n");
}

