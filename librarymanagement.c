#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_BOOKS 100

struct Book {
    int id;
    char title[100];
    char author[100];
    int availableCopies;
};
void toLowerCase(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}
void searchBooks(struct Book library[], int count) {
    int choice, searchId, found = 0;
    char query[100];
    char tempTitle[100], tempAuthor[100];
printf("---Library Books Search---");
printf("1. Search by Title\n");
printf("2. Search by Author\n");
printf("3. Search by Book ID\n");
printf("Enter your choice: ");
scanf("%d", &choice);
getchar();
if (choice == 1 || choice == 2) {
        printf("Enter search keyword: ");
        fgets(query, sizeof(query), stdin);
        query[strcspn(query, "\n")] = '\0'; 
        toLowerCase(query);                 
    } else if (choice == 3) {
        printf("Enter Book ID: ");
        scanf("%d", &searchId);
    } else {
        printf("Invalid choice!\n");
        return;
    }
printf("\n--- Search Results ---\n");
    for (int i = 0; i < count; i++) {
        if (choice == 1) {
            strcpy(tempTitle, library[i].title);
            toLowerCase(tempTitle);
            if (strstr(tempTitle, query) != NULL) {
                printf("ID: %d | Title: %s | Author: %s | Copies: %d\n",
                       library[i].id, library[i].title, library[i].author, library[i].availableCopies);
                found = 1;
            }
        } 
         else if (choice == 2) {
            strcpy(tempAuthor, library[i].author);
            toLowerCase(tempAuthor);
            
            if (strstr(tempAuthor, query) != NULL) {
                printf("ID: %d | Title: %s | Author: %s | Copies: %d\n",
                       library[i].id, library[i].title, library[i].author, library[i].availableCopies);
                found = 1;
            }
        } 
        else if (choice == 3) {
            if (library[i].id == searchId) {
                printf("ID: %d | Title: %s | Author: %s | Copies: %d\n",
                       library[i].id, library[i].title, library[i].author, library[i].availableCopies);
                found = 1;
            }
        }
    }
     if (found == 0) {
        printf("No matching books found.\n");
    }
}

int main() {
    struct Book library[MAX_BOOKS] = {
        {101, "The C Programming Language", "Dennis Ritchie", 4},
        {102, "Clean Code", "Robert C. Martin", 2},
        {103, "Data Structures Using C", "Reema Thareja", 5}
    };
    int bookCount = 3;

    searchBooks(library, bookCount);

    return 0;
}