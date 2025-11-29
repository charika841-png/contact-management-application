 #include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define max_contacts 100
#define name_len 50
#define phone_len 20
#define email_len 50

typedef struct 

 {
    char name[name_len];
    char phone[phone_len];
    char email[email_len];
    int used;
}  
contact;

contact contacts[max_contacts];

void init_contacts()  
{
    for (int i = 0; i < max_contacts; ++i) contacts[i].used = 0;
}

int find_free_slot() 
{
    for (int i = 0; i < max_contacts; ++i) if (!contacts[i].used) return i;
    return -1;
}

void add_contact() 
{
    int idx = find_free_slot();
    if (idx == -1) 
{ printf("phonebook full. cannot add more contacts.\n"); return; }

    printf("enter name: ");
    fgets(contacts[idx].name, name_len, stdin);
    contacts[idx].name[strcspn(contacts[idx].name, "\n")] = '\0';

    printf("enter phone: ");
    fgets(contacts[idx].phone, phone_len, stdin);
    contacts[idx].phone[strcspn(contacts[idx].phone, "\n")] = '\0';

    printf("enter email: ");
    fgets(contacts[idx].email, email_len, stdin);
    contacts[idx].email[strcspn(contacts[idx].email, "\n")] = '\0';

    contacts[idx].used = 1;
    printf("contact added.\n");
}

int find_contact_index_by_name(const char *name) 
{
    for (int i = 0; i < max_contacts; ++i)
 {
        if (contacts[i].used && strcmp(contacts[i].name, name) == 0) return i;
    }
    return -1;
}

void delete_contact() {
    char name[name_len];
    printf("enter name to delete: ");
    fgets(name, name_len, stdin);
    name[strcspn(name, "\n")] = '\0';

    int idx = find_contact_index_by_name(name);
    if (idx == -1) { printf("contact not found.\n"); return; }

    contacts[idx].used = 0;
    printf("contact '%s' deleted.\n", name);
}

void search_contact()
 {
    char name[name_len];
    printf("enter name to search: ");
    fgets(name, name_len, stdin);
    name[strcspn(name, "\n")] = '\0';

    int idx = find_contact_index_by_name(name);
    if (idx == -1)
    { printf("contact not found.\n"); return; }

    printf("name : %s\nphone: %s\nemail: %s\n", contacts[idx].name, contacts[idx].phone, contacts[idx].email);
}

int cmp_contacts(const void *a, const void *b) {
    const contact *a_ptr = (const contact *)a;
    const contact *b_ptr = (const contact *)b;

    if (!a_ptr->used && !b_ptr->used) return 0;
    if (!a_ptr->used) return 1;
    if (!b_ptr->used) return -1;

    return strcasecmp(a_ptr->name, b_ptr->name);
}

void sort_contacts() 
{
    qsort(contacts, max_contacts, sizeof(contact), cmp_contacts);
    printf("contacts sorted alphabetically by name.\n");
}

void display_all()
 {
    printf("--- contact list ---\n");
    int count = 0;
    for (int i = 0; i < max_contacts; ++i) {
        if (contacts[i].used)
        {
            ++count;
            printf("%d. %s | %s | %s\n", count, contacts[i].name, contacts[i].phone, contacts[i].email);
        }
    }
    if (count == 0) printf("no contacts found.\n");
}

void menu()
   {
    printf("\ncontact management\n");
    printf("1. add contact\n");
    printf("2. delete contact\n");
    printf("3. search contact\n");
    printf("4. sort contacts (a-z)\n");
    printf("5. display all contacts\n");
    printf("6. exit\n");
    printf("choose an option: ");
}

int main() 
   {
    init_contacts();
    char choice_buf[8];
    int running = 1;

    while (running)
  {
        menu();
        if (!fgets(choice_buf, sizeof(choice_buf), stdin)) break;
        int choice = atoi(choice_buf);
        switch (choice) 
   {
            case 1: add_contact();
            break;
            case 2: delete_contact(); 
            break;
            case 3: search_contact();
            break;
            case 4: sort_contacts(); 
            break;
            case 5: display_all();
            break;
            case 6: running = 0;
            break;
            default: printf("invalid option. try again.\n");
        }
    }

    printf("goodbye.\n");
    return 0;
}
