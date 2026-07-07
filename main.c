/******************************************************************************************************
    Name :: Chandeesh K M
    Date :: 28/04/2026

    Description :: This code is the main menu for Address Book application in using 
    structure in C. Its has create, search, edit, delete, list contact and save to file
    function. In create function it used to store contact name,mobile  number, email-id.
    In search function used to search by name, phone number, email-id and display the 
    contact details. In edit function used to edit by name, phone number, email-id and
    update the contact. In list function it will display all contact details present. In 
    delete contact used to delete the contact detail. In saved to file function the contact
    will be saved into the file in text format.

*******************************************************************************************************/
#include <stdio.h>
#include "contact.h"
int main() 
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        printf("Enter your choice: ");
        choice=6;
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook); // Creating contact              
                break;
            case 2:
                searchContact(&addressBook); // Searching specific contact
                printf("Back to Main Menu\n");
                break;
            case 3:
                editContact(&addressBook);  // Editing specific contact
                break;
            case 4:
                deleteContact(&addressBook); // Deleting specific contact
                break;
            case 5:          
                listContacts(&addressBook); // List all conatct
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);  // Saving contact data to file
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
