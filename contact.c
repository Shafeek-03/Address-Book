#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 
{
    // Sort contacts based on the chosen criteria
 	printf("SI NO\tName\t\tPh_no\t\tEmail\n");
	for(int i=0; i < addressBook->contactCount; i++)
	{
		printf("%d\t%s\t%s\t%s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
	}	
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    char number[20], mail[30];
    printf("Name : ");
    scanf(" %[^\n]", addressBook->contacts[addressBook->contactCount].name);
    int a;
    do
    {
    	printf("ph_no : ");
    	scanf(" %s", number);
	a = validate_phone(number, addressBook);
    }while(a == 0);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, number);
    int b;
    do
    {
 	printf("email_id : ");
	scanf(" %s", mail);
	b = validate_email(mail, addressBook);
    }while(b == 0);
    strcpy(addressBook->contacts[addressBook->contactCount++].email, mail);
    printf("Contact created successfully\n");

}

int searchContact(AddressBook *addressBook, int arr[])
{	
    /* Define the logic for search */
    	printf("1. Search by name\n");
    	printf("2. Search by phone number\n");
    	printf("3. Search by email ID\n");
    	printf("4. Exit\n");
    	int choice;
label:	printf("Enter your choice : ");
        scanf("%d", &choice);
	switch (choice) {
		case 1: 
		    search_name(addressBook, arr);
		    break;
		case 2:
		    search_number(addressBook, arr);
                    break;
		case 3: 
		    search_email(addressBook, arr);
                    break;
		case 4: 
		    return -1;
		default :
		    printf("Invalid choice.\n");
		    goto label; 
                    break;
	}
}

