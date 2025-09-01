#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

// Structure definitions
typedef struct {
    int id;
    char title[100];
    char author[100];
    int year;
    int is_available; // 1 if available, 0 if borrowed
} Book;

typedef struct {
    int id;
    char name[100];
    char email[100];
    char password[100];
} User;

typedef struct {
    int user_id;
    int book_id;
    time_t borrow_date;
    time_t return_date;
    float fine;
} BorrowRecord;

// File names
#define BOOKS_FILE "books.dat"
#define USERS_FILE "users.dat"
#define RECORDS_FILE "records.dat"

// Function prototypes
void mainMenu();
void userRegistration();
int userLogin();
void addBook();
void deleteBook();
void updateBook();
void viewAllBooks();
void searchBook();
void isBookAvailable();
void borrowBook(int userId);
void returnBook(int userId);
void calculateFine(int userId);
void saveBook(Book book);
void saveUser(User user);
void saveRecord(BorrowRecord record);

int main() {
    mainMenu();
    return 0;
}

void mainMenu() {
    int choice;
    int loggedInUserId = -1;

    do {
        printf("\n=== Library Management System ===\n");
        if (loggedInUserId == -1) {
            printf("1. User Registration\n");
            printf("2. User Login\n");
        } else {
            printf("3. Add Book\n");
            printf("4. Delete Book\n");
            printf("5. Update Book\n");
            printf("6. View All Books\n");
            printf("7. Search Book\n");
            printf("8. Check Book Availability\n");
            printf("9. Borrow Book\n");
            printf("10. Return Book\n");
            printf("11. Calculate Fine\n");
            printf("12. Logout\n");
        }
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                userRegistration();
                break;
            case 2:
                loggedInUserId = userLogin();
                break;
            case 3:
                if (loggedInUserId != -1) addBook();
                else printf("Please login first.\n");
                break;
            case 4:
                if (loggedInUserId != -1) deleteBook();
                else printf("Please login first.\n");
                break;
            case 5:
                if (loggedInUserId != -1) updateBook();
                else printf("Please login first.\n");
                break;
            case 6:
                viewAllBooks();
                break;
            case 7:
                searchBook();
                break;
            case 8:
                isBookAvailable();
                break;
            case 9:
                if (loggedInUserId != -1) borrowBook(loggedInUserId);
                else printf("Please login first.\n");
                break;
            case 10:
                if (loggedInUserId != -1) returnBook(loggedInUserId);
                else printf("Please login first.\n");
                break;
            case 11:
                if (loggedInUserId != -1) calculateFine(loggedInUserId);
                else printf("Please login first.\n");
                break;
            case 12:
                loggedInUserId = -1;
                printf("Logged out successfully.\n");
                break;
            case 0:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 0);
}

