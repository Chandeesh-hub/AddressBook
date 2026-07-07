#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
// #include "populate.h"
int array[100],k=0,set=1,found=1;

void listContacts(AddressBook *addressBook) 
{
    // Checking Address book is empty
    if(addressBook->contactCount==0)
    {
        printf("\n<-::CONTACT IS EMPTY::->\n");
        return;
    }

    // Printing the Contact List
    printf("\n|:::::::::::::::::::::::::::::::CONTACT  LIST::::::::::::::::::::::::::::::::::::|\n");
    printf("|%-5s | %-20s | %-15s | %-30s |\n", "SNO", "NAME", "MOBILE NUMBER", "EMAIL-ID");
    printf("|--------------------------------------------------------------------------------|\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("|%-5d | %-20s | %-15s | %-30s |\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("|--------------------------------------------------------------------------------|\n");

}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // Loading the contact details from file
    loadContactsFromFile(addressBook);
    
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */

    // Checking Address book is full
    if(addressBook->contactCount==100)
    {
        printf("\n<-::CONTACT IS FULL::->\n");
        return;
    }

    // Getting name,phonenumber,mail from user.
    char getname[50],getphone[20],getmail[50];
    printf("\n::Create Contact::\n");
    printf("Enter Contact name:");
    scanf(" %[^\n]",getname);

    // Checking name is valid or not
    resultname(getname);
    printf("Enter Contact Mobile Number:");
    scanf(" %[^\n]",getphone);

    // Checking phone number is valid or not
    resultphone(getphone,*addressBook,1);
    printf("Enter Contact E-mail ID:");
    scanf(" %[^\n]",getmail);
    
    // Checking Mail is valid or not
    if(resultmail(getmail,*addressBook,1))
    {
        // Copying name,phone,mail into addressbook->contact
        int i=addressBook->contactCount;
        strcpy(addressBook->contacts[i].name,getname);
        strcpy(addressBook->contacts[i].phone,getphone);
        strcpy(addressBook->contacts[i].email,getmail);
        addressBook->contactCount++;
        printf("\nContact Saved Suceessfully\n");
    }
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */

    // Checking Address book is empty
    if(addressBook->contactCount==0)
    {
        printf("\n<-::CONTACT IS EMPTY::->\n");
        return;
    }
    int choice;
    char newname[50];
    // To print option to search by name,number,mail
    do
    {
        printf("\n::Search Menu::\n");
        printf("1. Search by Contact Name\n");
        printf("2. Search by Contact Mobile\n");
        printf("3. Search by COntact E-mail ID\n");
        printf("4. Exit\n");
        printf("Enter the choice:");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1: printf("Enter Contact Name:");
                    scanf(" %[^\n]",newname);
                    int i=1;
                    // checking search name is valid or not
                    if(resultname(newname))
                    {
                        //Searching the name
                        int x=checksearchname(newname,*addressBook,0);

                        //Searching name is not present
                        if(x>addressBook->contactCount)
                        {
                            printf("<-Contact Not Found->\n");
                            found=1;
                        }
                        //Searching name is present with single/multiple name 
                        else if(x<=addressBook->contactCount)
                        {
                            k=0,found=0;
                            printf("\n|:::::::::::::::::::::::::::::::CONTACT  LIST::::::::::::::::::::::::::::::::::::|\n");
                            printf("|%-5s | %-20s | %-15s | %-30s |\n", "SNO", "NAME", "MOBILE NUMBER", "EMAIL-ID");
                            printf("|--------------------------------------------------------------------------------|\n");
                            while(x<=addressBook->contactCount)
                            {
                                array[k++]=x;
                                printf("|%-5d | %-20s | %-15s | %-30s |\n",i,addressBook->contacts[x].name,addressBook->contacts[x].phone,addressBook->contacts[x].email);
                                x=checksearchname(newname,*addressBook,x+1);
                                i++;
                            }
                            printf("|--------------------------------------------------------------------------------|\n");
                        }
                    }
                    else
                    {
                        printf("<-Contact Not Found->\n");
                        found=1;
                    }
                    break;
            case 2: printf("Enter Contact Mobile Number:");
                    scanf(" %[^\n]",newname);
                    i=1;
                    // checking search number is valid or not
                    if(resultphone(newname,*addressBook,0))
                    {
                        // Searching number
                        int x=checksearchphone(newname,*addressBook);
                        //Searching number is not present
                        if(x>addressBook->contactCount)
                        {
                            printf("<-Contact Not Found->\n");
                            found=1;
                        }

                        //Searching number is present
                        else
                        {
                            k=0,found=0;
                            array[k++]=x;
                            printf("\n|:::::::::::::::::::::::::::::::CONTACT  LIST::::::::::::::::::::::::::::::::::::|\n");
                            printf("|%-5s | %-20s | %-15s | %-30s |\n", "SNO", "NAME", "MOBILE NUMBER", "EMAIL-ID");
                            printf("|--------------------------------------------------------------------------------|\n");
                            printf("|%-5d | %-20s | %-15s | %-30s |\n",i,addressBook->contacts[x].name,addressBook->contacts[x].phone,addressBook->contacts[x].email);
                            printf("|--------------------------------------------------------------------------------|\n");
                        }
                    }
                    else
                    {
                        printf("<-Contact Not Found->\n");
                        found=1;
                    }
                    break;
            case 3: printf("Enter Contact Mail-Id:");
                    scanf(" %[^\n]",newname);
                    i=1;
                    //checking search mail is valid or not
                    if(resultmail(newname,*addressBook,0))
                    {
                        //Searching the mail
                        int x=checksearchmail(newname,*addressBook);
                        //Searching mail is not present
                        if(x>addressBook->contactCount)
                        {
                            printf("Contact Not Found\n");
                            found=1;
                        }
                        //Searching the mail is present
                        else
                        {
                            k=0,found=0;
                            array[k++]=x;
                            printf("\n|:::::::::::::::::::::::::::::::CONTACT  LIST::::::::::::::::::::::::::::::::::::|\n");
                            printf("|%-5s | %-20s | %-15s | %-30s |\n", "SNO", "NAME", "MOBILE NUMBER", "EMAIL-ID");
                            printf("|--------------------------------------------------------------------------------|\n");
                            printf("|%-5d | %-20s | %-15s | %-30s |\n",i,addressBook->contacts[x].name,addressBook->contacts[x].phone,addressBook->contacts[x].email);
                            printf("|--------------------------------------------------------------------------------|\n");
                        }
                    }
                    else
                    {
                        printf("<-Contact Not Found->\n");
                        found=1;
                    }
                    break;
            case 4: break;//To exit loop
            default:printf("Invalid Input!!\nTry again\n");
        }
    } while (choice!=4 && set);
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    //check Address book is empty
    if(addressBook->contactCount==0)
    {
        printf("\n<-::CONTACT IS EMPTY::->\n");
        return;
    }
    printf("\n::Display::");
    set=0;
    searchContact(addressBook);//Function calling for search option
    set=1;
    printf("\nSearch completed\n");

    label:
    //Check contact is found
    if(!found)
    {
        printf("Enter the serial number of contact to edit:");
        int serial,choice;
        char newname[50];
        scanf("%d",&serial);
        //Check its a valid serial number
        if(serial>0 && serial<=k)
        {
            //Run the loop to edit by name,mobile number,emailid
            do
            {
                printf("\n::Edit Menu::\n");
                printf("1. Edit by Name\n");
                printf("2. Edit by Mobile\n");
                printf("3. Edit by Email\n");
                printf("4. Exit\n");
                printf("\nEnter your choice:");
                scanf("%d",&choice);
                switch(choice)
                {
                    case 1: printf("Enter Contact name:");
                            scanf(" %[^\n]",newname);
                            //Check given name is valid
                            if(resultname(newname))
                            {
                                strcpy(addressBook->contacts[array[serial-1]].name,newname);
                                printf("Contact Updated Sucessfully!!\n\n");
                            }
                            else
                            {
                                printf("<-Contact Not Found->\n");
                            }
                            break;
                    case 2: printf("Enter Contact Mobile Number:");
                            scanf(" %[^\n]",newname);
                            //check given phone number is valid
                            if(resultphone(newname,*addressBook,1))
                            {
                                strcpy(addressBook->contacts[array[serial-1]].phone,newname);
                                printf("Contact Updated Sucessfully!!\n\n");
                            }
                            else
                            {
                                printf("<-Contact Not Found->\n");
                            }
                            break;
                    case 3: printf("Enter Contact E-mail ID:");
                            scanf(" %[^\n]",newname);
                            //check given mail id is valid
                            if(resultmail(newname,*addressBook,1))
                            {
                                strcpy(addressBook->contacts[array[serial-1]].email,newname);
                                printf("Contact Updated Sucessfully!!\n\n");
                            }
                            else
                            {
                                printf("<-Contact Not Found->\n");
                            }
                    case 4: printf("Back to Main Menu\n");
                            break;
                    default:printf("Invalid Input\nTry again\n");
                }
            } while (choice!=4);
        }
        else
        {
            printf("Invalid serial number\n");
            //Using goto function again asking for serial number input.
            goto label;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

    //check contact book is empty
    if(addressBook->contactCount==0)
    {
        printf("\n<-::CONTACT IS EMPTY::->\n");
        return;
    }
    printf("\n::Display::");
    set=0;
    searchContact(addressBook); // Function calling to search option
    set=1;
    printf("\nSearch completed\n");

    //if contact is found
    if(!found)
    {
        int serial;
        printf("Enter the serial number of contact to delete:");
        scanf("%d",&serial);

        // Check for valid serial number
        if(serial>0 && serial<=k)
        {
            //Confirmation to delete
            printf("Confirm to delete?(yes | no):");
            char str[3];
            scanf(" %[^\n]",str);
            if(strcmp(str,"no")==0)
            {
                printf("Back to Main Menu\n");
                return;
            }

            //Delete the contact
            int index=array[serial-1];
            while(index>=0 && index<addressBook->contactCount-1)
            {
                addressBook->contacts[index]=addressBook->contacts[index+1];
                index++;
            }
            addressBook->contactCount--;
            printf("\n:<-Contact Delected:->\n");
        }
        else
        {
            printf("Invalid serial number\n");
        }
    }

    //Confirmation to exit delete function
    printf("Do you want to exit?(yes | no):");
    char str[4];
    scanf(" %[^\n]",str);
    if(strcmp(str,"yes")==0)
    {
        printf("Back to Main Menu\n");
        return;
    }
    else
    {
        deleteContact(addressBook);
    }
}
int checkname(char * str)
{
    // To check Only alphabatic in Name
    int i=0;
    while(str[i])
    {
        if(!((str[i]>='A' && str[i]<='Z')|| (str[i]>='a' && str[i]<='z') || (str[i]==' ')))
        {
            return 1;
        }
        i++;
    }
    return 0;
}

// checking name is valid or not
int resultname(char * getname)
{
    int attempt=3;
    while(attempt)
    {
        // To check all condition for valid name
        int ret=checkname(getname);

        // Checking length of name is less than 4 character
        if(strlen(getname)<4)
        {
            printf("You have entered less than 4 character!\n");
            printf("You have %d attempt to change conctact name\n\n",attempt);
            printf("Enter Contact name:");
            scanf(" %[^\n]",getname);
        }

        // Checking all character is between 'a'-'z' and 'A'-'Z' only
        else if(ret)
        {
            printf("You have entered non-alphabatic character!\n");
            printf("You have %d attempt to change conctact name\n\n",attempt);
            printf("Enter Contact name:");
            scanf(" %[^\n]",getname);
        }
        else
        {
            return 1;
        }
        attempt--;
    }
    if(checkname(getname)) 
    {
        // If all the 3 attempt is invalid program exit
        printf("Too many wrong attempt\n::Program Terminated::\n");
        exit(1);
    }

    // valid name and return to create contact function
    return 1;
}

int checkphone(char * str,AddressBook addressBook,int flag)
{
    int i=0;
    // To check each charcter in string is between 0 to 9
    while(str[i])
    {
        if(!(str[i]>='0' && str[i]<='9'))
        {
            return 2;
        }
        i++;
    }

    // To Check 1st digit is between 6 to 9
    if(!(str[0]>='6' && str[0]<='9'))
    {
        return -1;
    }

    // To check unique number
    if(flag)
    {
        if(addressBook.contactCount)
        {
            int i=0;
            while(i<addressBook.contactCount)
            {
                if(strcmp(addressBook.contacts[i].phone,str)==0)
                {
                    return 10;
                }
                i++;
            }
        return 0;
        }
    }
    return 0;
}

// Checking phone number is valid or not
int resultphone(char *getphone,AddressBook addressBook,int flag)
{
    int attempt=3;
    while(attempt)
    {
        // To Check all condition for valid number
        int ret=checkphone(getphone,addressBook,flag);

        //To check all character is digit
        if(ret==2)
        {
            printf("You have entered non-digit of Mobile number!\n");
            printf("you have %d attempt to change contact Mobile number\n\n",attempt);
            printf("Enter contact Mobile Number:");
            scanf(" %[^\n]",getphone);
        }

        //To check phone number is 10 digit
        else if(strlen(getphone)!=10)
        {
            printf("You have not entered 10 digit of Mobile number!\n");
            printf("you have %d attempt to change contact Mobile number\n\n",attempt);
            printf("Enter contact Mobile Number:");
            scanf(" %[^\n]",getphone);
        }

        // To check number is starting from 6 to 9
        else if(ret==-1)
        {
            printf("You have not entered 6 to 9 as starting of Mobile number!\n");
            printf("You have %d attempt to change conctact Mobile number\n\n",attempt);
            printf("Enter Contact Mobile Number:");
            scanf(" %[^\n]",getphone);
        }

        // To check unique number in contact list
        else if(ret==10)
        {
            printf("You have entered an existing Mobile number!\n");
            printf("you have %d attempt to change contact Mobile number\n\n",attempt);
            printf("Enter contact Mobile Number:");
            scanf(" %[^\n]",getphone);
        }

        else
        {
            return 1;
        } 
        attempt--;
    }

    if(checkphone(getphone,addressBook,flag)) 
    {
        // If all the 3 attempt is invalid program exit
        printf("Too many wrong attempt\n::Program Terminated::\n");
        exit(1);
    }
    // valid phone number and return to create contact function
    return 1;
}

int checkmail(char * str,AddressBook addressBook,int flag)
{
    // To check 1st char is lowercase or not
    if(!(str[0]>='a' && str[0]<='z'))
    {
        return -1;
    }

    int i=0,c1=0,c2=0;
    while(str[i])
    {
        if(str[i]=='@')
        {
            c1++;
        }
        else if(str[i]=='.')
        {
            c2++;
        }
        // To check small character or number is present
        else if(!((str[i]>='a' &&str[i]<='z') || (str[i]>='0' && str[i]<='9')))
        {
            return 1;
        }
        i++;
    }

    // To find @ and . is present once in mail
    i=0;
    if(c1!=1 || c2!=1)
    {
        return 2;
    }

    // To find mail is less than 10char or not
    int a=strlen(str);
    if(a<10)
    {
        return -10;
    }

    // To find domain @XXXXX.com
    char *ptr=strchr(str,'@');
    int n=1,count=0;
    while(n)
    {
        if(*(ptr+n)=='.')
        {
            break;
        }
        n++;
        count++;
    }
    n=strlen(str);
    if((str[n-4]!='.' || str[n-3]!='c' || str[n-2]!='o' || str[n-1]!='m' || count<5))
    {
        return -2;
    }

    // To check unique mail id 
    if(flag)
    {
        i=0;
        while(i<addressBook.contactCount)
        {
            if(strcmp(addressBook.contacts[i].email,str)==0)
            {
                return 10;
            }
            i++;
        }
    }
    return 0;
}

// Check vaild Email id or not
int resultmail(char * getmail,AddressBook addressBook,int flag)
{
    int attempt=3;
    while(attempt)
    {
        // To Check all condition for valid mail
        int ret=checkmail(getmail,addressBook,flag);

        // To check 1st character is lowercase
        if(ret==-1)
        {
            printf("You have entered the 1st character as non lowercase\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        // To check all character is lowercase
        else if(ret==1)
        {
            printf("You have entered the non lowercase\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        // To check @ is present or not
        else if(!strchr(getmail,'@'))
        {
            printf("You have not entered '@' in mail\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        //To check . is present or not
        else if(!strchr(getmail,'.'))
        {
            printf("You have not entered '.' in mail\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        //To check mail have domain .com is presnt or not
        else if(!strstr(getmail,".com"))
        {
            printf("You have entered wrong domain need '.com'\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }
        
        // To check @ or . present more than once
        else if(ret==2)
        {
            printf("You have entered (@ or .) more than once\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        // To check domain has minimum 5 character
        else if(ret==-2)
        {
            printf("You have entered wrong domain minimum 5character(@XXXXX.com)\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        // To check mail have less than 10 character
        else if(ret==-10)
        {
            printf("You have entered less than 10 character\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }

        //To check unique mail id
        else if(ret==10)
        {
            printf("You have entered an existing mail-id\n");
            printf("you have %d attempt to change contact Email\n\n",attempt);
            printf("Enter contact Email:");
            scanf(" %[^\n]",getmail);
        }
        else
        {
            return 1;
        }
        attempt--;
    }
    if(checkmail(getmail,addressBook,flag)) 
    {
        // If all the 3 attempt is invalid program exit
        printf("Too many wrong attempt\n::Program Terminated::\n");
        exit(1);
    }
    // valid name and return to create contact function
    return 1;
}
int checksearchname(char *str,AddressBook addressBook,int flag)
{
    int i;
    for(i=flag;i<addressBook.contactCount;i++)
    {
        if(strcmp(str,addressBook.contacts[i].name)==0)
        {
            return i;
        }
    }
    return i;
}
int checksearchphone(char * str,AddressBook addressBook)
{
    int i=0;
    for(i=0;i<addressBook.contactCount;i++)
    {
        if(strcmp(str,addressBook.contacts[i].phone)==0)
        {
            return i;
        }
    }
    return i;
}
int checksearchmail(char * str,AddressBook addressBook)
{
    int i=0;
    for(i=0;i<addressBook.contactCount;i++)
    {
        if(strcmp(str,addressBook.contacts[i].email)==0)
        {
            return i;
        }
    }
    return i;
}