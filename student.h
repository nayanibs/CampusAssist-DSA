#ifndef STUDENT_H
#define STUDENT_H

#define TABLE_SIZE 101

typedef struct Student {
    int id;
    char name[50];
    char dept[30];
    float cgpa;
    struct Student *next;
} Student;

void initStudentTable(void);
void clearStudentTable(void);
int registerStudent(int id, const char *name, const char *dept, float cgpa);
Student* findStudent(int id);
Student* findStudentLinear(int id);
void updateStudent(int id);
void removeStudent(int id);
void displayStudentsSorted(int sortBy); /* 1: Name, 2: Dept, 3: CGPA */
int getStudentCount(void);
void saveStudentsToFile(const char *filename);
void loadStudentsFromFile(const char *filename);

#endif
