#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"

int my_strlen(const char *str)
{
    int count = 0;
    while(str[count] != '\0') 
    count++;
    return count;
}
// Name Validation.
int isValidName(const char *name)
{
    if(my_strlen(name) < 3) return 0;                                              //Invalid
    return 1;                                                                      // if the name charcter is greater than 3 return 1 mwans valid 
}
//number validation.
int isValidPhoneNo(const char *phone)
{
    if(my_strlen(phone) != 10)
    return 0;
    for(int i = 0; phone[i] != '\0'; i++) {
        if(phone[i] < '0' || phone[i] > '9')
        return 0;           //means not a gigit
    }
    return 1;
}

//email validation.
int isValidEmail(const char *email)
{
     int start = strlen(email) - 10;
     if(start < 1)
     return 0;          // so there is nothing before @gmail.com that is invalid.
     if(strcmp(email + start, "@gmail.com") != 0)
     return 0;
     for(int i = 0; i < start; i++)
     {
        char temp = email[i];
        if((temp >= 'a' && temp <= 'z') || (temp >= '0' && temp <= '9'))
        return 1;
     }
     return 0;
}

int isDuplicateEmail(AddressBook *adressbook, const char *email)
{
    for(int i = 0; i < adressbook -> contactCount; i++)
    {
        if(strcmp(adressbook -> contacts[i].email, email) == 0)
        return 1;
    }
    return 0;
}

int isDuplicateName(AddressBook *adressbook, const char *name)
{
    for(int i = 0; i < adressbook ->contactCount; i++)
    {
        if(strcmp(adressbook->contacts[i].name, name) == 0)
        return 1;
    }
    return 0;
}

int isDuplicatePhone(AddressBook *adressbook, const char *phone)
{
    for(int i = 0; i <adressbook ->contactCount; i++)
    {
        if(strcmp(adressbook->contacts[i].phone, phone) == 0)
        return 1;
    }
    return 0;
}

//for deleting the contact.
int findContactName(AddressBook *adressbook, const char *name)
{
    for(int i = 0; i < adressbook->contactCount; i++)
    {
        if(strcasecmp(adressbook->contacts[i].name, name) == 0)
        return i;
    }
    return -1;
}


//print the all the saved contacts.
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    if(addressBook ->contactCount == 0)
    {
    printf("No Contact found !\n");
    return;
    }
    printf("\n%-5s %-20s %-15s %s\n", "No", "Name", "Phone_Number", "Email");
    for(int i = 0; i < addressBook ->contactCount; i++)
    {
        printf("%-5d %-20s %-15s %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }   
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook);                                    // Save contacts to file
    exit(EXIT_SUCCESS);                                                 // Exit the program
}


void createContact(AddressBook *addressBook)
{
   // printf("count: %d\n", addressBook->contactCount);
    //Name Validation...
	char name[50];   
    printf("Enter the Name:\n"); 
    //printf("Length = %d\n", my_strlen(name));  
    int attempt = 0;
    while(attempt < 3)
    {
    scanf(" %[^\n]",name);  
    if(!isValidName(name))
    printf("Invalid name.\n");
    else if(isDuplicateName(addressBook, name))
    printf("contact name already exists\n");
    else
    break;
    attempt++;
    if(attempt < 3)
    printf("Enter the valid name\n");
    }
    if(attempt == 3)
    {
    printf("limit Exeed\n");
    return;
    }
    printf("Name validated :%s\n", name);
    
    //phone Validation
    char number[20];
    attempt = 0;
    printf("enter the Phone Number: \n");
    while(attempt < 3)
    {
    scanf(" %19[^\n]", number);
    if(!isValidPhoneNo(number))
    printf("Invalid phone number.\n");
    else if(isDuplicatePhone(addressBook, number))
    printf("phone number already exists\n");
    else
    break;
    attempt++;
    if(attempt < 3)
    printf("Enter the Valid Phone Number\n");
    }
    if(attempt == 3)
    {
        printf("Limit exeed\n");
        return;
    }
    printf("Phone Number Validated.%s\n", number);
    //email validation
    char email[50];
    attempt = 0;
    printf("Enter the Email.\n");
    while(attempt < 3)
    {
        scanf(" %[^\n]", email);
        if(!isValidEmail(email))
        printf("Invalid email adress.\n");
        else if(isDuplicateEmail(addressBook, email))
        printf("Email adress is Validated.%s\n", email);
        else
        break;
        attempt++;
        if (attempt < 3)
        printf("Enter the Valid email adress\n");
    }
    if(attempt == 3)
    {
        printf("limit exeed\n");
        return;
    }
    printf("Email adress is Validated.%s\n", email);

    // save the contact details in adrssbook
    int C_count = addressBook -> contactCount;
    strcpy(addressBook ->contacts[C_count].name, name);
    strcpy(addressBook ->contacts[C_count].phone, number);
    strcpy(addressBook ->contacts[C_count].email, email);
    addressBook ->contactCount++;
    printf("Contact details are saved.\n");
} 

