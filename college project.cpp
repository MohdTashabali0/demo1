#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    char course[50];
    char branch[50];
};

void addStudent();
void viewStudents();
void searchStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\n====== Student Record Management System ======\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                printf("Exiting program... Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addStudent() {
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "ab"); // append binary
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    getchar(); // clear buffer

    printf("Enter Student Name: ");
    fgets(s.name, 50, stdin);
    s.name[strcspn(s.name, "\n")] = 0; // remove newline

    printf("Enter Age: ");
    scanf("%d", &s.age);
    getchar(); // clear buffer again

    printf("Enter Course: ");
    fgets(s.course, 50, stdin);
    s.course[strcspn(s.course, "\n")] = 0;

    printf("Enter Branch: ");
    fgets(s.branch, 50, stdin);
    s.branch[strcspn(s.branch, "\n")] = 0;

    fwrite(&s, sizeof(struct Student), 1, fp);
    fclose(fp);

    printf("Student added successfully!\n");
}

void viewStudents() {
    struct Student s;
    FILE *fp;

    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-20s %-20s\n", "ID", "Name", "Age", "Course", "Branch");
    printf("-------------------------------------------------------------------------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        printf("%-10d %-20s %-10d %-20s %-20s\n", s.id, s.name, s.age, s.course, s.branch);
    }

    fclose(fp);
}

void searchStudent() {
    struct Student s;
    FILE *fp;
    int id, found = 0;

    printf("Enter student ID to search: ");
    scanf("%d", &id);

    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.id == id) {
            printf("\nRecord Found:\n");
            printf("ID: %d\nName: %s\nAge: %d\nCourse: %s\nBranch: %s\n",
                   s.id, s.name, s.age, s.course, s.branch);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student with ID %d not found!\n", id);

    fclose(fp);
}

void deleteStudent() {
    struct Student s;
    FILE *fp, *temp;
    int id, found = 0;

    printf("Enter student ID to delete: ");
    scanf("%d", &id);

    fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, fp)) {
        if (s.id != id) {
            fwrite(&s, sizeof(struct Student), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("Student deleted successfully!\n");
    else
        printf("Student with ID %d not found!\n", id);
}
