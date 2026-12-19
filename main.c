#include "contact.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

static int read_line(const char *prompt, char *buffer, size_t size) {
    fputs(prompt, stdout);
    if (!fgets(buffer, (int)size, stdin)) return 0;
    size_t length = strlen(buffer);
    if (length && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        puts("Input was too long. Please try again.");
        return -1;
    }
    while (length && isspace((unsigned char)buffer[length - 1])) buffer[--length] = '\0';
    size_t start = 0;
    while (isspace((unsigned char)buffer[start])) start++;
    if (start) memmove(buffer, buffer + start, strlen(buffer + start) + 1);
    return 1;
}

static int read_contact(Contact *contact) {
    char error[160];
    for (;;) {
        int result = read_line("Name: ", contact->name, sizeof(contact->name));
        if (result <= 0) { if (!result) return 0; continue; }
        result = read_line("Phone: ", contact->phone, sizeof(contact->phone));
        if (result <= 0) { if (!result) return 0; continue; }
        result = read_line("Email: ", contact->email, sizeof(contact->email));
        if (result <= 0) { if (!result) return 0; continue; }
        if (contact_validate(contact, error, sizeof(error))) return 1;
        printf("Invalid contact: %s Please enter all fields again.\n", error);
    }
}

static int read_number(const char *prompt, size_t *number) {
    char line[64], *end;
    int result = read_line(prompt, line, sizeof(line));
    if (result <= 0) return result;
    errno = 0;
    unsigned long value = strtoul(line, &end, 10);
    if (errno || end == line || *end || value == 0) return -1;
    *number = (size_t)value;
    return 1;
}

static size_t choose_contact(const ContactList *list, const char *prompt) {
    if (!list->count) { puts("No contacts available."); return (size_t)-1; }
    contacts_print(list);
    for (;;) {
        size_t number;
        int result = read_number(prompt, &number);
        if (!result) return (size_t)-1;
        if (result > 0 && number <= list->count) return number - 1;
        puts("Enter a valid contact number.");
    }
}

static void search_contacts(const ContactList *list) {
    char query[NAME_LENGTH];
    if (read_line("Name to search: ", query, sizeof(query)) <= 0) return;
    int found = 0;
    for (size_t i = 0; i < list->count; i++) {
        if (strcasecmp(list->items[i].name, query) == 0) {
            ContactList one = {&list->items[i], 1, 1};
            contacts_print(&one);
            found = 1;
        }
    }
    if (!found) puts("No matching contact found.");
}

static void show_menu(void) {
    puts("\n--- CONTACT MANAGER ---");
    puts("1. Add contact\n2. View contacts\n3. Search contacts\n4. Update contact");
    puts("5. Delete contact\n6. Sort by name\n7. Save and exit");
}

int main(void) {
    ContactList contacts;
    contacts_init(&contacts);
    int loaded = storage_load(&contacts, CONTACTS_FILE);
    if (loaded < 0) {
        fprintf(stderr, "Could not load contacts (memory or file read error).\n");
        contacts_free(&contacts);
        return 1;
    }
    if (!loaded) puts("No saved contacts found; starting with an empty list.");
    else printf("Loaded %zu contact(s).\n", contacts.count);

    for (;;) {
        show_menu();
        size_t choice;
        int result = read_number("Choose an option: ", &choice);
        if (!result) break;
        if (result < 0) { puts("Enter a number from 1 to 7."); continue; }

        if (choice == 1) {
            Contact contact;
            if (!read_contact(&contact)) break;
            if (!contacts_add(&contacts, &contact)) { puts("Not enough memory to add contact."); continue; }
            puts("Contact added.");
        } else if (choice == 2) {
            contacts_print(&contacts);
        } else if (choice == 3) {
            search_contacts(&contacts);
        } else if (choice == 4) {
            size_t index = choose_contact(&contacts, "Contact number to update: ");
            if (index == (size_t)-1) continue;
            Contact updated;
            if (!read_contact(&updated)) break;
            contacts_update(&contacts, index, &updated);
            puts("Contact updated.");
        } else if (choice == 5) {
            size_t index = choose_contact(&contacts, "Contact number to delete: ");
            if (index == (size_t)-1) continue;
            contacts_delete(&contacts, index);
            puts("Contact deleted.");
        } else if (choice == 6) {
            contacts_sort(&contacts);
            puts("Contacts sorted by name.");
        } else if (choice == 7) {
            break;
        } else {
            puts("Enter a number from 1 to 7.");
        }
    }

    if (!storage_save(&contacts, CONTACTS_FILE))
        fprintf(stderr, "Could not save contacts to %s.\n", CONTACTS_FILE);
    else
        printf("Contacts saved to %s. Goodbye.\n", CONTACTS_FILE);
    contacts_free(&contacts);
    return 0;
}
