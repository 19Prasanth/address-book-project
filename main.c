/*
    Name : Prasanth R
    Date : 4/05/2026
    description : 

ADDRESSBOOK 

1.This program implements an Address Book system to manage contacts efficiently.
2.It allows users to create, search, edit, delete, and list contact details.
3.Each contact includes a validated name, phone number, and email address.
4.The program ensures data integrity using input validation and duplicate checks.
5.All contact data is stored in a file and loaded when the program starts.
6.A menu-driven interface is used to perform operations until the user exits.

*/

#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice; 
    AddressBook addressBook;
    initialize(&addressBook); // function call 
    loadContactsFromFile(&addressBook);

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        // printf("7. Exit\n");
        
        int result;
         printf("Enter your choice: ");
         result = scanf("%d", &choice);

        if (result != 1)
    {
        printf("Enter correct choice (1 to 6 only)\n");
        while (getchar() != '\n'); // clear buffer
        continue;
    }
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
                listContacts(&addressBook);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
