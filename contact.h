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

int validate_email(char *, AddressBook *addressBook);
int validate_phone(char *, AddressBook *addressBook);
int search_name(AddressBook *addressBook, int *);
int search_number(AddressBook *addressBook, int *);
int search_email(AddressBook *addressBook, int *);
int searchContact(AddressBook *addressBook, int *);
void editContact(AddressBook *addressBook, int *);
void deleteContact(AddressBook *addressBook, int *);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
void createContact(AddressBook *addressBook);
#endif
