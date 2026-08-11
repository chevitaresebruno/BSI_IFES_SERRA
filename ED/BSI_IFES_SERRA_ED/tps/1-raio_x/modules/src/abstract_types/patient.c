#include <stdlib.h>
#include <time.h>


typedef struct patient
{
    int id;
    char* name;
    struct tm* birthdate;
} Patient;


Patient* patientAllocateMemory() {
    Patient* p;
    p = (Patient*)malloc(sizeof(Patient));
    
    return p;
} 


Patient* create_patiente(int id, const char* name, struct tm* birthdate) {
    Patient* p = patientAllocateMemory(); 

    if (p == NULL) {
        // MENSAGEM DE ERRO DE MEMÓRIA, A ESTRUTURA NÃO PODE SER ALOCADA
        return p;
    }

    p->id = id;
    p->name = name;
    p->birthdate = birthdate;

    return p;
}


void destroyPatient(Patient* p) {
    free(p);
}


int getPatientId(Patient* p) {
    return p->id;
}


const char getPatientName(Patient* p) {
    return p->name;
}


struct tm* getPatientBirthdate(Patient* p) {
    return p->birthdate;
}


/*
#define MALLOC_SIZE 100

struct vector{
    float* data;
    int size;
    int length;
};

typedef struct vector Vector;

enum flag{OK, ERRO_ALOCACAO_MEMORIA, ERRO_ESTUPIDO};
typedef enum flag Flag;

struct response{
    Vector* v;
    Flag f;
};

typedef struct response Response;

Response vector_init(int size){
    Response r;
    int _size = (size / MALLOC_SIZE);
    if(size % MALLOC_SIZE > 0)
        _size += MALLOC_SIZE;

    r.v->data = (float*) malloc(_size * sizeof(float));
    if(r.v->data == NULL){
        r.f = ERRO_ALOCACAO_MEMORIA;
        return r;
    }
    
    r.v->length = 0;
    r.v->size = _size;

    return r;
}


int main(){
    Response r;
    Vector* v;

    r = vector_init(100); // Inicialização as cegas
    if(r.f != OK){
        // tratamento aqui

        
    }
    v = r.v;

}
*/

