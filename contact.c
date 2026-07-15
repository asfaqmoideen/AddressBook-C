#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
    
    printContact(addressBook);
    int option = 0;
    printf("Enter the field option to sort[press any key to skip]\n1.Name\t2.Phone\t3.Email\nOption : ");
    scanf("%d", &option);
    

    switch (option)
    {
    case 1:
        qsort(addressBook->contacts,addressBook->contactCount,sizeof(Contact),compareByName);
        printContact(addressBook);
        break;
    case 2:
        qsort(addressBook->contacts,addressBook->contactCount,sizeof(Contact),compareByPhone);
        printContact(addressBook);
        break;
    case 3:
        qsort(addressBook->contacts,addressBook->contactCount,sizeof(Contact),compareByEmail);
        printContact(addressBook);
        break;
    default:
        printf("Invalid Option ... Loading Main Menu");
        break;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    printf("Enter the details to add a contact to the address book:\n");
    getchar();

    getInputToCreateContact(addressBook->contacts[addressBook->contactCount].name, "Enter the name: ", 'n');

    char phone[100];
    do{
        getInputToCreateContact(phone, "Enter the phone number: ", 'p');
    }while(!isNumberUnique(addressBook, phone));

    strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);

    getInputToCreateContact(addressBook->contacts[addressBook->contactCount].email, "Enter the email: ", 'e');
    
    printf("A new conatact was added with name %s", addressBook->contacts[addressBook->contactCount].name);
    addressBook->contactCount++;
}

int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    printf("Enter any feilds to search the conatct [Name/Phone/e-mail] : ");
    char feild[100];  
    scanf("%99[^\n]",feild);

    for(int i = 0 ; i < addressBook->contactCount ; i++){
        
        if(strcmp(addressBook->contacts[i].email, feild) == 0  || strcmp(addressBook->contacts[i].phone, feild) == 0 || strcmp(addressBook->contacts[i].name, feild) == 0)
        {
            printf("Contact found !\n");
            printf("%d.\t%s\t%s\t%s\n",i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            return i;
        }
    }
    printf("Contact not found !");
    return 0;

}

void editContact(AddressBook *addressBook){

    int result = searchContact(addressBook);

    printf("Enter the details to edit:\n");
    getchar();
    
    getInputToEditContact(addressBook->contacts[result].name,  "Enter name [enter to skip]\n");
    getInputToEditContact(addressBook->contacts[result].phone, "Enter phone [enter to skip]\n");
    getInputToEditContact(addressBook->contacts[result].email, "Enter email [enter to skip]\n");
    
    printf("Contact Edited!");
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int result = searchContact(addressBook);

    for(int i = result; i <= addressBook->contactCount; i++){

        addressBook->contacts[i] = addressBook->contacts[i+1];
    }

    printf("Contact Deleted !");
    addressBook->contactCount--;

}


void getInputToEditContact(char *field, char *prompt){
    printf("%s", prompt);
    
    char temp[100];
    if(scanf("%[^\n]", temp) != 0){
        strcpy(field, temp);  
    }
    getchar();
}

void getInputToCreateContact(char *field, char *prompt, char mode){
    printf("%s", prompt);

    char temp[100];
    char errorMessage[100];

    while(1){
        if(scanf("%[^\n]", temp) == 0){
            printf("Value should not be empty!\n");
        }
        else if(!isInputValid(temp, mode, errorMessage)){
            printf("%s\n", errorMessage);
        }
        else{
            break;  
        }
        printf("%s", prompt); 
        getchar();            
    }

    strcpy(field, temp);
    getchar();
}

int isInputValid(char *feild, char mode, char* errorMessage){
    switch (mode)
    {
    case 'n':
        if(!isString(feild)){
            strcpy(errorMessage,"Entered value is not a proper name, please enter alphabets [a-z/A-Z]");
            return 0;
        }
        return 1;
        break;
    case 'p':
        if(!isNumber(feild)){
            strcpy(errorMessage,"Entered value is not a number, please enter proper digits [0-9]");
            return 0;
        }
        return 1;
        break;
    case 'e':
        if(!isEmailValid(feild)){
            strcpy(errorMessage,"Entered value does not have attributes of an e-mail, plesae have proper domain [@ex.com]");
            return 0;
        }
        return 1;
        break;
    default:
        return 0;
        break;
    }
}

int isString(char* feild){
    while(*feild != '\0'){
        if(! isalpha(*feild)  && *feild != ' ')
            return 0;
        feild++;
    }
    return 1;
}

int isNumber(char* feild){

    while(*feild != '\0'){
        if(!isdigit(*feild))
            return 0;
        feild++;
    }
    return 1;
}


int isEmailValid(char* feild){
    int atPosition = -1, dotPosition = -1, i = 0;
    while(feild[i] != '\0'){
        if(feild[i] == '@') atPosition = i;
        if(feild[i] == '.') dotPosition = i;
        i++;
    }
    return (atPosition != -1) && (dotPosition > atPosition); 
}

int isNumberUnique(AddressBook *addressBook, char* phone){

    for(int i = 0 ; i < addressBook->contactCount ; i++){  
        if(strcmp(addressBook->contacts[i].phone, phone) == 0){
                printf("Phone Number exists, please enter unique number !\n");
                return 0;
        }
    }
    return 1;
}

void printLine(int n){
    for(int i=0; i< n; i++){printf("-");}
    printf("\n");
}

int compareByName(const void *a, const void *b){
    Contact *ca = (Contact *)a;
    Contact *cb = (Contact *)b;
    return strcmp(ca->name, cb->name);
}
int compareByPhone(const void *a, const void *b){
    Contact *ca = (Contact *)a;
    Contact *cb = (Contact *)b;
    return strcmp(ca->phone, cb->phone);
}
int compareByEmail(const void *a, const void *b){
    Contact *ca = (Contact *)a;
    Contact *cb = (Contact *)b;
    return strcmp(ca->email, cb->email);
}


void printContact(AddressBook *addressBook){
    printLine(70);
    printf("%-*s%-*s%-*s%-*s\n",
        5,  "S.No",
        20,  "Name",
        15, "Phone",
        30, "Email");
    printLine(70);
    
    for(int i = 0; i < addressBook->contactCount; i++){
        printf("%-*d%-*s%-*s%-*s\n",
            5, i+1,
            20,  addressBook->contacts[i].name,
            15, addressBook->contacts[i].phone,
            30, addressBook->contacts[i].email);
    }
    printLine(70);
}