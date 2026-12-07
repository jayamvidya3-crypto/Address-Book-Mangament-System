#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"


void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
  int i;
    if(addressBook->contactCount == 0) {
        printf("No contacts found\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    for(i=0; i<addressBook->contactCount; i++)
    {
        printf("%d. Name: %s | Phone: %s | Email: %s\n",
            i,
            addressBook->contacts[i].name,
            addressBook->contacts[i].phone,
            addressBook->contacts[i].email);
    }
}
void initialize(AddressBook *addressBook) {
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
if(addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full\n");
        return;
    }
   char create_name[30],create_phonenumber[20],create_email[20];
    int len,i;
    printf("Enter the name: \n");
    scanf(" %[^\n]",create_name);
    getchar();
    for(i=0;create_name[i]!='\0';i++)
    {
        if(isdigit(create_name[i]))
        {
            printf("Invalid name\n");
            return ;
        }
    }
    printf("Enter phone number: \n");
    scanf("%s",create_phonenumber);
    getchar();
    len = strlen(create_phonenumber);
    if(len!=10)
    {
        printf("Invalid phone number\n");
        return ;
    }
    for(i=0;create_phonenumber[i]!='\0';i++)
    {
        if(!isdigit(create_phonenumber[i]))
        {
            printf("Invalid phone number\n");
            return ;
        }
    }
    printf("Enter the email: \n");
    scanf("%s",create_email);
    getchar();
    if((strchr(create_email,'@')==NULL) || (strchr(create_email,'.')==NULL))
    {
        printf("Invalid email\n");
        return ;
    }
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,create_name)==0)
        {
            printf("name is already existed\n");
            return ;
        }
        if(strcmp(addressBook->contacts[i].phone,create_phonenumber)==0)
        {
            printf("phonenumber is already existed\n");
            return ;
        }
        if(strcmp(addressBook->contacts[i].email,create_email)==0)
        {
            printf("email is already existed\n");
            return ;
        }
    }
    strcpy(addressBook->contacts[addressBook->contactCount].name,create_name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,create_phonenumber);
    strcpy(addressBook->contacts[addressBook->contactCount].email,create_email);
    addressBook->contactCount++;
    printf("Contact successfully added");
}

