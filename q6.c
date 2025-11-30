#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "members.dat"

typedef struct {
    int id;
    char name[100];
    char batch[20];
    char type[10];
    char regDate[12];
    char dob[12];
    char interest[10];
} Student;

Student* studentList = NULL;
int studentCount = 0;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void inputString(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

int isIdUnique(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (studentList[i].id == id) {
            return 0;
        }
    }
    return 1;
}

void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("No existing database found. Starting fresh.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    if (fileSize == 0) {
        fclose(fp);
        return;
    }

    Student temp;
    while (fread(&temp, sizeof(Student), 1, fp)) {

        studentList = (Student*)realloc(studentList, (studentCount + 1) * sizeof(Student));
        if (!studentList) {
            perror("Memory allocation failed during load");
            exit(1);
        }
        studentList[studentCount++] = temp;
    }

    printf("Database loaded successfully. %d records found.\n", studentCount);
    fclose(fp);
}

void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Error opening file for saving");
        return;
    }

    if (studentCount > 0) {
        size_t written = fwrite(studentList, sizeof(Student), studentCount, fp);
        if (written != studentCount) {
            printf("Error: Not all records were saved!\n");
        }
    }

    fclose(fp);
    printf("Database saved/synced successfully.\n");
}

void addStudent(Student s, const char *filename) {

    FILE *fp = fopen(filename, "ab");
    if (!fp) {
        perror("Error opening file for appending");
        return;
    }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    studentList = (Student*)realloc(studentList, (studentCount + 1) * sizeof(Student));
    if (!studentList) {
        perror("Memory allocation failed");
        exit(1);
    }
    studentList[studentCount] = s;
    studentCount++;

    printf("Student added successfully.\n");
}

void updateStudent(int studentID) {
    int foundIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (studentList[i].id == studentID) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Student ID %d not found.\n", studentID);
        return;
    }

    printf("Updating Record for: %s\n", studentList[foundIndex].name);
    printf("1. Update Batch\n");
    printf("2. Update Membership Type\n");
    printf("Choice: ");
    int choice;
    scanf("%d", &choice);
    clearBuffer();

    if (choice == 1) {
        printf("Enter new Batch (CS, SE, Cyber, AI): ");
        inputString(studentList[foundIndex].batch, 20);
    } else if (choice == 2) {
        printf("Enter new Membership (IEEE/ACM): ");
        inputString(studentList[foundIndex].type, 10);
    } else {
        printf("Invalid choice.\n");
        return;
    }

    saveDatabase(FILE_NAME);
}

void deleteStudent(int studentID) {
    int foundIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (studentList[i].id == studentID) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Student ID %d not found.\n", studentID);
        return;
    }

    for (int i = foundIndex; i < studentCount - 1; i++) {
        studentList[i] = studentList[i + 1];
    }

    studentCount--;

    if (studentCount > 0) {
        Student* temp = (Student*)realloc(studentList, studentCount * sizeof(Student));
        if (temp) studentList = temp;
    } else {
        free(studentList);
        studentList = NULL;
    }

    saveDatabase(FILE_NAME);
    printf("Student ID %d deleted.\n", studentID);
}

void viewAllStudents() {
    if (studentCount == 0) {
        printf("No records found.\n");
        return;
    }
    printf("\n%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Batch", "Type", "Interest");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-5d %-20s %-10s %-10s %-10s\n", 
            studentList[i].id, 
            studentList[i].name, 
            studentList[i].batch, 
            studentList[i].type, 
            studentList[i].interest);
    }
}

void generateReport() {
    char targetBatch[20];
    printf("Enter Batch to filter (CS/SE/Cyber Security/AI): ");
    clearBuffer();
    inputString(targetBatch, 20);

    printf("\n--- Report for Batch: %s ---\n", targetBatch);
    printf("%-5s %-20s %-10s\n", "ID", "Name", "Type");
    
    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(studentList[i].batch, targetBatch) == 0) {
            printf("%-5d %-20s %-10s\n", studentList[i].id, studentList[i].name, studentList[i].type);
            found = 1;
        }
    }
    if (!found) printf("No students found in this batch.\n");
}

int main() {
    loadDatabase(FILE_NAME);

    int choice;
    while (1) {
        printf("\n=== IEEE/ACM Manager ===\n");
        printf("1. Register New Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All Students\n");
        printf("5. Generate Report\n");
        printf("6. Exit\n");
        printf("Enter Choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }
        clearBuffer();

        if (choice == 1) {
            Student s;
            printf("Enter ID: ");
            scanf("%d", &s.id);
            clearBuffer();

            if (!isIdUnique(s.id)) {
                printf("Error: ID already exists!\n");
                continue;
            }

            printf("Enter Name: ");
            inputString(s.name, 100);
            printf("Enter Batch (CS/SE/Cyber Security/AI): ");
            inputString(s.batch, 20);
            printf("Enter Membership Type (IEEE/ACM): ");
            inputString(s.type, 10);
            printf("Enter Reg Date (YYYY-MM-DD): ");
            inputString(s.regDate, 12);
            printf("Enter DOB (YYYY-MM-DD): ");
            inputString(s.dob, 12);
            printf("Interest (IEEE/ACM/Both): ");
            inputString(s.interest, 10);

            addStudent(s, FILE_NAME);

        } else if (choice == 2) {
            int id;
            printf("Enter ID to update: ");
            scanf("%d", &id);
            updateStudent(id);

        } else if (choice == 3) {
            int id;
            printf("Enter ID to delete: ");
            scanf("%d", &id);
            deleteStudent(id);

        } else if (choice == 4) {
            viewAllStudents();

        } else if (choice == 5) {
            generateReport();

        } else if (choice == 6) {
            printf("Exiting... Data is already persisted.\n");
            break;
        } else {
            printf("Invalid Option.\n");
        }
    }

    free(studentList);
    return 0;
}