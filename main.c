#include <stdio.h>
#include <string.h>git

struct contact{
    char name[20];
    char phone[20];
    char email[100];
};
int main(){
    struct contact person[5];
    int i,n=5;
    for(i=0;i<5;i++ ){
        printf("Enter your name:");
    fgets(person[i].name,sizeof(person[i].name),stdin);
    printf("Enter your phone no :");
    fgets(person[i].phone,sizeof(person[i].phone),stdin);
    printf("Enter your Enamil: ");
    fgets(person[i].email,sizeof(person[i].email),stdin);
    }

   

    printf("\nSaved Contacts:\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s | %s | %s\n",
               i + 1,
               person[i].name,
               person[i].phone,
               person[i].email);
    }

    return 0;
}