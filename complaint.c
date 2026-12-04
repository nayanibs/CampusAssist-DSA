#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "complaint.h"
#include "student.h"

static Complaint heap[MAX_COMPLAINTS];
static int heapSize = 0;

static Complaint archive[MAX_COMPLAINTS];
static int archiveCount = 0;

static int nextComplaintId = 1;

void clearComplaints(void) {
    heapSize = 0;
    archiveCount = 0;
    nextComplaintId = 1;
}

static const char* priorityLabel(int p) {
    switch (p) {
        case 4: return "Critical";
        case 3: return "High";
        case 2: return "Medium";
        default: return "Low";
    }
}

static const char* statusLabel(int s) {
    if (s == 0) return "Pending";
    if (s == 1) return "In Progress";
    return "Resolved";
}

/* Max-Heap comparator: higher priority first; smaller ID (earlier) breaks ties */
static int isHigherPriority(Complaint a, Complaint b) {
    if (a.priority != b.priority) return a.priority > b.priority;
    return a.id < b.id;
}

static void swapComplaints(Complaint *a, Complaint *b) {
    Complaint temp = *a;
    *a = *b;
    *b = temp;
}

static void heapifyUp(int idx) {
    while (idx > 0 && isHigherPriority(heap[idx], heap[(idx - 1) / 2])) {
        swapComplaints(&heap[idx], &heap[(idx - 1) / 2]);
        idx = (idx - 1) / 2;
    }
}

static void heapifyDown(int idx) {
    int best = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heapSize && isHigherPriority(heap[left], heap[best])) best = left;
    if (right < heapSize && isHigherPriority(heap[right], heap[best])) best = right;

    if (best != idx) {
        swapComplaints(&heap[idx], &heap[best]);
        heapifyDown(best);
    }
}

void submitComplaint(int studentId, const char *category, const char *desc, int priority) {
    Complaint c;

    if (!findStudent(studentId)) {
        printf("Error: Student ID %d is not registered.\n", studentId);
        return;
    }
    if (priority < 1 || priority > 4) {
        printf("Invalid priority. Use 4 (Critical), 3 (High), 2 (Medium), or 1 (Low).\n");
        return;
    }
    if (heapSize >= MAX_COMPLAINTS) {
        printf("Complaint queue is full.\n");
        return;
    }

    c.id = nextComplaintId++;
    c.studentId = studentId;
    strncpy(c.category, category, 29);
    c.category[29] = '\0';
    strncpy(c.description, desc, 99);
    c.description[99] = '\0';
    c.priority = priority;
    c.status = 0; /* Pending */

    heap[heapSize] = c;
    heapifyUp(heapSize++);
    printf("Complaint #%d registered under '%s' with %s priority.\n",
           c.id, c.category, priorityLabel(priority));
}

void processNextComplaint(void) {
    Complaint top;

    if (heapSize == 0) {
        printf("No pending complaints in queue.\n");
        return;
    }
    top = heap[0];
    heap[0] = heap[--heapSize];
    heapifyDown(0);

    top.status = 1; /* Move to In Progress */
    archive[archiveCount++] = top;

    printf("Selected Next Complaint #%d | Student: %d | Priority: %s | %s: %s [Status: In Progress]\n",
           top.id, top.studentId, priorityLabel(top.priority), top.category, top.description);
}

void updateComplaintStatus(int complaintId, int newStatus) {
    int i, j;
    Complaint c;

    if (newStatus < 0 || newStatus > 2) {
        printf("Invalid status. Use 0 (Pending), 1 (In Progress), or 2 (Resolved).\n");
        return;
    }
    for (i = 0; i < archiveCount; i++) {
        if (archive[i].id == complaintId) {
            if (newStatus == 0) {
                /* Re-queue back into pending heap */
                c = archive[i];
                c.status = 0;
                for (j = i; j < archiveCount - 1; j++) archive[j] = archive[j + 1];
                archiveCount--;
                heap[heapSize] = c;
                heapifyUp(heapSize++);
            } else {
                archive[i].status = newStatus;
            }
            printf("Complaint #%d updated to [%s].\n", complaintId, statusLabel(newStatus));
            return;
        }
    }
    for (i = 0; i < heapSize; i++) {
        if (heap[i].id == complaintId) {
            if (newStatus == 0) {
                printf("Complaint #%d is already Pending.\n", complaintId);
                return;
            }
            c = heap[i];
            c.status = newStatus;
            heap[i] = heap[--heapSize];
            heapifyDown(i);
            archive[archiveCount++] = c;
            printf("Complaint #%d updated to [%s].\n", complaintId, statusLabel(newStatus));
            return;
        }
    }
    printf("Complaint #%d not found.\n", complaintId);
}

