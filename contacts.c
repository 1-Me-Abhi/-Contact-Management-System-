#include "contact.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

void contacts_init(ContactList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

void contacts_free(ContactList *list) {
    free(list->items);
    contacts_init(list);
}

static int ensure_capacity(ContactList *list) {
    if (list->count < list->capacity) return 1;
    size_t next = list->capacity ? list->capacity * 2 : 8;
    Contact *items = realloc(list->items, next * sizeof(*items));
    if (!items) return 0;
    list->items = items;
    list->capacity = next;
    return 1;
}

int contacts_add(ContactList *list, const Contact *contact) {
    if (!ensure_capacity(list)) return 0;
    list->items[list->count++] = *contact;
    return 1;
}

int contacts_update(ContactList *list, size_t index, const Contact *contact) {
    if (index >= list->count) return 0;
    list->items[index] = *contact;
    return 1;
}

int contacts_delete(ContactList *list, size_t index) {
    if (index >= list->count) return 0;
    if (index + 1 < list->count)
        memmove(&list->items[index], &list->items[index + 1],
                (list->count - index - 1) * sizeof(*list->items));
    list->count--;
    return 1;
}

static int compare_contacts(const void *left, const void *right) {
    const Contact *a = left, *b = right;
    int result = strcasecmp(a->name, b->name);
    return result ? result : strcmp(a->name, b->name);
}

void contacts_sort(ContactList *list) {
    if (list->count > 1)
        qsort(list->items, list->count, sizeof(*list->items), compare_contacts);
}

static int contains_separator(const char *value) {
    return strchr(value, '|') || strchr(value, '\n') || strchr(value, '\r');
}

int contact_validate(const Contact *contact, char *error, size_t error_size) {
    if (!contact->name[0] || !contact->phone[0] || !contact->email[0]) {
        snprintf(error, error_size, "Name, phone, and email are required.");
        return 0;
    }
    if (contains_separator(contact->name) || contains_separator(contact->phone) ||
        contains_separator(contact->email)) {
        snprintf(error, error_size, "Fields cannot contain | or line breaks.");
        return 0;
    }
    for (const unsigned char *p = (const unsigned char *)contact->phone; *p; p++) {
        if (!isdigit(*p) && *p != '+' && *p != '-' && *p != '(' && *p != ')' && *p != ' ')
        {
            snprintf(error, error_size, "Phone may contain digits, spaces, +, -, and parentheses.");
            return 0;
        }
    }
    const char *at = strchr(contact->email, '@');
    if (!at || at == contact->email || !strchr(at + 1, '.') ||
        strchr(at + 1, '@') || strchr(at + 1, '.') == at + 1 ||
        contact->email[strlen(contact->email) - 1] == '.') {
        snprintf(error, error_size, "Enter a valid email address.");
        return 0;
    }
    return 1;
}

void contacts_print(const ContactList *list) {
    if (!list->count) {
        puts("\nNo contacts available.");
        return;
    }
    puts("\n--- CONTACTS ---");
    for (size_t i = 0; i < list->count; i++) {
        printf("\n%zu. %s\n   Phone: %s\n   Email: %s\n",
               i + 1, list->items[i].name, list->items[i].phone,
               list->items[i].email);
    }
}
