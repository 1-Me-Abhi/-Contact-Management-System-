#include "contact.h"

#include <stdio.h>
#include <string.h>

int storage_load(ContactList *list, const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) return 0;

    char line[NAME_LENGTH + PHONE_LENGTH + EMAIL_LENGTH + 4];
    while (fgets(line, sizeof(line), file)) {
        size_t length = strlen(line);
        if (length && line[length - 1] == '\n') line[--length] = '\0';
        if (length && line[length - 1] == '\r') line[--length] = '\0';

        char *first = strchr(line, '|');
        if (!first) continue;
        *first++ = '\0';
        char *second = strchr(first, '|');
        if (!second) continue;
        *second++ = '\0';
        if (strchr(second, '|')) continue;

        Contact contact = {0};
        if (strlen(line) >= sizeof(contact.name) ||
            strlen(first) >= sizeof(contact.phone) ||
            strlen(second) >= sizeof(contact.email)) continue;
        strcpy(contact.name, line);
        strcpy(contact.phone, first);
        strcpy(contact.email, second);
        char error[128];
        if (contact_validate(&contact, error, sizeof(error)) && !contacts_add(list, &contact)) {
            fclose(file);
            return -1;
        }
    }
    int failed = ferror(file);
    fclose(file);
    return failed ? -1 : 1;
}

int storage_save(const ContactList *list, const char *path) {
    FILE *file = fopen(path, "w");
    if (!file) return 0;
    for (size_t i = 0; i < list->count; i++) {
        const Contact *c = &list->items[i];
        if (fprintf(file, "%s|%s|%s\n", c->name, c->phone, c->email) < 0) {
            fclose(file);
            return 0;
        }
    }
    return fclose(file) == 0;
}
