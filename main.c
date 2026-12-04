#include <stdio.h>
#include "student.h"
#include "library.h"
#include "reservation.h"
#include "complaint.h"
#include "report.h"

static void saveAllRecords(void) {
    saveStudentsToFile("students.txt");
    saveLibraryToFile("books.txt", "borrows.txt");
    saveReservationsToFile("reservations.txt");
    saveComplaintsToFile("complaints.txt");
}

static void loadAllRecords(void) {
    initStudentTable();
    loadStudentsFromFile("students.txt");
    loadLibraryFromFile("books.txt", "borrows.txt");
    loadReservationsFromFile("reservations.txt");
    loadComplaintsFromFile("complaints.txt");
}

static void studentMenu(void) {
    int choice, sid, bid, pri;
    char keyword[60], category[30], desc[100];
    Student *s;
    Book *b;

    while (1) {
        printf("\n--- STUDENT PORTAL ---\n");
        printf("1. View My Profile\n");
        printf("2. Search Book by ID\n");
        printf("3. Search Book by Title\n");
        printf("4. View Full Library Catalog\n");
        printf("5. Borrow a Book\n");
        printf("6. Return a Book\n");
        printf("7. Reserve Unavailable Book\n");
        printf("8. Submit Maintenance/Service Complaint\n");
        printf("9. Check My Complaint Status\n");
        printf("0. Back to Role Selection\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("Enter Student ID: ");
                scanf("%d", &sid);
                s = findStudent(sid);
                if (s) printf("ID: %d | Name: %s | Dept: %s | CGPA: %.2f\n", s->id, s->name, s->dept, s->cgpa);
                else printf("Student ID %d not found.\n", sid);
                break;
            case 2:
                printf("Enter Book ID: ");
                scanf("%d", &bid);
                b = searchBookById(bid);
                if (b) printf("ID: %d | %s by %s | Available: %d/%d\n",
                              b->id, b->title, b->author, b->availableCopies, b->totalCopies);
                else printf("Book not found.\n");
                break;
            case 3:
                printf("Enter Title keyword: ");
                scanf(" %59[^\n]", keyword);
                searchBookByTitle(keyword);
                break;
            case 4:
                displayCatalog();
                break;
            case 5:
                printf("Enter Student ID & Book ID: ");
                scanf("%d %d", &sid, &bid);
                issueBook(sid, bid);
                break;
            case 6:
                printf("Enter Student ID & Book ID: ");
                scanf("%d %d", &sid, &bid);
                returnBook(sid, bid);
                break;
            case 7:
                printf("Enter Student ID & Book ID: ");
                scanf("%d %d", &sid, &bid);
                reserveBook(sid, bid);
                break;
            case 8:
                printf("Enter Student ID: ");
                scanf("%d", &sid);
                printf("Category (Classroom/Electrical/Water/Lab/Library): ");
                scanf(" %29[^\n]", category);
                printf("Priority (4:Critical, 3:High, 2:Medium, 1:Low): ");
                scanf("%d", &pri);
                printf("Description: ");
                scanf(" %99[^\n]", desc);
                submitComplaint(sid, category, desc, pri);
                break;
            case 9:
                printf("Enter Student ID: ");
                scanf("%d", &sid);
                viewStudentComplaints(sid);
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
}

static void adminMenu(void) {
    int choice, sid, bid, copies, cid, status, sortBy;
    char name[60], dept[50];
    float cgpa;

    while (1) {
        printf("\n--- ADMINISTRATOR PORTAL ---\n");
        printf("1. Register New Student        2. Update Student Details\n");
        printf("3. Remove Student              4. Display Students (Sorted)\n");
        printf("5. Add New Book                6. Update Book Details\n");
        printf("7. Remove Book                 8. View Issued Books\n");
        printf("9. View Book Waiting List      10. View All Reservations\n");
        printf("11. Cancel Reservation         12. Process Next Priority Complaint\n");
        printf("13. Update Complaint Status    14. View All Complaints\n");
        printf("15. Campus Summary Report      16. Sorted Reports\n");
        printf("17. Run Performance Benchmark  18. Save Records Now\n");
        printf("0. Back to Role Selection\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        switch (choice) {
            case 1:
                printf("Enter Student ID: "); scanf("%d", &sid);
                printf("Enter Name: "); scanf(" %49[^\n]", name);
                printf("Enter Department: "); scanf(" %29[^\n]", dept);
                printf("Enter CGPA: "); scanf("%f", &cgpa);
                if (registerStudent(sid, name, dept, cgpa)) printf("Student registered.\n");
                else printf("Registration failed (ID may already exist).\n");
                break;
            case 2:
                printf("Enter Student ID: "); scanf("%d", &sid);
                updateStudent(sid);
                break;
            case 3:
                printf("Enter Student ID: "); scanf("%d", &sid);
                removeStudent(sid);
                break;
            case 4:
                printf("Sort by (1: Name, 2: Department, 3: CGPA): "); scanf("%d", &sortBy);
                displayStudentsSorted(sortBy);
                break;
            case 5:
                printf("Enter Book ID & Total Copies: "); scanf("%d %d", &bid, &copies);
                printf("Enter Title: "); scanf(" %59[^\n]", name);
                printf("Enter Author: "); scanf(" %49[^\n]", dept);
                addBook(bid, name, dept, copies);
                printf("Book added.\n");
                break;
            case 6:
                printf("Enter Book ID: "); scanf("%d", &bid);
                updateBook(bid);
                break;
            case 7:
                printf("Enter Book ID: "); scanf("%d", &bid);
                removeBook(bid);
                break;
            case 8:
                displayIssuedBooks();
                break;
            case 9:
                printf("Enter Book ID: "); scanf("%d", &bid);
                viewWaitingList(bid);
                break;
            case 10:
                viewAllReservations();
                break;
            case 11:
                printf("Enter Student ID & Book ID: "); scanf("%d %d", &sid, &bid);
                cancelReservation(sid, bid);
                break;
            case 12:
                processNextComplaint();
                break;
            case 13:
                printf("Enter Complaint ID & New Status (0:Pending, 1:In Progress, 2:Resolved): ");
                scanf("%d %d", &cid, &status);
                updateComplaintStatus(cid, status);
                break;
            case 14:
                displayAllComplaints();
                break;
            case 15:
                displayCampusSummary();
                break;
            case 16:
                displaySortedReportsMenu();
                break;
            case 17:
                runPerformanceBenchmark();
                break;
            case 18:
                saveAllRecords();
                printf("All records saved to disk.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
}

int main(void) {
    int role;
    loadAllRecords();

    while (1) {
        printf("\n========================================\n");
        printf("   CampusAssist - Campus Management     \n");
        printf("========================================\n");
        printf("1. Student Portal\n");
        printf("2. Administrator Portal\n");
        printf("0. Save & Exit\n");
        printf("Select Role: ");
        if (scanf("%d", &role) != 1) break;

        if (role == 1) {
            studentMenu();
        } else if (role == 2) {
            adminMenu();
        } else if (role == 0) {
            saveAllRecords();
            printf("All records saved. Exiting CampusAssist.\n");
            break;
        } else {
            printf("Invalid selection.\n");
        }
    }
    return 0;
}
