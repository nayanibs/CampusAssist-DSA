#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

static Student *hashTable[TABLE_SIZE];
static int studentCount = 0;

static int hashFunction(int id) {
    return abs(id) % TABLE_SIZE;
}

void initStudentTable(void) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }
    studentCount = 0;
}

void clearStudentTable(void) {
    int i;
    Student *curr, *temp;
    for (i = 0; i < TABLE_SIZE; i++) {
        curr = hashTable[i];
        while (curr != NULL) {
            temp = curr;
            curr = curr->next;
            free(temp);
        }
        hashTable[i] = NULL;
    }
    studentCount = 0;
}

int registerStudent(int id, const char *name, const char *dept, float cgpa) {
    Student *newStudent;
    int index;

    if (findStudent(id) != NULL) {
        return 0; /* Duplicate ID */
    }
    newStudent = (Student *)malloc(sizeof(Student));
    if (!newStudent) {
        printf("Memory allocation failed.\n");
        return 0;
    }
    newStudent->id = id;
    strncpy(newStudent->name, name, 49);
    newStudent->name[49] = '\0';
    strncpy(newStudent->dept, dept, 29);
    newStudent->dept[29] = '\0';
    newStudent->cgpa = cgpa;

    index = hashFunction(id);
    newStudent->next = hashTable[index];
    hashTable[index] = newStudent;
    studentCount++;
    return 1;
}

Student* findStudent(int id) {
    int index = hashFunction(id);
    Student *curr = hashTable[index];
    while (curr != NULL) {
        if (curr->id == id) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/* O(n) Linear search across buckets used for performance benchmarking */
Student* findStudentLinear(int id) {
    int i;
    Student *curr;
    for (i = 0; i < TABLE_SIZE; i++) {
        curr = hashTable[i];
        while (curr != NULL) {
            if (curr->id == id) {
                return curr;
            }
            curr = curr->next;
        }
    }
    return NULL;
}

void updateStudent(int id) {
    Student *s = findStudent(id);
    if (!s) {
        printf("Student with ID %d not found.\n", id);
        return;
    }
    printf("Current: %s | %s | %.2f\n", s->name, s->dept, s->cgpa);
    printf("Enter new Name: ");
    scanf(" %49[^\n]", s->name);
    printf("Enter new Department: ");
    scanf(" %29[^\n]", s->dept);
    printf("Enter new CGPA: ");
    scanf("%f", &s->cgpa);
    printf("Student record updated successfully.\n");
}

void removeStudent(int id) {
    int index = hashFunction(id);
    Student *curr = hashTable[index];
    Student *prev = NULL;

    while (curr != NULL) {
        if (curr->id == id) {
            if (prev == NULL) {
                hashTable[index] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            studentCount--;
            printf("Student %d removed successfully.\n", id);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Student with ID %d not found.\n", id);
}

static int compareStudents(Student *a, Student *b, int sortBy) {
    if (sortBy == 1) {
        return strcmp(a->name, b->name) <= 0;
    } else if (sortBy == 2) {
        return strcmp(a->dept, b->dept) <= 0;
    }
    return a->cgpa >= b->cgpa; /* Descending order for CGPA */
}

static void merge(Student **arr, int left, int mid, int right, int sortBy) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int i, j, k;

    Student **L = (Student **)malloc(n1 * sizeof(Student *));
    Student **R = (Student **)malloc(n2 * sizeof(Student *));

    for (i = 0; i < n1; i++) L[i] = arr[left + i];
    for (j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2) {
        if (compareStudents(L[i], R[j], sortBy)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

static void mergeSort(Student **arr, int left, int right, int sortBy) {
    int mid;
    if (left < right) {
        mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, sortBy);
        mergeSort(arr, mid + 1, right, sortBy);
        merge(arr, left, mid, right, sortBy);
    }
}

void displayStudentsSorted(int sortBy) {
    Student **arr;
    Student *curr;
    int idx = 0;
    int i;

    if (studentCount == 0) {
        printf("No students registered.\n");
        return;
    }
    arr = (Student **)malloc(studentCount * sizeof(Student *));
    for (i = 0; i < TABLE_SIZE; i++) {
        for (curr = hashTable[i]; curr != NULL; curr = curr->next) {
            arr[idx++] = curr;
        }
    }

    mergeSort(arr, 0, studentCount - 1, sortBy);

    printf("\n%-8s %-22s %-15s %-6s\n", "ID", "Name", "Department", "CGPA");
    printf("-------------------------------------------------------\n");
    for (i = 0; i < studentCount; i++) {
        printf("%-8d %-22s %-15s %.2f\n", arr[i]->id, arr[i]->name, arr[i]->dept, arr[i]->cgpa);
    }
    free(arr);
}

int getStudentCount(void) {
    return studentCount;
}

void saveStudentsToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    int i;
    Student *curr;

    if (!fp) return;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (curr = hashTable[i]; curr != NULL; curr = curr->next) {
            fprintf(fp, "%d|%s|%s|%.2f\n", curr->id, curr->name, curr->dept, curr->cgpa);
        }
    }
    fclose(fp);
}

void loadStudentsFromFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    int id;
    char name[50], dept[30];
    float cgpa;

    if (!fp) return;
    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%f\n", &id, name, dept, &cgpa) == 4) {
        registerStudent(id, name, dept, cgpa);
    }
    fclose(fp);
}