void searchContact(AddressBook *addressBook) 
{
    int choice;
    char option[30];
    int found = 0;
    printf("\n Search by:\n1. Name\n2. Phone_Number\n3. Email\n");
    scanf("%d", &choice);
    if(choice < 1 || choice > 3)
    {
        printf("Choose the valid Choice!\n");
        return;
    }
    printf("Search by the choice\n");
    scanf(" %[^\n]", option);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;
        switch (choice)
        {
        case 1:
            match = (strcasecmp(addressBook->contacts[i].name, option) == 0);
            break;
        case 2:
            match = (strcmp(addressBook->contacts[i].phone, option) == 0);
            break;
        case 3:
            match = (strcmp(addressBook->contacts[i].email, option) == 0);
        }
    if(match)
    {
        found = 1;
        printf("Contact Found.\n");
        printf("%s  %s  %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    }
    }
    if(!found)
    printf("Contact not found.\n");
}

void editContact(AddressBook *addressBook)
{
	int choice;
    char option[30];

    printf("Enter the name of the contact to Edit.\n");
    scanf(" %[^\n]", option);

    int position = findContactName(addressBook, option);
    if(position == -1)
    {
        printf("Contact not found.\n");
        return;
    }
    printf("Edit: \n1. Name\n2. Phone Number\n3. Email\n");
    scanf("%d", &choice);
    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice!\n");
        return;
    }
    switch (choice)
    {
    case 1:
        if(choice == 1)
        {
            printf("enter the new name\n");
            scanf(" %[^\n]", option);
            if(!isValidName(option) || isDuplicateName(addressBook, option))
            printf("name already exists or Invalid name\n");
            else
            {
                strcpy(addressBook->contacts[position].name, option);
                printf("name updated\n");
            }
            break;
        }

        case 2:
        if(choice == 2)
        {
            printf("enter the new number\n");
            scanf(" %[^\n]", option);
            if(!isValidPhoneNo(option) || isDuplicatePhone(addressBook, option))
            printf("number already exists\n");
            else
            {
                strcpy(addressBook->contacts[position].phone, option);
                printf("phone number updated\n");
            }
            break;
        }
        case 3:
        if(choice == 3)
        {
            printf("enter the new mail ID\n");
            scanf(" %[^\n]", option);
            if(!isValidEmail(option) || isDuplicateEmail(addressBook, option))
            printf("mail ID already exists\n");
            else
            {
                strcpy(addressBook->contacts[position].email, option);
                printf("mail ID  updated\n");
            } 
            break;
        }
    }
}

void deleteContact(AddressBook *addressBook)
{
    char confirm[10];
    char delete[30];

	  printf("Enter the name of the contact to delete\n");
      scanf(" %29[^\n]", delete);
      int index = findContactName(addressBook, delete);
      if(index == -1)
      {
      printf("Contact not found!\n");
      return;
      }
      printf("Confirm delete? yes / no:\n");
      scanf(" %[^\n]", confirm);
      int res  = (strcmp(confirm, "yes") == 0) ? 1 : 0;
      if (res == 0) return;
      for(int j = index; j < addressBook->contactCount - 1; j++)
        {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
        }
        addressBook->contactCount--;
        printf("contact delete successfully.\n");
}