void searchContact(AddressBook *addressBook) 
{
     int option,found,i;
    char search_name[30],search_phonenumber[20],search_email[30];
    do
    {
        printf("\n1.name\n");
        printf("2.phonenumber\n");
        printf("3.email\n");
        printf("4.exit\n");
        printf("Enter the option: ");
        scanf("%d",&option);
        switch(option)
        {
            case 1 : 
                      found = 0;
                      printf("Enter the name: ");
                      scanf(" %[^\n]",search_name);
                      for(i=0;i<addressBook->contactCount;i++)
                      {
                      if(strstr(addressBook->contacts[i].name,search_name)!=NULL)
                      {
                        printf("Name : %s\n",addressBook->contacts[i].name);
                        printf("Phonenumber: %s\n",addressBook->contacts[i].phone);
                        printf("email: %s\n",addressBook->contacts[i].email);
                        found = 1;
                      }
                    }
                    if(found==0)
                    {
                        printf("name is not found\n");
                    }
                    break;
            case 2 : 
                     found = 0;
                     printf("Enter the phonenumber: \n");
                     scanf("%s",search_phonenumber);
                     for(i=0;i<addressBook->contactCount;i++)
                     {
                          if(strcmp(addressBook->contacts[i].phone, search_phonenumber) == 0)
                          {
                            printf("Name : %s\n",addressBook->contacts[i].name);
                            printf("Phonenumber: %s\n",addressBook->contacts[i].phone);
                             printf("email: %s\n",addressBook->contacts[i].email);
                             found = 1;
                             break;
                          }
                     }
                     if(found==0)
                     {
                        printf("Phonenumber is not found");
                     }
                     break;
            case 3: 
                   found = 0;
                   printf("Enter email: ");
                   scanf("%s",search_email);
                   for(i=0;i<addressBook->contactCount;i++)
                   {
                    if(strcmp(addressBook->contacts[i].email,search_email)==0)
                    {
                        printf("Name : %s\n",addressBook->contacts[i].name);
                        printf("Phonenumber: %s\n",addressBook->contacts[i].phone);
                        printf("email: %s\n",addressBook->contacts[i].email);
                        found = 1;
                        break;
                    }
                }
                    if(found==0)
                    {
                         printf("Email not found\n");
                    }
                    break;
            default : 
                    printf("Enter valid option\n");
        }
    }while(option!=4);
}
void editContact(AddressBook *addressBook) {
    int choice, ind, i, found;
    char new_name[30], new_phonenumber[20], new_email[50];
    if(addressBook->contactCount == 0) {
        printf("No contacts to edit\n");
        return;
    }
    listContacts(addressBook);

    printf("\nChoose field to edit:\n");
    printf("1. Name\n");
    printf("2. Phone number\n");
    printf("3. Email\n");
    printf("4.exit\n");

    scanf("%d", &choice);
    if(choice == 4) return;

    printf("Enter index to edit: ");
    scanf("%d", &ind);
    getchar(); 

    if(ind < 0 || ind >= addressBook->contactCount) {
        printf("Invalid index\n");
        return;
    }
    int updated = 0;
    switch(choice) {
        case 1: 
            printf("Enter new name: ");
            scanf(" %[^\n]", new_name);

        
            for(i = 0; new_name[i] != '\0'; i++) {
                if(isdigit(new_name[i])) {
                    printf("Invalid name\n");
                    return;
                }
            }
            strcpy(addressBook->contacts[ind].name, new_name);
            printf("Name updated successfully!\n");
            updated = 1;
            break;

        case 2: 
            printf("Enter new phone number: ");
            scanf("%s", new_phonenumber);
            if(strlen(new_phonenumber) != 10) {
                printf("Invalid phone number \n");
                return;
            }
            for(i = 0; i < 10; i++) {
                if(!isdigit(new_phonenumber[i])) {
                    printf("Invalid phone number\n");
                    return;
                }
            }
            strcpy(addressBook->contacts[ind].phone, new_phonenumber);
            printf("Phone updated successfully!\n");
            updated = 1;
            break;

        case 3: 
            printf("Enter new email: ");
            scanf("%s", new_email);
            getchar();
            if((strchr(new_email, '@') == NULL) || (strchr(new_email, '.') == NULL)) {
                printf("Invalid email format\n");
                return;
            }
            strcpy(addressBook->contacts[ind].email, new_email);
            printf("Email updated successfully!\n");
            updated = 1;
            break;
        default:
            printf("Invalid choice\n");
    }
    if(updated) {
        saveContactsToFile(addressBook);
        printf("Changes saved to file\n");
    }
}
    
void deleteContact(AddressBook *addressBook)
{
    char ch;
      int del_ind,i;
      if(addressBook->contactCount == 0) {
       printf("No contacts to delete\n");
        return;
    }
    printf("Do you want to delete (y/n): \n");
    scanf(" %c",&ch);
    getchar();
    if(ch == 'y' || ch == 'Y') 
    {
        listContacts(addressBook); 
        printf("Enter which index to delete: ");
        scanf("%d", &del_ind);
        getchar();
        if(del_ind < 0 || del_ind >= addressBook->contactCount) {
            printf("Invalid index\n");
            return;
        }
        for(i = del_ind; i < addressBook->contactCount - 1; i++)
        {
           addressBook->contacts[i] = addressBook->contacts[i+1]; 
        }
        addressBook->contactCount--;
        saveContactsToFile(addressBook);
        printf("Contact deleted successfully\n");
         }
    else {
        printf("Deletion cancelled\n");
      }
    }