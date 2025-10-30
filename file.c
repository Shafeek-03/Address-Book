#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) 
{
	FILE *ptr = fopen("contact.csv", "w");
	int x = addressBook->contactCount;
	fprintf(ptr, "%d\n", x);
	for(int i = 0; i < x; i++)
	{
		fprintf(ptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
	}
	fclose(ptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
	FILE *ptr = fopen("contact.csv", "r");
	fscanf(ptr, "%d\n", &addressBook->contactCount);
	for(int i = 0; i < addressBook->contactCount; i++)
	{
		fscanf(ptr, "%[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
	}
    
}
