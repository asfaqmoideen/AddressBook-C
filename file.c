#include <stdio.h>
#include "file.h"



/// @brief Saves the contacts to  the file by using FILE write operations
/// @param addressBook 
void saveContactsToFile(AddressBook *addressBook) {
    
    FILE *file;

    file = fopen("contacts.csv", "w");
    if(file == NULL){         
        printf("Error opening file!\n");
        return;
    }

    fprintf(file, "%d\n", addressBook->contactCount);

    for(int i = 0; i < addressBook->contactCount ; i++){

        fprintf(file, "%d,%s,%s,%s\n", i+1, addressBook->contacts[i].name, 
            addressBook->contacts[i].phone, addressBook->contacts[i].email);

    }

    fclose(file);           
}

/// @brief Loads the conacts from the file using FILE read operations
/// @param addressBook 
void loadContactsFromFile(AddressBook *addressBook) {
      
    FILE *file;

    file = fopen("contacts.csv", "r");
    if(file == NULL){         
        printf("Error opening file!\n");
        return;
    }

    fscanf(file, "%d\n", &addressBook->contactCount);
    printf("Loaded %d Contacts \n", addressBook->contactCount);
    for(int i = 0; i < addressBook->contactCount; i++){

        fscanf(file, "%*[^,],%[^,],%[^,],%[^\n]", addressBook->contacts[i].name, 
            addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }

    fclose(file);


}
