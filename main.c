#include <stdio.h>

struct contact{
    char name[20];
    char phone[20];
    char email[100];
};
int main(){
    struct contact person;

    printf("Enter your name:");
    fgets(person.name,sizeof(person.name),stdin);
    printf("Enter your phone no :");
    fgets(person.phone,sizeof(person.phone),stdin);
    printf("Enter your Enamil: ");
    fgets(person.email,sizeof(person.email),stdin);

    printf("\n ---Contact Details---\n");

    printf("Name: %s",person.name);
    printf("Phone: %s",person.phone);
    printf("Email: %s",person.email);

    return 0;
}