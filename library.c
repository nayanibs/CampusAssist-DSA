#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"
#include "student.h"
#include "reservation.h"

static Book *root = NULL;
static BorrowRecord *borrowHead = NULL;

static void freeBookTree(Book *node) {
    if (!node) return;
    freeBookTree(node->left);
    freeBookTree(node->right);
    free(node);
}

void clearLibrary(void) {
    BorrowRecord *temp;
    freeBookTree(root);
    root = NULL;
    while (borrowHead != NULL) {
        temp = borrowHead;
        borrowHead = borrowHead->next;
        free(temp);
    }
}

static Book* createBookNode(int id, const char *title, const char *author, int copies) {
    Book *b = (Book *)malloc(sizeof(Book));
    if (!b) return NULL;
    b->id = id;
    strncpy(b->title, title, 59);
    b->title[59] = '\0';
    strncpy(b->author, author, 49);
    b->author[49] = '\0';
    b->totalCopies = copies;
    b->availableCopies = copies;
    b->left = b->right = NULL;
    return b;
}

static Book* insertBST(Book *node, int id, const char *title, const char *author, int copies) {
    if (!node) return createBookNode(id, title, author, copies);
    if (id < node->id) {
        node->left = insertBST(node->left, id, title, author, copies);
    } else if (id > node->id) {
        node->right = insertBST(node->right, id, title, author, copies);
    } else {
        printf("Book ID %d already exists.\n", id);
    }
    return node;
}

void addBook(int id, const char *title, const char *author, int copies) {
    if (copies < 0) {
        printf("Total copies cannot be negative.\n");
        return;
    }
    root = insertBST(root, id, title, author, copies);
}

static Book* findBST(Book *node, int id) {
    if (!node || node->id == id) return node;
    return (id < node->id) ? findBST(node->left, id) : findBST(node->right, id);
}

Book* searchBookById(int id) {
    return findBST(root, id);
}

static void searchTitleHelper(Book *node, const char *title, int *found) {
    if (!node) return;
    searchTitleHelper(node->left, title, found);
    if (strstr(node->title, title) != NULL) {
        printf("ID: %d | Title: %s | Author: %s | Available: %d/%d\n",
               node->id, node->title, node->author, node->availableCopies, node->totalCopies);
        *found = 1;
    }
    searchTitleHelper(node->right, title, found);
}

void searchBookByTitle(const char *title) {
    int found = 0;
    searchTitleHelper(root, title, &found);
    if (!found) {
        printf("No books found matching '%s'.\n", title);
    }
}

void updateBook(int id) {
    Book *b = searchBookById(id);
    int newTotal, issued;

    if (!b) {
        printf("Book ID %d not found.\n", id);
        return;
    }
    issued = b->totalCopies - b->availableCopies;
    printf("Enter new Title: ");
    scanf(" %59[^\n]", b->title);
    printf("Enter new Author: ");
    scanf(" %49[^\n]", b->author);
    printf("Enter new Total Copies (currently %d issued): ", issued);
    scanf("%d", &newTotal);
    if (newTotal < issued) {
        printf("Error: Total copies cannot be less than currently issued copies (%d).\n", issued);
        return;
    }
    b->totalCopies = newTotal;
    b->availableCopies = newTotal - issued;
    printf("Book updated successfully.\n");
}

static Book* minValueNode(Book *node) {
    while (node && node->left != NULL) node = node->left;
    return node;
}

static Book* deleteBST(Book *node, int id, int *deleted) {
    Book *temp;
    int dummy = 0;

    if (!node) return NULL;
    if (id < node->id) {
        node->left = deleteBST(node->left, id, deleted);
    } else if (id > node->id) {
        node->right = deleteBST(node->right, id, deleted);
    } else {
        if (node->availableCopies < node->totalCopies) {
            printf("Cannot remove book %d while copies are still issued.\n", id);
            return node;
        }
        *deleted = 1;
        if (!node->left) {
            temp = node->right;
            free(node);
            return temp;
        } else if (!node->right) {
            temp = node->left;
            free(node);
            return temp;
        }
        temp = minValueNode(node->right);
        node->id = temp->id;
        strcpy(node->title, temp->title);
        strcpy(node->author, temp->author);
        node->totalCopies = temp->totalCopies;
        node->availableCopies = temp->availableCopies;
        node->right = deleteBST(node->right, temp->id, &dummy);
    }
    return node;
}

void removeBook(int id) {
    int deleted = 0;
    root = deleteBST(root, id, &deleted);
    if (deleted) printf("Book %d removed from catalog.\n", id);
    else printf("Book %d not found or could not be removed.\n", id);
}

static void inorderDisplay(Book *node) {
    if (!node) return;
    inorderDisplay(node->left);
    printf("%-6d %-28s %-20s %d/%d\n",
           node->id, node->title, node->author, node->availableCopies, node->totalCopies);
    inorderDisplay(node->right);
}

void displayCatalog(void) {
    if (!root) {
        printf("Library catalog is empty.\n");
        return;
    }
    printf("\n%-6s %-28s %-20s %s\n", "ID", "Title", "Author", "Avail/Total");
    printf("-------------------------------------------------------------------\n");
    inorderDisplay(root);
}

static int countBooks(Book *node) {
    if (!node) return 0;
    return 1 + countBooks(node->left) + countBooks(node->right);
}

static void collectBooks(Book *node, Book **arr, int *idx) {
    if (!node) return;
    collectBooks(node->left, arr, idx);
    arr[(*idx)++] = node;
    collectBooks(node->right, arr, idx);
}

