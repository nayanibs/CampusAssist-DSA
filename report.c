#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "report.h"
#include "student.h"
#include "library.h"
#include "reservation.h"
#include "complaint.h"

void displayCampusSummary(void) {
    int totalTitles, totalCopies, availableCopies, issuedCount;
    int pending, inProgress, resolved;

    getLibraryStats(&totalTitles, &totalCopies, &availableCopies, &issuedCount);
    getComplaintStats(&pending, &inProgress, &resolved);

    printf("\n================ CAMPUS ASSIST SUMMARY REPORT ================\n");
    printf("Registered Students        : %d\n", getStudentCount());
    printf("Library Book Titles        : %d\n", totalTitles);
    printf("Total / Available Copies   : %d / %d\n", totalCopies, availableCopies);
    printf("Currently Issued Books     : %d\n", issuedCount);
    printf("Active Book Reservations   : %d\n", getReservationCount());
    printf("Complaints (Pend/Prog/Res) : %d / %d / %d\n", pending, inProgress, resolved);
    printf("==============================================================\n");
}

void displaySortedReportsMenu(void) {
    int opt;
    printf("\n--- Sorted Reports ---\n");
    printf("1. Students Sorted by Name\n");
    printf("2. Students Sorted by CGPA (Highest First)\n");
    printf("3. Library Books Sorted by Title\n");
    printf("4. Complaints Sorted by Priority\n");
    printf("5. Complaints Sorted by Status\n");
    printf("Select report: ");
    scanf("%d", &opt);

    switch (opt) {
        case 1: displayStudentsSorted(1); break;
        case 2: displayStudentsSorted(3); break;
        case 3: displayBooksSortedByTitle(); break;
        case 4: displayComplaintsSorted(1); break;
        case 5: displayComplaintsSorted(2); break;
        default: printf("Invalid report option.\n");
    }
}

void runPerformanceBenchmark(void) {
    int sizes[4] = {100, 1000, 5000, 10000};
    int numSizes = 4;
    int lookups = 2000;
    int s, i, N, bstKey, queryKey;
    clock_t start;
    double hashMs, linearMs, bstMs;

    /* Backup current live records to temporary files before benchmarking */
    saveStudentsToFile("tmp_students.txt");
    saveLibraryToFile("tmp_books.txt", "tmp_borrows.txt");

    printf("\n================ COMPARATIVE PERFORMANCE STUDY ================\n");
    printf("Measuring %d lookups per input size N (time in milliseconds):\n\n", lookups);
    printf("%-10s %-20s %-20s %-20s\n", "Input N", "Hash Lookup O(1)", "Linear Scan O(n)", "BST Search O(log n)");
    printf("----------------------------------------------------------------------\n");

    for (s = 0; s < numSizes; s++) {
        N = sizes[s];
        clearStudentTable();
        clearLibrary();

        for (i = 1; i <= N; i++) {
            registerStudent(i, "BenchStudent", "CSE", 8.5f);
            /* Insert balanced-spread IDs into BST */
            bstKey = (int)(((unsigned int)i * 2654435761U) % (unsigned int)(N * 10)) + 1;
            addBook(bstKey, "BenchBook", "BenchAuthor", 3);
        }

        start = clock();
        for (i = 1; i <= lookups; i++) {
            findStudent((i * 13) % N + 1);
        }
        hashMs = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        start = clock();
        for (i = 1; i <= lookups; i++) {
            findStudentLinear((i * 13) % N + 1);
        }
        linearMs = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        start = clock();
        for (i = 1; i <= lookups; i++) {
            queryKey = (int)((((unsigned int)((i * 13) % N + 1)) * 2654435761U) % (unsigned int)(N * 10)) + 1;
            searchBookById(queryKey);
        }
        bstMs = ((double)(clock() - start) / CLOCKS_PER_SEC) * 1000.0;

        printf("%-10d %-20.4f %-20.4f %-20.4f\n", N, hashMs, linearMs, bstMs);
    }
    printf("======================================================================\n");

    /* Restore live records */
    clearStudentTable();
    clearLibrary();
    loadStudentsFromFile("tmp_students.txt");
    loadLibraryFromFile("tmp_books.txt", "tmp_borrows.txt");
    remove("tmp_students.txt");
    remove("tmp_books.txt");
    remove("tmp_borrows.txt");
}
