#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
  FILE *fptr = fopen("contacts.txt", "w");
  if(fptr == NULL)
  {
    printf("could not open file.\n");
    return;
  }
  for(int i = 0; i < addressBook-> contactCount; i++) {
    fprintf(fptr, "%s, %s, %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook-> contacts[i]. email);
  }
  fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fptr = fopen("contacts.txt", "r");
    if(fptr == NULL)
    return;
    while (addressBook->contactCount < MAX_CONTACTS)
    {
    int n_count = addressBook->contactCount;
    
      int result = fscanf(fptr, " %[^,], %[^,], %[^\n]", addressBook->contacts[n_count].name, addressBook->contacts[n_count].phone,addressBook->contacts[n_count].email);
      if(result != 3)
      break;
      addressBook->contactCount++;
    }
}    
