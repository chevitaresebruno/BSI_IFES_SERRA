typedef struct patient
{
    int id;
    char* name;
    struct tm* birthdate;
} Patient;


Patient * patientAllocateMemory() {
    Patient* patient;
    patient = (Patient*)malloc(sizeof(Patient));

    if (patient == ((void*)0))
    {
        free(patient);
    }
    
    return patient;
} 


void errorHandller(int error_code) {
    switch (error_code)
    {
    case 1:
        /* code */
        break;
    
    default:
        break;
    }
}


int main() {
    return 0;
}
