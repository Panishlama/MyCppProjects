#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 20
#define MAX_ISSUE_LIMIT 5
#define MAX_TOTAL_LIMIT 5

struct Book {
    char bookName[100];
    char author[100];
    int quantity;
};

// Function to add a book
void addBook() {
    struct Book book;
    FILE *file = fopen("books.dat", "ab+");

    if (!file) {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter book name: ");
    fflush(stdin);
    fgets(book.bookName, sizeof(book.bookName), stdin);
    strtok(book.bookName, "\n");

    printf("Enter author name: ");
    fgets(book.author, sizeof(book.author), stdin);
    strtok(book.author, "\n");

    printf("Enter quantity (max 20 total per book): ");
    scanf("%d", &book.quantity);

    // Count existing copies of this book
    struct Book temp;
    int totalExisting = 0;
    rewind(file);
    while (fread(&temp, sizeof(struct Book), 1, file)) {
        if (strcmp(temp.bookName, book.bookName) == 0 &&
            strcmp(temp.author, book.author) == 0) {
            totalExisting += temp.quantity;
        }
    }

    if (totalExisting + book.quantity > 20) {
        printf("Cannot add more than 20 copies of the same book.\n");
        fclose(file);
        return;
    }

    fwrite(&book, sizeof(struct Book), 1, file);
    fclose(file);
    printf("Book added successfully.\n");
}

// Function to list books
void viewBooks() {
    FILE *file = fopen("books.dat", "rb");
    struct Book book;
    printf("\n--- Book List ---\n");
    if (!file) {
        printf("No books found.\n");
        return;
    }
    while (fread(&book, sizeof(struct Book), 1, file)) {
        if (strlen(book.bookName) > 0 && strlen(book.author) > 0 && book.quantity > 0)
            printf("Name: %s, Author: %s, Quantity: %d\n", book.bookName, book.author, book.quantity);
    }
    fclose(file);
}

// Function to issue a book
void issueBook() {
    char name[100], author[100];
    int quantity;
    printf("Enter book name to issue: ");
    fflush(stdin);
    fgets(name, sizeof(name), stdin);
    strtok(name, "\n");

    printf("Enter author name: ");
    fgets(author, sizeof(author), stdin);
    strtok(author, "\n");

    printf("Enter quantity to issue (max 5 total): ");
    scanf("%d", &quantity);

    if (quantity > MAX_ISSUE_LIMIT) {
        printf("Cannot issue more than %d books at a time.\n", MAX_ISSUE_LIMIT);
        return;
    }

    FILE *file = fopen("books.dat", "rb+");
    if (!file) {
        printf("Book database not found.\n");
        return;
    }

    struct Book book;
    int found = 0;

    while (fread(&book, sizeof(struct Book), 1, file)) {
        if (strcmp(book.bookName, name) == 0 && strcmp(book.author, author) == 0) {
            if (book.quantity >= quantity) {
                book.quantity -= quantity;
                fseek(file, -sizeof(struct Book), SEEK_CUR);
                fwrite(&book, sizeof(struct Book), 1, file);
                printf("Book issued successfully.\n");
                found = 1;
                break;
            } else {
                printf("Not enough quantity available.\n");
                fclose(file);
                return;
            }
        }
    }

    if (!found) {
        printf("Book not found.\n");
    }

    fclose(file);
}

// Function to return a book
void returnBook() {
    char name[100], author[100];
    int quantity;
    printf("Enter book name to return: ");
    fflush(stdin);
    fgets(name, sizeof(name), stdin);
    strtok(name, "\n");

    printf("Enter author name: ");
    fgets(author, sizeof(author), stdin);
    strtok(author, "\n");

    printf("Enter quantity to return: ");
    scanf("%d", &quantity);

    FILE *file = fopen("books.dat", "rb+");
    if (!file) {
        printf("Book database not found.\n");
        return;
    }

    struct Book book;
    int found = 0;

    while (fread(&book, sizeof(struct Book), 1, file)) {
        if (strcmp(book.bookName, name) == 0 && strcmp(book.author, author) == 0) {
            if (book.quantity + quantity <= MAX_BOOKS) {
                book.quantity += quantity;
                fseek(file, -sizeof(struct Book), SEEK_CUR);
                fwrite(&book, sizeof(struct Book), 1, file);
                printf("Book returned successfully.\n");
                found = 1;
                break;
            } else {
                printf("Cannot return more than 20 copies in total.\n");
                fclose(file);
                return;
            }
        }
    }

    if (!found) {
        printf("Book not found. Adding as a new entry.\n");
        fclose(file);
        file = fopen("books.dat", "ab");
        struct Book newBook;
        strcpy(newBook.bookName, name);
        strcpy(newBook.author, author);
        newBook.quantity = quantity;
        fwrite(&newBook, sizeof(struct Book), 1, file);
        printf("Returned book saved as new entry.\n");
    }

    fclose(file);
}

// ?? Function to reset/clear all books
void resetBooks() {
    FILE *file = fopen("books.dat", "wb");  // truncate file
    if (file == NULL) {
        printf("Error resetting books.\n");
        return;
    }
    fclose(file);
    printf("All book records have been cleared.\n");
}

// Main menu
int main() {
    int choice;

    do {
        printf("\n--- Library Management ---\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("8. Reset All Books (Clear File)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        fflush(stdin);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                viewBooks();
                break;
            case 3:
                issueBook();
                break;
            case 4:
                returnBook();
                break;
            case 8:
                resetBooks();
                break;
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}
