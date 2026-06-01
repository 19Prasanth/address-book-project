#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}
void createContact(AddressBook *addressBook)
{
    Contact *c = &addressBook->contacts[addressBook->contactCount];
    int i, valid, attempt;

    // NAME
    attempt = 0;
    while (attempt < 3)
    {
        valid = 1;
        printf("Attempt %d - Enter Name: ", attempt + 1);
        scanf(" %[^\n]", c->name);

        for (i = 0; c->name[i] != '\0'; i++)
        {
            if (!isalpha(c->name[i]) && c->name[i] != ' ')
            {
                valid = 0;
                break;
            }
        }

        if (valid)
            break;

        printf("Invalid name! Only letters allowed.\n");
        attempt++;
    }

    if (attempt == 3) return;

    // PHONE
    attempt = 0;
    while (attempt < 3)
    {
        valid = 1;
        printf("Attempt %d - Enter Phone: ", attempt + 1);
        scanf(" %s", c->phone);

        if (strlen(c->phone) != 10) valid = 0;
        if (!(c->phone[0] >= '6' && c->phone[0] <= '9')) valid = 0;

        for (i = 0; c->phone[i] != '\0'; i++)
        {
            if (!isdigit(c->phone[i])) valid = 0;
        }

        if (valid)
        {
            for (int j = 0; j < addressBook->contactCount; j++)
            {
                if (strcmp(addressBook->contacts[j].phone, c->phone) == 0)
                {
                    printf("Phone already exists! Try another.\n");
                    valid = 0;
                    break;
                }
            }
        }

        if (valid) break;

        printf("Invalid phone!\n");
        attempt++;
    }

    if (attempt == 3) return;

    // EMAIL
    attempt = 0;
    while (attempt < 3)
    {
        valid = 1;
        int at_count = 0, dot_count = 0, gmail_count = 0, com_count = 0, duplicate = 0;

        printf("Attempt %d - Enter Email: ", attempt + 1);
        scanf("%s", c->email);

        for (i = 0; c->email[i] != '\0'; i++)
        {
            if (isupper(c->email[i])) valid = 0;
            if (c->email[i] == '@') at_count++;
            if (c->email[i] == '.') dot_count++;
        }

        char *ptr = c->email;
        while ((ptr = strstr(ptr, "gmail")) != NULL)
        {
            gmail_count++;
            ptr += 5;
        }

        ptr = c->email;
        while ((ptr = strstr(ptr, ".com")) != NULL)
        {
            com_count++;
            ptr += 4;
        }

        if (at_count != 1) valid = 0;
        if (dot_count != 1) valid = 0;
        if (gmail_count != 1) valid = 0;
        if (com_count != 1) valid = 0;

        for (int j = 0; j < addressBook->contactCount; j++)
        {
            if (strcmp(addressBook->contacts[j].email, c->email) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            printf("Email already exists! Try another.\n");
            valid = 0;
        }

        if (valid) break;

        printf("Invalid email!\n");
        attempt++;
    }

    if (attempt == 3) return;

    addressBook->contactCount++;
    saveContactsToFile(addressBook);
    printf("Contact added successfully!\n");
}
void searchContact(AddressBook *addressBook)
{
    int choice;
    char input[50];
    int found = 0;
    int attempt, valid;

    printf("\nSearch By -->> \n\n");
    printf("1. _Name\n2. _Phone\n3. _Email\n4. _Exit\n");
    

    printf("\nEnter_choice  : ");
    scanf("%d", &choice);
    getchar();

    if (choice == 4)
        return;


    if (choice != 1 && choice != 2 && choice != 3)
    {
        printf("Invalid choice...\n");
        return;
    }

    attempt = 0;
    while (attempt < 3)
    {
        valid = 1;

        if (choice == 1)
            printf("Attempt %d - Enter Name: ", attempt + 1);
        else if (choice == 2)
            printf("Attempt %d - Enter Phone: ", attempt + 1);
        else if (choice == 3)
            printf("Attempt %d - Enter Email: ", attempt + 1);

        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
            valid = 0;

        if (!valid)
        {
            printf("Invalid input . Try again..\n");
            attempt++;
            continue;
        }

        found = 0;

        // SEARCH FIRST
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if ((choice == 1 && strcmp(addressBook->contacts[i].name, input) == 0) ||
                (choice == 2 && strcmp(addressBook->contacts[i].phone, input) == 0) ||
                (choice == 3 && strcmp(addressBook->contacts[i].email, input) == 0))
            {
                // PRINT HEADER ONLY FIRST TIME
                if (found == 0)
                {
                    printf("\n===========    >>   SEARCH RESULT <<      ===========\n");
                    printf("%-15s | %-15s | %-25s\n", "NAME", "PHONE", "EMAIL");
                    printf("-------------------------------------------------------\n");
                }

                printf("%-15s | %-15s | %-25s\n",
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);

                found = 1;
            }
        }

        if (found)
            return;

        printf("No matching contact found.\n");
        attempt++;
    }

    printf("Maximum attempts reached.\n");
}
void editContact(AddressBook *addressBook)
{
    int choice;
    int i, valid, attempt;
    char input[50];
    int foundIndex = -1;

    if (addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }

    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n2. Phone\n3. Email\n4. Exit\n");
    printf("Enter_choice : ");
    scanf("%d", &choice);
    getchar();

    if(choice == 4)
    {
        return;
    }

    int matches[100];
    int count = 0;

    // -------- SEARCH WITH 3 ATTEMPTS --------
    attempt = 0;
    while (attempt < 3)
    {
        if (choice == 1)
            printf("Attempt %d - Enter Name: ", attempt + 1);
        else if (choice == 2)
            printf("Attempt %d - Enter Phone: ", attempt + 1);
        else if (choice == 3)
            printf("Attempt %d - Enter Email: ", attempt + 1);

        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        count = 0;

        for (i = 0; i < addressBook->contactCount; i++)
        {
            if ((choice == 1 && strcasecmp(addressBook->contacts[i].name, input) == 0) ||
                (choice == 2 && strcmp(addressBook->contacts[i].phone, input) == 0) ||
                (choice == 3 && strcmp(addressBook->contacts[i].email, input) == 0))
            {
                matches[count++] = i;
            }
        }

        if (count > 0)
            break;

        printf("Contact not found.\n");
        attempt++;
    }

    if (count == 0)
    {
        printf("Maximum attempts reached.\n");
        return;
    }

    // -------- IF MULTIPLE FOUND --------
    if (count > 1)
    {
        printf("\nMultiple contacts found:\n");
        printf("%-5s | %-15s | %-15s | %-25s\n", "ID", "NAME", "PHONE", "EMAIL");
        printf("---------------------------------------------------------------\n");

        for (i = 0; i < count; i++)
        {
            int idx = matches[i];
            printf("%-5d | %-15s | %-15s | %-25s\n",
                   idx,
                   addressBook->contacts[idx].name,
                   addressBook->contacts[idx].phone,
                   addressBook->contacts[idx].email);
        }

        printf("Enter ID to edit: ");
        scanf("%d", &foundIndex);
        getchar();
    }
    else
    {
        foundIndex = matches[0];
    }

    Contact *c = &addressBook->contacts[foundIndex];

    printf("\nSelected Contact:\n");
    printf("Name  : %s\n", c->name);
    printf("Phone : %s\n", c->phone);
    printf("Email : %s\n", c->email);

    // -------- EDIT NAME --------
    if (choice == 1)
    {
        attempt = 0;
        while (attempt < 3)
        {
            valid = 1;
            printf("Enter new Name: ");
            fgets(c->name, sizeof(c->name), stdin);
            c->name[strcspn(c->name, "\n")] = '\0';

            for (i = 0; c->name[i] != '\0'; i++)
            {
                if (!(isalpha(c->name[i]) || c->name[i] == ' '))
                {
                    valid = 0;
                    break;
                }
            }

            if (valid) break;
            printf("Invalid name!\n");
            attempt++;
        }
    }

    // -------- EDIT PHONE --------
    else if (choice == 2)
    {
        attempt = 0;
        while (attempt < 3)
        {
            valid = 1;
            printf("Enter new Phone: ");
            scanf("%s", c->phone);

            if (strlen(c->phone) != 10) valid = 0;
            if (!(c->phone[0] >= '6' && c->phone[0] <= '9')) valid = 0;

            for (i = 0; c->phone[i] != '\0'; i++)
            {
                if (!isdigit(c->phone[i])) valid = 0;
            }

            if (valid) break;
            printf("Invalid phone!\n");
            attempt++;
        }
    }

    // -------- EDIT EMAIL --------
    else if (choice == 3)
    {
        attempt = 0;
        while (attempt < 3)
        {
            valid = 1;
            int at_count = 0;

            printf("Enter new Email: ");
            scanf("%s", c->email);

            for (i = 0; c->email[i] != '\0'; i++)
            {
                if (isupper(c->email[i])) valid = 0;
                if (c->email[i] == '@') at_count++;
            }

            if (at_count != 1) valid = 0;
            if (strstr(c->email, "gmail") == NULL) valid = 0;
            if (strstr(c->email, ".com") == NULL) valid = 0;

            if (valid) break;
            printf("Invalid email!\n");
            attempt++;
        }
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    saveContactsToFile(addressBook);
    printf("Contact updated successfully!\n");
}
void deleteContact(AddressBook *addressBook)
{
    int choice;
    char input[50];
    int foundIndex = -1;
    char confirm;

    if (addressBook->contactCount == 0)
    {
        printf("No contacts available.\n");
        return;
    }

    printf("\nDelete By:\n");
    printf("1. Name\n2. Phone\n3. Email\n4. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar(); // clear buffer
    if(choice ==4)
        return;
    if (choice == 1)
        printf("Enter Name: ");
    else if (choice == 2)
        printf("Enter Phone: ");
    else if (choice == 3)
        printf("Enter Email: ");
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    
    int matches[100];
    int count = 0;

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (choice == 1)
        {
            char name1[50], name2[50];

            strcpy(name1, addressBook->contacts[i].name);
            strcpy(name2, input);

            for (int j = 0; name1[j]; j++) name1[j] = tolower(name1[j]);
            for (int j = 0; name2[j]; j++) name2[j] = tolower(name2[j]);

            if (strstr(name1, name2) != NULL)
            {
                matches[count++] = i;
            }
        }
        else if ((choice == 2 && strcmp(addressBook->contacts[i].phone, input) == 0) ||
                 (choice == 3 && strcmp(addressBook->contacts[i].email, input) == 0))
        {
            matches[count++] = i;
        }
    }

    if (count == 0)
    {
        printf("Contact not found.\n");
        return;
    }

    // -------- MULTIPLE MATCH --------
    if (count > 1)
    {
        printf("\nMultiple contacts found:\n");
        printf("%-5s | %-15s | %-15s | %-25s\n", "ID", "NAME", "PHONE", "EMAIL");
        printf("---------------------------------------------------------------\n");

        for (int i = 0; i < count; i++)
        {
            int idx = matches[i];
            printf("%-5d | %-15s | %-15s | %-25s\n",
                   idx,
                   addressBook->contacts[idx].name,
                   addressBook->contacts[idx].phone,
                   addressBook->contacts[idx].email);
        }

        printf("Enter ID to delete: ");
        scanf("%d", &foundIndex);
    }
    else
    {
        foundIndex = matches[0];
    }

    printf("\n=========== CONTACT TO DELETE ===========\n");
    printf("%-5d | %-15s | %-15s | %-25s\n",
           foundIndex,
           addressBook->contacts[foundIndex].name,
           addressBook->contacts[foundIndex].phone,
           addressBook->contacts[foundIndex].email);

    printf("\nDelete this contact? (y/n): ");
    scanf(" %c", &confirm);

    if (confirm != 'y' && confirm != 'Y')
    {
        printf("Delete cancelled.\n");
        return;
    }

    // -------- DELETE SINGLE --------
    for (int i = foundIndex; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;
    saveContactsToFile(addressBook);

    printf("Contact deleted successfully!\n");
}
void listContacts(AddressBook *addressBook)
{
    printf("\n===========              ALL CONTACTS             ===========\n");
    printf("%-5s | %-15s | %-15s | %-25s\n", "ID", "NAME", "PHONE", "EMAIL");
    printf("---------------------------------------------------------------\n");

    int found = 0;

    for (int i = 0; i < MAX_CONTACTS; i++)
    {
        if (strlen(addressBook->contacts[i].name) == 0)
            break;   // stop at first empty → FIX

        printf("%-5d | %-15s | %-15s | %-25s\n",
               i,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);

        found = 1;
    }

    if (!found)
        printf("No contacts available.\n");
}