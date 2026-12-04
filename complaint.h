#ifndef COMPLAINT_H
#define COMPLAINT_H

#define MAX_COMPLAINTS 500

typedef struct {
    int id;
    int studentId;
    char category[30];
    char description[100];
    int priority; /* 4: Critical, 3: High, 2: Medium, 1: Low */
    int status;   /* 0: Pending, 1: In Progress, 2: Resolved */
} Complaint;

void clearComplaints(void);
void submitComplaint(int studentId, const char *category, const char *desc, int priority);
void processNextComplaint(void);
void updateComplaintStatus(int complaintId, int newStatus);
void viewStudentComplaints(int studentId);
void displayAllComplaints(void);
void displayComplaintsSorted(int sortBy); /* 1: Priority, 2: Status */
void getComplaintStats(int *pending, int *inProgress, int *resolved);
void saveComplaintsToFile(const char *filename);
void loadComplaintsFromFile(const char *filename);

#endif
