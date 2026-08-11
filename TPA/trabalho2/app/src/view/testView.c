#include "./mainViewAuto.c"


void testView()
{
    BinaryTree* bt = NULL;
    construirArvore(&bt);
    if(bt == NULL)
        return;
    mainViewAuto(&bt);
}