void viewStudentComplaints(int studentId) {
    int found = 0;
    int i;

    printf("\n--- Complaints Submitted by Student %d ---\n", studentId);
    for (i = 0; i < heapSize; i++) {
        if (heap[i].studentId == studentId) {
            printf("#%d | %-12s | Pri: %-8s | %-11s | %s\n",
                   heap[i].id, heap[i].category, priorityLabel(heap[i].priority),
                   statusLabel(heap[i].status), heap[i].description);
            found = 1;
        }
    }
    for (i = 0; i < archiveCount; i++) {
        if (archive[i].studentId == studentId) {
            printf("#%d | %-12s | Pri: %-8s | %-11s | %s\n",
                   archive[i].id, archive[i].category, priorityLabel(archive[i].priority),
                   statusLabel(archive[i].status), archive[i].description);
            found = 1;
        }
    }
    if (!found) printf("No complaints found for Student %d.\n", studentId);
}

void displayAllComplaints(void) {
    int i;

    printf("\n--- Pending Complaints (%d) ---\n", heapSize);
    for (i = 0; i < heapSize; i++) {
        printf("#%d | Stu: %d | %-12s | Pri: %-8s | %s\n",
               heap[i].id, heap[i].studentId, heap[i].category,
               priorityLabel(heap[i].priority), heap[i].description);
    }
    printf("\n--- In Progress & Resolved Complaints (%d) ---\n", archiveCount);
    for (i = 0; i < archiveCount; i++) {
        printf("#%d | Stu: %d | %-12s | Pri: %-8s | [%s] %s\n",
               archive[i].id, archive[i].studentId, archive[i].category,
               priorityLabel(archive[i].priority), statusLabel(archive[i].status), archive[i].description);
    }
}

static int cmpByPriority(const void *a, const void *b) {
    Complaint *c1 = (Complaint *)a;
    Complaint *c2 = (Complaint *)b;
    if (c1->priority != c2->priority) return c2->priority - c1->priority;
    return c1->id - c2->id;
}

static int cmpByStatus(const void *a, const void *b) {
    Complaint *c1 = (Complaint *)a;
    Complaint *c2 = (Complaint *)b;
    if (c1->status != c2->status) return c1->status - c2->status;
    return c2->priority - c1->priority;
}

void displayComplaintsSorted(int sortBy) {
    int total = heapSize + archiveCount;
    int idx = 0;
    int i;
    Complaint *all;

    if (total == 0) {
        printf("No complaints recorded.\n");
        return;
    }
    all = (Complaint *)malloc(total * sizeof(Complaint));
    for (i = 0; i < heapSize; i++) all[idx++] = heap[i];
    for (i = 0; i < archiveCount; i++) all[idx++] = archive[i];

    qsort(all, total, sizeof(Complaint), (sortBy == 1) ? cmpByPriority : cmpByStatus);

    printf("\n%-5s %-8s %-14s %-10s %-12s %s\n", "ID", "StuID", "Category", "Priority", "Status", "Description");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < total; i++) {
        printf("#%-4d %-8d %-14s %-10s %-12s %s\n",
               all[i].id, all[i].studentId, all[i].category,
               priorityLabel(all[i].priority), statusLabel(all[i].status), all[i].description);
    }
    free(all);
}

void getComplaintStats(int *pending, int *inProgress, int *resolved) {
    int i;
    *pending = heapSize;
    *inProgress = 0;
    *resolved = 0;
    for (i = 0; i < archiveCount; i++) {
        if (archive[i].status == 1) (*inProgress)++;
        else if (archive[i].status == 2) (*resolved)++;
    }
}

void saveComplaintsToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    int i;

    if (!fp) return;
    for (i = 0; i < heapSize; i++) {
        fprintf(fp, "%d|%d|%s|%s|%d|%d\n",
                heap[i].id, heap[i].studentId, heap[i].category,
                heap[i].description, heap[i].priority, heap[i].status);
    }
    for (i = 0; i < archiveCount; i++) {
        fprintf(fp, "%d|%d|%s|%s|%d|%d\n",
                archive[i].id, archive[i].studentId, archive[i].category,
                archive[i].description, archive[i].priority, archive[i].status);
    }
    fclose(fp);
}

void loadComplaintsFromFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    Complaint c;

    if (!fp) return;
    while (fscanf(fp, "%d|%d|%29[^|]|%99[^|]|%d|%d\n",
                  &c.id, &c.studentId, c.category, c.description, &c.priority, &c.status) == 6) {
        if (c.id >= nextComplaintId) nextComplaintId = c.id + 1;
        if (c.status == 0) {
            heap[heapSize] = c;
            heapifyUp(heapSize++);
        } else {
            archive[archiveCount++] = c;
        }
    }
    fclose(fp);
}