int search_name(AddressBook *addressBook, int arr[])
{
    int x = addressBook->contactCount;
    int count = 0;
    char name[30];
    printf("Enter the name : ");
    scanf(" %[^\n]", name);
    for(int i=0; i < x; i++)
    {	
    	 if(strcmp(name, addressBook->contacts[i].name) == 0)
         {
              printf("%d. %s\t%s\t%s\n", count+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
              arr[count++] = i; 
         }
    }

    if(count == 0)
    {
        printf("Contact not found.\n");
    }

	return count;
}

int search_number(AddressBook *addressBook, int arr[])
{
	int x = addressBook->contactCount;
	int count = 0;
	char ph[20];
	printf("Enter the phone no : ");
        scanf("%s", ph);
        for(int i=0; i < x; i++)
        {
          	if(strcmp(ph, addressBook->contacts[i].phone) == 0)
                {
                        printf("%s\t%s\t%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                        arr[count++] = i;
			return count;
                }
        }
        if(count == 0)
        {
     		printf("Contact not found.\n");
		return 0;
        }
}

int search_email(AddressBook *addressBook, int arr[])
{
	 int x = addressBook->contactCount;
	 int count = 0;
	 char email[30];
	 printf("Enter the email ID : ");
         scanf("%s", email);
         for(int i=0; i < x; i++)
         {
              	if(strcmp(email, addressBook->contacts[i].email) == 0)
              	{
                   	printf("%s\t%s\t%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
                   	arr[count++] = i;
		   	return count;
              	}
         }
         if(count == 0)
         {
             	printf("Contact not found.\n");
	      	return 0;
         }

}
void editContact(AddressBook *addressBook, int arr[])
{
 label:	int i = searchContact(addressBook, arr);
	int index;
     	if(i == 0)                              // if contact not found goto search function again
		goto label;
     	else if(i == -1)
	     	return;
	else if(i == 1)
		index = arr[0];
	else
     	{
		int a;
back:    	printf("Select your contact : ");
 	   	scanf("%d", &a);
	   	if(a > i || a <= 0)
	   	{
		 	printf("Invalid");
		 	goto back;
	   	}
	   	index = arr[a-1];
	   	printf("%d. %s\t%s\t%s\n", a, addressBook->contacts[index].name, addressBook->contacts[index].phone, addressBook->contacts[index].email);
     	}
     	int choice;
     	do{
		printf("Which field you want to edit : \n");
		printf("1.Name\n");
		printf("2.Phone number\n");
		printf("3.Email\n");
		printf("4.Exit\n");
		scanf("%d", &choice);
		switch (choice) {
	 	     case 1: 
			 printf("Enter the name : ");
			 scanf(" %[^\n]", addressBook->contacts[index].name);
			 printf("Name updated successfully.\n");
			 break;
	      	     case 2:
		  	 char ph[20];
label1:		  	 printf("Enter the phone number : ");
		  	 scanf("%s", ph);
		  	 if(validate_phone(ph, addressBook) == 0)
	       	  	 goto label1;
		  	 strcpy(addressBook->contacts[index].phone, ph);
		  	 printf("Number updated successfully.\n");
	 	  	 break;
	 	     case 3: 
		  	 char email[30];
label2:		  	 printf("Enter the email : ");
		  	 scanf("%s", email);
		  	 if(validate_email(email, addressBook) == 0)
		   	 goto label2;
		 	 strcpy(addressBook->contacts[index].email, email);
		 	 printf("Email updated successfully.\n");
		 	 break;
	             case 4:                                          // whenever exit from edit function it goto search function 
	     	  	 goto label;
	     	     default :
		  	 printf("Invalid choice.\n");
		}	
     	} while(choice != 4);

	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook, int arr[])
{
	/* Define the logic for deletecontact */
label:	int i = searchContact(addressBook, arr);
	int index;
	if(i == 0)
		goto label;
	else if(i == -1)
		return;
	else if(i == 1)
		index = arr[0];
	else
     	{
		int a;
back:      	printf("Select your contact : ");
           	scanf("%d", &a);
           	if(a > i || a <= 0)
           	{
                	   printf("Invalid");
                   	goto back;
           	}
           	index = arr[a-1];
           	printf("%d. %s\t%s\t%s\n", a, addressBook->contacts[index].name, addressBook->contacts[index].phone, addressBook->contacts[index].email);
     	}
     	char x;
     	printf("Do you want to delete (y/n)\n");
     	scanf(" %c", &x);
     	if(x == 'y' || x == 'Y')
     	{
	     	for(int j = index; j < addressBook->contactCount; j++)
	     	{
		     strcpy(addressBook->contacts[j].name, addressBook->contacts[j+1].name);
		     strcpy(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone);
		     strcpy(addressBook->contacts[j].email, addressBook->contacts[j+1].email);
	     	}
	     	addressBook->contactCount--;
	     	printf("Contact deleted successfully.\n");
     	}
     	else if(x == 'n' || x == 'N')
	     goto label;


}

int validate_phone(char *number, AddressBook *addressBook)
{
	if(strlen(number) != 10)                                    // it should contain only 10 characters
	{
		printf("Error, enter the number once again.\n");
		return 0;
	}
	int i = 0;
	while(number[i])
	{
		if(number[i] < '0' || number[i] > '9')              // character should be the digts
		{
			printf("Error, enter the number once again.\n");
			return 0;
		}
		i++;
	}
	
	for(int i=0; i < addressBook->contactCount; i++)            // phone number should be Unique
	{
		if(strcmp(number, addressBook->contacts[i].phone) == 0)
		{
			printf("Error, number is already exist.\n");
			return 0;
		}
	}
	return 1;
}

int validate_email(char *mail, AddressBook *addressBook)
{

	if(strchr(mail, '@') == NULL)                               // the character '@' should be present
	{
		printf("Invalid email id\n");
		return 0;
	}
	if(strstr(mail, ".com") == NULL)                           // the string ".com" should be present
	{
		printf("Invalid email id\n");
		return 0;
	}
	for(int i=0; i < strlen(mail); i++)
	{
		if(mail[i] >= 'A' && mail[i] <= 'Z')
		{
			printf("invalid email id, upper case is found\n");
			return 0;
		}
	}
	if(strcmp(strstr(mail, ".com"), ".com") != 0)              // the string ".com" must present at the end
	{
		printf("Invalid email id\n");
		return 0;
	}
	char *x = strchr(mail, '@');
	if(mail[0] == '@' || isalnum(*(x+1)) == 0 || isalnum(*(x-1)) == 0 )    // atleast one alnum character should be present at before and after of '@'
	{
		printf("Invalid email id, alnum is not found\n");
		return 0;
	}
	for(int i=0; i < addressBook->contactCount; i++)            // email id should be Unique
	{
		if(strcmp(mail, addressBook->contacts[i].email) == 0)
		{
			printf("Error, email id is already exist.\n");
			return 0;
		}
	}
	return 1;

}

