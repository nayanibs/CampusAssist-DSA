#ifndef LIBRARY_H
#define LIBRARY_H

typedef struct Book {
    int id;
    char title[60];
    char author[50];
    int totalCopies;
    int availableCopies;
    struct Book *left;
    struct Book *right;
} Book;

typedef struct BorrowRecord {
    int studentId;
    int bookId;
    struct BorrowRecord *next;
} BorrowRecord;

void clearLibrary(void);
void addBook(int id, const char *title, const char *author, int copies);
Book* searchBookById(int id);
void searchBookByTitle(const char *title);
void updateBook(int id);
void removeBook(int id);
void displayCatalog(void);
void displayBooksSortedByTitle(void);
int issueBook(int studentId, int bookId);
void returnBook(int studentId, int bookId);
void displayIssuedBooks(void);
void getLibraryStats(int *totalTitles, int *totalCopies, int *availableCopies, int *issuedCount);
void saveLibraryToFile(const char *bookFile, const char *borrowFile);
void loadLibraryFromFile(const char *bookFile, const char *borrowFile);

#endif
