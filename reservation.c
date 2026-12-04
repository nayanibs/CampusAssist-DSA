#include <stdio.h>
#include <stdlib.h>
#include "reservation.h"
#include "student.h"
#include "library.h"

static ReservationNode *front = NULL;
static ReservationNode *rear = NULL;
static int nextRequestId = 1;

void clearReservations(void) {
    ReservationNode *temp;
    while (front != NULL) {
        temp = front;
        front = front->next;
        free(temp);
    }
    rear = NULL;
    nextRequestId = 1;
}

void reserveBook(int studentId, int bookId) {
    Book *b;
    ReservationNode *curr, *node;

    if (!findStudent(studentId)) {
        printf("Error: Student ID %d is not registered.\n", studentId);
        return;
    }
    b = searchBookById(bookId);
    if (!b) {
        printf("Error: Book ID %d not found.\n", bookId);
        return;
    }
    if (b->availableCopies > 0) {
        printf("Copies are available (%d). Issue the book directly instead of reserving.\n", b->availableCopies);
        return;
    }

    /* Prevent duplicate reservation by the same student for the same book */
    for (curr = front; curr != NULL; curr = curr->next) {
        if (curr->studentId == studentId && curr->bookId == bookId) {
            printf("Student %d is already in the waiting list for Book %d.\n", studentId, bookId);
            return;
        }
    }

    node = (ReservationNode *)malloc(sizeof(ReservationNode));
    node->requestId = nextRequestId++;
    node->studentId = studentId;
    node->bookId = bookId;
    node->next = NULL;

    if (rear == NULL) {
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
    printf("Reservation #%d placed: Student %d added to waiting list for '%s'.\n",
           node->requestId, studentId, b->title);
}

int processNextReservation(int bookId) {
    ReservationNode *curr = front, *prev = NULL;
    int sid, reqId;

    while (curr != NULL) {
        if (curr->bookId == bookId) {
            /* Dequeue matching node in FIFO order */
            if (prev == NULL) front = curr->next;
            else prev->next = curr->next;
            if (curr == rear) rear = prev;

            sid = curr->studentId;
            reqId = curr->requestId;
            free(curr);

            /* Verify student is still valid/registered */
            if (findStudent(sid) != NULL) {
                printf("Offering returned Book %d to next waiting Student %d (Request #%d)...\n",
                       bookId, sid, reqId);
                return issueBook(sid, bookId);
            } else {
                printf("Skipped invalid/removed Student %d (Request #%d) in waiting list.\n", sid, reqId);
                curr = (prev == NULL) ? front : prev->next;
                continue;
            }
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

void viewWaitingList(int bookId) {
    Book *b = searchBookById(bookId);
    int pos = 1;
    ReservationNode *curr;
    Student *s;

    if (!b) {
        printf("Book ID %d not found.\n", bookId);
        return;
    }
    printf("\n--- Waiting List for '%s' (Book ID %d) ---\n", b->title, bookId);
    for (curr = front; curr != NULL; curr = curr->next) {
        if (curr->bookId == bookId) {
            s = findStudent(curr->studentId);
            printf("%d. Request #%d | Student ID: %d (%s)\n",
                   pos++, curr->requestId, curr->studentId, s ? s->name : "Invalid/Removed");
        }
    }
    if (pos == 1) {
        printf("No pending reservations for this book.\n");
    }
}

void viewAllReservations(void) {
    ReservationNode *curr;
    Book *b;
    Student *s;

    if (!front) {
        printf("No active reservations across the library.\n");
        return;
    }
    printf("\n--- All Active Book Reservations (FIFO Order) ---\n");
    for (curr = front; curr != NULL; curr = curr->next) {
        b = searchBookById(curr->bookId);
        s = findStudent(curr->studentId);
        printf("Req #%d | Book %d (%s) | Student %d (%s)\n",
               curr->requestId, curr->bookId, b ? b->title : "Unknown",
               curr->studentId, s ? s->name : "Invalid");
    }
}

void cancelReservation(int studentId, int bookId) {
    ReservationNode *curr = front, *prev = NULL;
    while (curr != NULL) {
        if (curr->studentId == studentId && curr->bookId == bookId) {
            if (prev == NULL) front = curr->next;
            else prev->next = curr->next;
            if (curr == rear) rear = prev;
            printf("Cancelled Reservation #%d for Student %d on Book %d.\n",
                   curr->requestId, studentId, bookId);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("No matching reservation found to cancel.\n");
}

int getReservationCount(void) {
    int count = 0;
    ReservationNode *curr;
    for (curr = front; curr != NULL; curr = curr->next) {
        count++;
    }
    return count;
}

void saveReservationsToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    ReservationNode *curr;
    if (!fp) return;
    for (curr = front; curr != NULL; curr = curr->next) {
        fprintf(fp, "%d %d %d\n", curr->requestId, curr->studentId, curr->bookId);
    }
    fclose(fp);
}

void loadReservationsFromFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    int reqId, sid, bid;
    ReservationNode *node;

    if (!fp) return;
    while (fscanf(fp, "%d %d %d\n", &reqId, &sid, &bid) == 3) {
        node = (ReservationNode *)malloc(sizeof(ReservationNode));
        node->requestId = reqId;
        node->studentId = sid;
        node->bookId = bid;
        node->next = NULL;
        if (rear == NULL) front = rear = node;
        else { rear->next = node; rear = node; }
        if (reqId >= nextRequestId) nextRequestId = reqId + 1;
    }
    fclose(fp);
}
