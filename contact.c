#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


/**
 * @brief Prints the Contacts list in the AddressBook Contacts List
 * Asks user to provide option to sort either name, phone or e-mail, 
 * Prints the sorted Contacts list(the orginal araay will be edited)
 * [Works with qsort and its User defined helper funtion].
 * @param addressBook The Main struct AddressBook
 */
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
        printf("Invalid Option ... Loading Main Menu\n\n");
        break;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/// @brief Initialises the AddressBook struct by calling the loadContactsFromFile(addressBook) funtion with addressBoook instance as paramerter
/// @param addressBook 
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
   // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

/// @brief Saves and exits the program by calling the saveContactsToFile(addressBook) funtion with addressBoook instance as paramerter
/// @param addressBook 
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


/// @brief Creates a new conatct with the help of Validation functions with feild specific businees logics 
/// @param addressBook 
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


/// @brief iterates through the addressBoook's contacts array and find the conatct that matches with any of the feild. Same validation funtions are called here
/// @param addressBook 
/// @return the index value of the found conatact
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


/// @brief Updates the conact based on the user's feild selection, user can either enter new value or skip the feild by pressing enter 
/// @param addressBook 
void editContact(AddressBook *addressBook){

    int result = searchContact(addressBook);

    if(!result){
        return; 
    }
    printf("Enter the details to edit:\n");
    getchar();
    
    getInputToEditContact(addressBook->contacts[result].name,  "Enter name [enter to skip]\n", 'n');
    

    char phone[100] = "";

    getInputToEditContact(phone, "Enter phone [Enter to skip]\n", 'p');

    if (strlen(phone) != 0 && isNumberUnique(addressBook, phone))
    {
        strcpy(addressBook->contacts[result].phone, phone);
    }

    getInputToEditContact(addressBook->contacts[result].email, "Enter email [enter to skip]\n", 'e');
    
    printf("Contact Edited!");
}

/// @brief Updates the conact based on the user's input of feilds to search
/// @param addressBook 
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int result = searchContact(addressBook);

    if(!result){
        return; 
    }

    printf("Are you sure to delete the conatct ? [Y]es / [N]o : ");
    char option;
    scanf(" %c", &option);
    if(option == 'y' || option == 'Y'){

        for(int i = result; i <= addressBook->contactCount; i++){
    
            addressBook->contacts[i] = addressBook->contacts[i+1];
        }
    
        printf("Contact Deleted !");
        addressBook->contactCount--;
        return;
    }

    printf("User cancelled the operation");

}


/// @brief Gets the user input if valid inputs are entered, if user presses enter it skips to get input
/// @param field the address of the feild that needs to be filled with validated input
/// @param prompt message printed before getting the user input
/// @param mode the feild whcih needs to be get input which all feilds have specific validation logic funtions 
void getInputToEditContact(char *field, char *prompt, char mode){
    char temp[100];
    char errorMessage[100];

    printf("%s", prompt); 
    while(1){
        int count = scanf("%[^\n]", temp);
        getchar();                         
        
        if(count == 0){
            break;                          
        }
        else if(isInputValid(temp, mode, errorMessage)){
            strcpy(field, temp);
            break;                        
        }
        else{
            printf("%s\n", errorMessage);
            printf("%s", prompt);          
        }
    }
}

/// @brief Gets the user input if valid inputs are entered, if user presses invalid input it asks again
/// @param field the address of the feild that needs to be filled with validated input
/// @param prompt message printed before getting the user input
/// @param mode the feild whcih needs to be get input which all feilds have specific validation logic funtions 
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


/// @brief validates the input based on the mode selected, fills the error message, fills the field if input is valid
/// @param feild the specific feils either name phone or email
/// @param mode n - Name , p - Phone, e-Email
/// @param errorMessage message to be printed when the input is invalid
/// @return true (1) if input is valid, false (0) if not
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


/// @brief validates the entered srting conatains only alphabets
/// @param feild string that needs to be validated
/// @return 1 if valid, 0 if not
int isString(char* feild){
    while(*feild != '\0'){
        if(! isalpha(*feild)  && *feild != ' ')
            return 0;
        feild++;
    }
    return 1;
}

/// @brief validates the entered srting conatains only number
/// @param feild string that needs to be validated
/// @return 1 if valid, 0 if not
int isNumber(char* feild){

    while(*feild != '\0'){
        if(!isdigit(*feild))
            return 0;
        feild++;
    }
    return 1;
}

/// @brief validates the entered srting conatains attributes of an e-mail address
/// @param feild string that needs to be validated
/// @return 1 if valid, 0 if not
int isEmailValid(char* feild){
    int atPosition = -1, dotPosition = -1, i = 0;
    while(feild[i] != '\0'){
        if(feild[i] == '@') atPosition = i;
        if(feild[i] == '.') dotPosition = i;
        i++;
    }
    return (atPosition != -1) && (dotPosition > atPosition); 
}

/// @brief validates the entered srting conatains unique phonenumber by iterating  throgh the addressbook array
/// @param feild string that needs to be validated
/// @param addressBook The main struct addressBook
/// @return 1 if valid, 0 if not
int isNumberUnique(AddressBook *addressBook, char* phone){

    if(strlen(phone) == 0){
        return 0;
    }
    for(int i = 0 ; i < addressBook->contactCount ; i++){  
        if(strcmp(addressBook->contacts[i].phone, phone) == 0){
                printf("Phone Number exists, please enter unique number !\n");
                return 0;
        }
    }
    return 1;
}


/// @brief prints '-' for n numbter of times and ends with new line
/// @param n number of '-' needs to be printed
void printLine(int n){
    for(int i=0; i< n; i++){printf("-");}
    printf("\n");
}


/// @brief helper function for qsort 'sorting by name' 
/// @param a char1
/// @param b char2
/// @return strcmp of char 1 and char 2
int compareByName(const void *a, const void *b){
    Contact *ca = (Contact *)a;
    Contact *cb = (Contact *)b;
    return strcmp(ca->name, cb->name);
}

/// @brief helper function for qsort 'sorting by phone' 
/// @param a char1
/// @param b char2
/// @return strcmp of char 1 and char 2
int compareByPhone(const void *a, const void *b){
    Contact *ca = (Contact *)a;
    Contact *cb = (Contact *)b;
    return strcmp(ca->phone, cb->phone);
}

/// @brief helper function for qsort 'sorting by email' 
/// @param a char1
/// @param b char2
/// @return strcmp of char 1 and char 2
int compareByEmail(const void *a, const void *b){
    Contact *ca = (Contact *)a;
    Contact *cb = (Contact *)b;
    return strcmp(ca->email, cb->email);
}



/// @brief Prints the address books contact list in a space seperated manner. 
/// @param addressBook main struct AddressBook 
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