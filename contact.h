#ifndef CONTACT_H
#define CONTACT_H

#include <stddef.h>

#define NAME_LENGTH 80
#define PHONE_LENGTH 32
#define EMAIL_LENGTH 120
#define CONTACTS_FILE "contacts.txt"

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
    char email[EMAIL_LENGTH];
} Contact;

typedef struct {
    Contact *items;
    size_t count;
    size_t capacity;
} ContactList;

void contacts_init(ContactList *list);
void contacts_free(ContactList *list);
int contacts_add(ContactList *list, const Contact *contact);
int contacts_update(ContactList *list, size_t index, const Contact *contact);
int contacts_delete(ContactList *list, size_t index);
void contacts_sort(ContactList *list);
int contact_validate(const Contact *contact, char *error, size_t error_size);
void contacts_print(const ContactList *list);
int storage_load(ContactList *list, const char *path);
int storage_save(const ContactList *list, const char *path);

#endif
