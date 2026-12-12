
#include <stdio.h>
#include <string.h>

struct contact {
    char name[50];
    char phone[20];
    char email[100];
};

int main() {
    struct contact person[5];
    int i, n = 5;
    
    for (i = 0; i < n; i++) {
        printf("\nEnter details for contact %d\n", i + 1);

        printf("Enter name: ");
        fgets(person[i].name, sizeof(person[i].name), stdin);
        person[i].name[strcspn(person[i].name, "\n")] = '\0';

        printf("Enter phone: ");
        fgets(person[i].phone, sizeof(person[i].phone), stdin);
        person[i].phone[strcspn(person[i].phone, "\n")] = '\0';

        printf("Enter email: ");
        fgets(person[i].email, sizeof(person[i].email), stdin);
        person[i].email[strcspn(person[i].email, "\n")] = '\0';
    }

   
    printf("\n========== SAVED CONTACTS ==========\n");

    for (i = 0; i < n; i++) {
        printf("\nContact %d\n", i + 1);
        printf("Name  : %s\n", person[i].name);
        printf("Phone : %s\n", person[i].phone);
        printf("Email : %s\n", person[i].email);
    }

    return 0;
}
