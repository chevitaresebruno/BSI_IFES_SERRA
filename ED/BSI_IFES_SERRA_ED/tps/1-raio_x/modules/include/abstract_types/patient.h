#ifdef PATIENT_H
#define PATIENT_H

typedef struct patient Patient;


Patient* create_patiente(int id, const char* name, struct tm* birthdate)

void destroyPatient(Patient* p)


int getPatientId(Patient* p)

const char getPatientName(Patient* p)

struct tm* getPatientBirthdate(Patient* p)

#endif
