#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50
#define MAX_NAME 50

typedef struct {
    int roll_no;
    char name[MAX_NAME];
    float marks[5];  // 5 subjects
    float total;
    float average;
    char grade;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

char calculateGrade(float avg) {
    if (avg >= 90) return 'A';
    else if (avg >= 80) return 'B';
    else if (avg >= 70) return 'C';
    else if (avg >= 60) return 'D';
    else return 'F';
}

void addStudent() {
    if (student_count >= MAX_STUDENTS) {
        printf("\n Maximum student limit reached!\n");
        return;
    }
    
    Student s;
    printf("\n=== ADD NEW STUDENT ===\n");
    
    printf("Enter Roll Number: ");
    scanf("%d", &s.roll_no);
    getchar(); // Clear newline
    
    printf("Enter Student Name: ");
    fgets(s.name, MAX_NAME, stdin);
    s.name[strcspn(s.name, "\n")] = 0; // Remove newline
    
    s.total = 0;
    printf("\nEnter marks for 5 subjects (out of 100):\n");
    for (int i = 0; i < 5; i++) {
        printf("Subject %d: ", i + 1);
        scanf("%f", &s.marks[i]);
        s.total += s.marks[i];
    }
    
    s.average = s.total / 5.0;
    s.grade = calculateGrade(s.average);
    
    students[student_count++] = s;
    printf("\n Student added successfully!\n");
}

void displayAllStudents() {
    if (student_count == 0) {
        printf("\n No students found!\n");
        return;
    }
    
    printf("\n=== ALL STUDENTS ===\n");
    printf("%-10s %-20s %-10s %-10s %-10s\n", "Roll No", "Name", "Total", "Average", "Grade");
    printf("---------------------------------------------------------------\n");
    
    for (int i = 0; i < student_count; i++) {
        printf("%-10d %-20s %-10.2f %-10.2f %-10c\n",
               students[i].roll_no,
               students[i].name,
               students[i].total,
               students[i].average,
               students[i].grade);
    }
}

void searchStudent() {
    int roll;
    printf("\nEnter Roll Number to search: ");
    scanf("%d", &roll);
    
    for (int i = 0; i < student_count; i++) {
        if (students[i].roll_no == roll) {
            printf("\n=== STUDENT DETAILS ===\n");
            printf("Roll Number: %d\n", students[i].roll_no);
            printf("Name: %s\n", students[i].name);
            printf("\nSubject-wise Marks:\n");
            for (int j = 0; j < 5; j++) {
                printf("  Subject %d: %.2f\n", j + 1, students[i].marks[j]);
            }
            printf("\nTotal Marks: %.2f\n", students[i].total);
            printf("Average: %.2f\n", students[i].average);
            printf("Grade: %c\n", students[i].grade);
            return;
        }
    }
    
    printf("\n Student not found!\n");
}

void displayToppers() {
    if (student_count == 0) {
        printf("\n No students found!\n");
        return;
    }
    
    // Find highest average
    float max_avg = students[0].average;
    for (int i = 1; i < student_count; i++) {
        if (students[i].average > max_avg) {
            max_avg = students[i].average;
        }
    }
    
    printf("\n=== TOP PERFORMERS ===\n");
    printf("Highest Average: %.2f\n\n", max_avg);
    
    for (int i = 0; i < student_count; i++) {
        if (students[i].average == max_avg) {
            printf(" %s (Roll No: %d) - Average: %.2f - Grade: %c\n",
                   students[i].name,
                   students[i].roll_no,
                   students[i].average,
                   students[i].grade);
        }
    }
}

void deleteStudent() {
    int roll;
    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &roll);
    
    for (int i = 0; i < student_count; i++) {
        if (students[i].roll_no == roll) {
            // Shift all students after this one
            for (int j = i; j < student_count - 1; j++) {
                students[j] = students[j + 1];
            }
            student_count--;
            printf("\n Student deleted successfully!\n");
            return;
        }
    }
    
    printf("\n Student not found!\n");
}

void displayStatistics() {
    if (student_count == 0) {
        printf("\n No students found!\n");
        return;
    }
    
    float total_avg = 0;
    int grade_count[5] = {0}; // A, B, C, D, F
    
    for (int i = 0; i < student_count; i++) {
        total_avg += students[i].average;
        
        switch(students[i].grade) {
            case 'A': grade_count[0]++; break;
            case 'B': grade_count[1]++; break;
            case 'C': grade_count[2]++; break;
            case 'D': grade_count[3]++; break;
            case 'F': grade_count[4]++; break;
        }
    }
    
    printf("\n=== CLASS STATISTICS ===\n");
    printf("Total Students: %d\n", student_count);
    printf("Class Average: %.2f\n\n", total_avg / student_count);
    
    printf("Grade Distribution:\n");
    printf("  A Grade: %d students\n", grade_count[0]);
    printf("  B Grade: %d students\n", grade_count[1]);
    printf("  C Grade: %d students\n", grade_count[2]);
    printf("  D Grade: %d students\n", grade_count[3]);
    printf("  F Grade: %d students\n", grade_count[4]);
}

void displayMenu() {
    printf("\n╔════════════════════════════════════════\n");
    printf("║   STUDENT GRADE MANAGEMENT SYSTEM      ║\n");
    printf("╚════════════════════════════════════════╝\n");
    printf("\n1. Add New Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student\n");
    printf("4. Display Top Performers\n");
    printf("5. Delete Student\n");
    printf("6. Class Statistics\n");
    printf("7. Exit\n");
    printf("\nEnter your choice: ");
}

int main() {
    int choice;
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                displayToppers();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                displayStatistics();
                break;
            case 7:
                printf("\n Thank you for using the system!\n");
                exit(0);
            default:
                printf("\n Invalid choice! Please try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
    
    return 0;
}
