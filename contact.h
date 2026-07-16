#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

void getInputToEditContact(char *, char *, char);
void getInputToCreateContact(char *, char *, char);
int isInputValid(char *, char, char*);
int isString(char*);
int isNumber(char*);
int isNumberUnique(AddressBook *addressBook, char* );
int isEmailValid(char*);
void printLine(int);
int compareByName(const void *, const void *);
int compareByPhone(const void *, const void *);
int compareByEmail(const void *, const void *);
void printContact(AddressBook *addressBook);
#endif