static int cmpBookTitle(const void *a, const void *b) {
    Book *b1 = *(Book **)a;
    Book *b2 = *(Book **)b;
    return strcmp(b1->title, b2->title);
}

void displayBooksSortedByTitle(void) {
    int n = countBooks(root);
    int idx = 0;
    int i;
    Book **arr;

    if (n == 0) {
        printf("Library catalog is empty.\n");
        return;
    }
    arr = (Book **)malloc(n * sizeof(Book *));
    collectBooks(root, arr, &idx);
    qsort(arr, n, sizeof(Book *), cmpBookTitle);

    printf("\n%-6s %-28s %-20s %s\n", "ID", "Title", "Author", "Avail/Total");
    printf("-------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-6d %-28s %-20s %d/%d\n",
               arr[i]->id, arr[i]->title, arr[i]->author, arr[i]->availableCopies, arr[i]->totalCopies);
    }
    free(arr);
}

int issueBook(int studentId, int bookId) {
    Book *b;
    BorrowRecord *rec;

    if (!findStudent(studentId)) {
        printf("Error: Student ID %d is not registered.\n", studentId);
        return 0;
    }
    b = searchBookById(bookId);
    if (!b) {
        printf("Error: Book ID %d not found.\n", bookId);
        return 0;
    }
    if (b->availableCopies <= 0) {
        printf("No copies available for '%s'. Place a reservation instead.\n", b->title);
        return 0;
    }
    b->availableCopies--;

    rec = (BorrowRecord *)malloc(sizeof(BorrowRecord));
    rec->studentId = studentId;
    rec->bookId = bookId;
    rec->next = borrowHead;
    borrowHead = rec;

    printf("Book '%s' (ID %d) issued to Student %d.\n", b->title, bookId, studentId);
    return 1;
}

void returnBook(int studentId, int bookId) {
    BorrowRecord *curr = borrowHead, *prev = NULL;
    Book *b;

    while (curr != NULL && !(curr->studentId == studentId && curr->bookId == bookId)) {
        prev = curr;
        curr = curr->next;
    }
    if (!curr) {
        printf("Error: No active borrow record for Student %d and Book %d.\n", studentId, bookId);
        return;
    }
    if (prev == NULL) borrowHead = curr->next;
    else prev->next = curr->next;
    free(curr);

    b = searchBookById(bookId);
    if (!b) return;
    b->availableCopies++;
    printf("Book '%s' (ID %d) returned by Student %d.\n", b->title, bookId, studentId);

    /* Automatically offer returned copy to next eligible student in FIFO queue */
    processNextReservation(bookId);
}

void displayIssuedBooks(void) {
    BorrowRecord *r;
    Book *b;
    Student *s;

    if (!borrowHead) {
        printf("No books are currently issued.\n");
        return;
    }
    printf("\n--- Currently Issued Books ---\n");
    for (r = borrowHead; r != NULL; r = r->next) {
        b = searchBookById(r->bookId);
        s = findStudent(r->studentId);
        printf("Book ID: %d (%s) -> Student ID: %d (%s)\n",
               r->bookId, b ? b->title : "Unknown",
               r->studentId, s ? s->name : "Unknown");
    }
}

static void accumulateStats(Book *node, int *titles, int *totCopies, int *availCopies) {
    if (!node) return;
    accumulateStats(node->left, titles, totCopies, availCopies);
    (*titles)++;
    (*totCopies) += node->totalCopies;
    (*availCopies) += node->availableCopies;
    accumulateStats(node->right, titles, totCopies, availCopies);
}

void getLibraryStats(int *totalTitles, int *totalCopies, int *availableCopies, int *issuedCount) {
    BorrowRecord *r;
    *totalTitles = *totalCopies = *availableCopies = *issuedCount = 0;
    accumulateStats(root, totalTitles, totalCopies, availableCopies);
    for (r = borrowHead; r != NULL; r = r->next) {
        (*issuedCount)++;
    }
}

static void saveBooksHelper(Book *node, FILE *fp) {
    if (!node) return;
    fprintf(fp, "%d|%s|%s|%d|%d\n",
            node->id, node->title, node->author, node->totalCopies, node->availableCopies);
    saveBooksHelper(node->left, fp);
    saveBooksHelper(node->right, fp);
}

void saveLibraryToFile(const char *bookFile, const char *borrowFile) {
    FILE *fp = fopen(bookFile, "w");
    BorrowRecord *r;

    if (fp) {
        saveBooksHelper(root, fp);
        fclose(fp);
    }
    fp = fopen(borrowFile, "w");
    if (fp) {
        for (r = borrowHead; r != NULL; r = r->next) {
            fprintf(fp, "%d %d\n", r->studentId, r->bookId);
        }
        fclose(fp);
    }
}

void loadLibraryFromFile(const char *bookFile, const char *borrowFile) {
    FILE *fp = fopen(bookFile, "r");
    int id, tot, avail, sid, bid;
    char title[60], author[50];
    Book *b;
    BorrowRecord *rec;

    if (fp) {
        while (fscanf(fp, "%d|%59[^|]|%49[^|]|%d|%d\n", &id, title, author, &tot, &avail) == 5) {
            addBook(id, title, author, tot);
            b = searchBookById(id);
            if (b) b->availableCopies = avail;
        }
        fclose(fp);
    }
    fp = fopen(borrowFile, "r");
    if (fp) {
        while (fscanf(fp, "%d %d\n", &sid, &bid) == 2) {
            rec = (BorrowRecord *)malloc(sizeof(BorrowRecord));
            rec->studentId = sid;
            rec->bookId = bid;
            rec->next = borrowHead;
            borrowHead = rec;
        }
        fclose(fp);
    }
}
