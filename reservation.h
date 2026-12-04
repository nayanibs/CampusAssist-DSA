#ifndef RESERVATION_H
#define RESERVATION_H

typedef struct ReservationNode {
    int requestId;
    int studentId;
    int bookId;
    struct ReservationNode *next;
} ReservationNode;

void clearReservations(void);
void reserveBook(int studentId, int bookId);
int processNextReservation(int bookId);
void viewWaitingList(int bookId);
void viewAllReservations(void);
void cancelReservation(int studentId, int bookId);
int getReservationCount(void);
void saveReservationsToFile(const char *filename);
void loadReservationsFromFile(const char *filename);

#endif
