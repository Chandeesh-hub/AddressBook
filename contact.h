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
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
int checkname(char * str);
int resultname(char * str);
int checkphone(char *str,AddressBook addressBook,int flag);
int resultphone(char *str,AddressBook addressBook,int flag);
int resultmail(char * str,AddressBook addressBook,int flag);
int checkmail(char * str,AddressBook addressBook,int flag);
int checksearchname(char *str,AddressBook addressBook,int flag);
int checksearchphone(char * str,AddressBook addressBook);
int checksearchmail(char * str,AddressBook addressBook);
#endif
