
#include <stdio.h>
#include <string.h>

#define MAX_CONTACTS 100

struct contact {
    char name[50];
    char phone[20];
    char email[100];
};

void choiceDisplay(void) {
    printf("\n--- CONTACT MANAGER ---\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

void addContact(struct contact person[], int *count) {

    if (*count >= MAX_CONTACTS) {
        printf("Contact list is full!\n");
        return;
    }

    int i = *count;

    printf("\nEnter name: ");
    fgets(person[i].name, sizeof(person[i].name), stdin);
    person[i].name[strcspn(person[i].name, "\n")] = '\0';

    printf("Enter phone: ");
    fgets(person[i].phone, sizeof(person[i].phone), stdin);
    person[i].phone[strcspn(person[i].phone, "\n")] = '\0';

    printf("Enter email: ");
    fgets(person[i].email, sizeof(person[i].email), stdin);
    person[i].email[strcspn(person[i].email, "\n")] = '\0';

    (*count)++;

    printf("\nContact added successfully!\n");
}

void viewContacts(struct contact person[], int count) {

    if (count == 0) {
        printf("\nNo contacts available!\n");
        return;
    }

    printf("\n--- SAVED CONTACTS ---\n");

    for (int i = 0; i < count; i++) {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", person[i].name);
        printf("Phone : %s\n", person[i].phone);
        printf("Email : %s\n", person[i].email);
    }
}

void searchContact(struct contact person[], int count) {
    if (count == 0) {
        printf("\nNo contacts available to search!\n");
        return;
    }

    char name[50];
    int found = 0;

    printf("\nEnter name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < count; i++) {
        if (strcmp(person[i].name, name) == 0) {
            printf("\nContact %d\n", i + 1);
            printf("Name  : %s\n", person[i].name);
            printf("Phone : %s\n", person[i].phone);
            printf("Email : %s\n", person[i].email);
            found = 1;
        }
    }

    if (!found) {
        printf("\nNo contact found with name \"%s\".\n", name);
    }
}

int main(void) {

     struct contact person[MAX_CONTACTS];
    int count = 0;
    int choice;

    while (1) {

        choiceDisplay();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        getchar();

        if (choice == 1) {
            addContact(person, &count);
        }
        else if (choice == 2) {
            viewContacts(person, count);
        }
        else if (choice == 3) {
            searchContact(person, count);
        }
        else if (choice == 4) {
            printf("Exiting Contact Manager...\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
