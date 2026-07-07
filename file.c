#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
    // Opening the file in write mode
    FILE *fp1=fopen("contacts.csv","w");
    if(fp1==NULL)
    {
        printf("ERROR IN OPENING FILE!!\n");
        return;
    }

    // Writing contact into the file
    fprintf(fp1,"#%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp1,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    // Closing the file
    fclose(fp1);
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    // Opening the file in Read only mode
    FILE *fp=fopen("contacts.csv","r");
    if(fp==NULL)
    {
        printf("ERROR IN OPENING FILE!!\n");
        return;
    }

    // Reading the contact from file
    fscanf(fp,"#%d\n",&addressBook->contactCount);
    for(int i=0;i<(addressBook->contactCount);i++)
    {
        fscanf(fp,"%[^,],%[^,],%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    // Closing the file
    fclose(fp);
}
