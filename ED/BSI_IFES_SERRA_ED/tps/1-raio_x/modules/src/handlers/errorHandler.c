#include <stdlib.h>
#include <stdio.h>


typedef struct error
{
    int domain;
    int number;
} Error;


Error* buildError(int domain, int number) {
    Error* err = (Error*)malloc(sizeof(Error));

    if (err == NULL)
        return NULL;

    err->domain = domain;
    err->number = number;

    return err;
}


char* getErrorOutput(Error* err) {
    FILE* fptr;

    fptr = fopen(".\\errors_code\\Error01.txt", 'r');
    if(fptr == NULL)
        return NULL;

}