void userRegistration() {
    User newUser;
    FILE *file;

    printf("\n=== User Registration ===\n");

    // Get user details
    printf("Enter user ID: ");
    scanf("%d", &newUser.id);

    printf("Enter name: ");
    scanf(" %[^\n]", newUser.name);

    printf("Enter email: ");
    scanf(" %[^\n]", newUser.email);

    printf("Enter password: ");
    scanf(" %[^\n]", newUser.password);

    // Save user to file
    file = fopen(USERS_FILE, "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&newUser, sizeof(User), 1, file);
    fclose(file);

    printf("User registered successfully!\n");
}

int userLogin() {
    char email[100], password[100];
    User user;
    FILE *file;
    int found = 0;

    printf("\n=== User Login ===\n");

    printf("Enter email: ");
    scanf(" %[^\n]", email);

    printf("Enter password: ");
    scanf(" %[^\n]", password);

    file = fopen(USERS_FILE, "rb");
    if (file == NULL) {
        printf("Error opening file!\n");
        return -1;
    }

    while(fread(&user, sizeof(User), 1, file)) {
        if (strcmp(user.email, email) == 0 && strcmp(user.password, password) == 0) {
            found = 1;
            break;
        }
    }
    fclose(file);

    if (found) {
        printf("Login successful! Welcome, %s.\n", user.name);
        return user.id;
    } else {
        printf("Invalid email or password.\n");
        return -1;
    }
}

void addBook() {
    Book newBook;
    FILE *file;

    printf("\n=== Add New Book ===\n");

    printf("Enter book ID: ");
    scanf("%d", &newBook.id);

    printf("Enter title: ");
    scanf(" %[^\n]", newBook.title);

    printf("Enter author: ");
    scanf(" %[^\n]", newBook.author);

    printf("Enter publication year: ");
    scanf("%d", &newBook.year);

    newBook.is_available = 1;

    saveBook(newBook);

    printf("Book added successfully!\n");
}

void saveBook(Book book) {
    FILE *file = fopen(BOOKS_FILE, "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&book, sizeof(Book), 1, file);
    fclose(file);
}

void deleteBook() {
    int bookId, found = 0;
    Book book;
    FILE *file, *tempFile;

    printf("\n=== Delete Book ===\n");
    printf("Enter book ID to delete: ");
    scanf("%d", &bookId);

    file = fopen(BOOKS_FILE, "rb");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    tempFile = fopen("temp.dat", "wb");
    if (tempFile == NULL) {
        printf("Error creating temporary file!\n");
        fclose(file);
        return;
    }

    while(fread(&book, sizeof(Book), 1, file)) {
        if (book.id != bookId) {
            fwrite(&book, sizeof(Book), 1, tempFile);
        } else {
            found = 1;
        }
    }

    fclose(file);
    fclose(tempFile);

    remove(BOOKS_FILE);
    rename("temp.dat", BOOKS_FILE);

    if (found) {
        printf("Book deleted successfully.\n");
    } else {
        printf("Book not found.\n");
    }
}

void updateBook() {
    int bookId, found = 0;
    Book book;
    FILE *file, *tempFile;

    printf("\n=== Update Book ===\n");
    printf("Enter book ID to update: ");
    scanf("%d", &bookId);

    file = fopen(BOOKS_FILE, "rb");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    tempFile = fopen("temp.dat", "wb");
    if (tempFile == NULL) {
        printf("Error creating temporary file!\n");
        fclose(file);
        return;
    }

    while(fread(&book, sizeof(Book), 1, file)) {
        if (book.id == bookId) {
            found = 1;
            printf("Enter new title (current: %s): ", book.title);
            scanf(" %[^\n]", book.title);

            printf("Enter new author (current: %s): ", book.author);
            scanf(" %[^\n]", book.author);

            printf("Enter new publication year (current: %d): ", book.year);
            scanf("%d", &book.year);
        }
        fwrite(&book, sizeof(Book), 1, tempFile);
    }

    fclose(file);
    fclose(tempFile);

    remove(BOOKS_FILE);
    rename("temp.dat", BOOKS_FILE);

    if (found) {
        printf("Book updated successfully.\n");
    } else {
        printf("Book not found.\n");
    }
}

void viewAllBooks() {
    Book book;
    FILE *file;

    printf("\n=== All Books ===\n");

    file = fopen(BOOKS_FILE, "rb");
    if (file == NULL) {
        printf("No books available.\n");
        return;
    }

    printf("%-5s %-30s %-20s %-6s %s\n", "ID", "Title", "Author", "Year", "Status");
    printf("------------------------------------------------------------\n");

    while(fread(&book, sizeof(Book), 1, file)) {
        printf("%-5d %-30s %-20s %-6d %s\n",
               book.id, book.title, book.author, book.year,
               book.is_available ? "Available" : "Borrowed");
    }

    fclose(file);
}

void searchBook() {
    char searchTerm[100];
    Book book;
    FILE *file;
    int found = 0;

    printf("\n=== Search Book ===\n");
    printf("Enter title or author to search: ");
    scanf(" %[^\n]", searchTerm);

    file = fopen(BOOKS_FILE, "rb");
    if (file == NULL) {
        printf("No books available.\n");
        return;
    }

    printf("\nSearch Results:\n");
    printf("%-5s %-30s %-20s %-6s %s\n", "ID", "Title", "Author", "Year", "Status");
    printf("------------------------------------------------------------\n");

    while(fread(&book, sizeof(Book), 1, file)) {
        if (strstr(book.title, searchTerm) || strstr(book.author, searchTerm)) {
            printf("%-5d %-30s %-20s %-6d %s\n",
                   book.id, book.title, book.author, book.year,
                   book.is_available ? "Available" : "Borrowed");
            found = 1;
        }
    }

    if (!found) {
        printf("No books found matching your search.\n");
    }

    fclose(file);
}

void isBookAvailable() {
    int bookId;
    Book book;
    FILE *file;
    int found = 0;

    printf("\n=== Check Book Availability ===\n");
    printf("Enter book ID: ");
    scanf("%d", &bookId);

    file = fopen(BOOKS_FILE, "rb");
    if (file == NULL) {
        printf("No books available.\n");
        return;
    }

    while(fread(&book, sizeof(Book), 1, file)) {
        if (book.id == bookId) {
            found = 1;
            printf("Book '%s' by %s is %s.\n",
                   book.title, book.author,
                   book.is_available ? "available" : "currently borrowed");
            break;
        }
    }

    if (!found) {
        printf("Book not found.\n");
    }

    fclose(file);
}

void borrowBook(int userId) {
    int bookId;
    Book book;
    FILE *file, *tempFile;
    int found = 0;
    BorrowRecord record;

    printf("\n=== Borrow Book ===\n");
    printf("Enter book ID to borrow: ");
    scanf("%d", &bookId);

    // Check if book exists and is available
    file = fopen(BOOKS_FILE, "rb+");
    if (file == NULL) {
        printf("No books available.\n");
        return;
    }

    tempFile = fopen("temp.dat", "wb");
    if (tempFile == NULL) {
        printf("Error creating temporary file!\n");
        fclose(file);
        return;
    }

    while(fread(&book, sizeof(Book), 1, file)) {
        if (book.id == bookId) {
            found = 1;
            if (book.is_available) {
                book.is_available = 0;

                // Create borrow record
                record.user_id = userId;
                record.book_id = bookId;
                record.borrow_date = time(NULL);
                record.return_date = 0; // Not returned yet
                record.fine = 0.0;

                saveRecord(record);
                printf("Book '%s' borrowed successfully.\n", book.title);
            } else {
                printf("Book is already borrowed.\n");
            }
        }
        fwrite(&book, sizeof(Book), 1, tempFile);
    }

    if (!found) {
        printf("Book not found.\n");
    }

    fclose(file);
    fclose(tempFile);

    remove(BOOKS_FILE);
    rename("temp.dat", BOOKS_FILE);
}

void returnBook(int userId) {
    int bookId;
    Book book;
    FILE *file, *tempFile;
    int found = 0;
    BorrowRecord record;
    FILE *recordFile;
    int recordFound = 0;

    printf("\n=== Return Book ===\n");
    printf("Enter book ID to return: ");
    scanf("%d", &bookId);

    // Check if book exists and is borrowed
    file = fopen(BOOKS_FILE, "rb+");
    if (file == NULL) {
        printf("No books available.\n");
        return;
    }

    tempFile = fopen("temp.dat", "wb");
    if (tempFile == NULL) {
        printf("Error creating temporary file!\n");
        fclose(file);
        return;
    }

    while(fread(&book, sizeof(Book), 1, file)) {
        if (book.id == bookId) {
            found = 1;
            if (!book.is_available) {
                book.is_available = 1;

                // Update borrow record
                recordFile = fopen(RECORDS_FILE, "rb+");
                if (recordFile != NULL) {
                    while(fread(&record, sizeof(BorrowRecord), 1, recordFile)) {
                        if (record.user_id == userId && record.book_id == bookId && record.return_date == 0) {
                            record.return_date = time(NULL);
                            fseek(recordFile, -sizeof(BorrowRecord), SEEK_CUR);
                            fwrite(&record, sizeof(BorrowRecord), 1, recordFile);
                            recordFound = 1;
                            break;
                        }
                    }
                    fclose(recordFile);
                }

                if (recordFound) {
                    printf("Book '%s' returned successfully.\n", book.title);
                } else {
                    printf("Borrow record not found.\n");
                }
            } else {
                printf("Book is already available.\n");
            }
        }
        fwrite(&book, sizeof(Book), 1, tempFile);
    }

    if (!found) {
        printf("Book not found.\n");
    }

    fclose(file);
    fclose(tempFile);

    remove(BOOKS_FILE);
    rename("temp.dat", BOOKS_FILE);
}

void calculateFine(int userId) {
    BorrowRecord record;
    FILE *recordFile;
    time_t currentTime = time(NULL);
    int daysOverdue;
    float fineRate = 1.0; // $1 per day
    float totalFine = 0.0;
    int hasRecords = 0;

    printf("\n=== Calculate Fine ===\n");

    recordFile = fopen(RECORDS_FILE, "rb");
    if (recordFile == NULL) {
        printf("No borrow records found.\n");
        return;
    }

    printf("%-10s %-10s %-15s %-15s %s\n", "User ID", "Book ID", "Borrow Date", "Return Date", "Fine");
    printf("------------------------------------------------------------\n");

    while(fread(&record, sizeof(BorrowRecord), 1, recordFile)) {
        if (record.user_id == userId) {
            hasRecords = 1;
            if (record.return_date == 0) {
                // Book not yet returned
                daysOverdue = (currentTime - record.borrow_date) / (60 * 60 * 24) - 14; // Assuming 14 days borrowing period
                if (daysOverdue > 0) {
                    record.fine = daysOverdue * fineRate;
                    totalFine += record.fine;
                }
                printf("%-10d %-10d %-15ld %-15s $%.2f\n",
                       record.user_id, record.book_id,
                       record.borrow_date, "Not returned",
                       daysOverdue > 0 ? record.fine : 0.0);
            } else {
                // Book already returned
                printf("%-10d %-10d %-15ld %-15ld $%.2f\n",
                       record.user_id, record.book_id,
                       record.borrow_date, record.return_date,
                       record.fine);
                totalFine += record.fine;
            }
        }
    }

    if (!hasRecords) {
        printf("No borrow records found for this user.\n");
    } else {
        printf("\nTotal fine: $%.2f\n", totalFine);
    }

    fclose(recordFile);
}

void saveUser(User user) {
    FILE *file = fopen(USERS_FILE, "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&user, sizeof(User), 1, file);
    fclose(file);
}

void saveRecord(BorrowRecord record) {
    FILE *file = fopen(RECORDS_FILE, "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fwrite(&record, sizeof(BorrowRecord), 1, file);
    fclose(file);
}
