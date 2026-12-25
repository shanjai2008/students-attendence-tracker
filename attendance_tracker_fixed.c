

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 50
#define STUDENT_FILE "students.dat"
#define ATTENDANCE_FILE "attendance.dat"

/* Structure 1: stores student details */
typedef struct {
    int id;
    char name[NAME_SIZE];
} Student;

/* Structure 2: stores attendance details */
typedef struct {
    int id;
    int present;
    int total;
} Attendance;

void addStudent(void);
void markAttendance(void);
void displayRecords(void);
void searchStudent(void);

int main(void)
{
    int choice;

    do {
         printf("\n===== STUDENT ATTENDANCE TRACKER =====\n");
         printf("1. Add Student\n");
         printf("2. Mark Attendance\n");
         printf("3. Display All Records\n");
         printf("4. Search Student\n");
         printf("5. Exit\n");
         printf("Enter your choice: ");

         if (scanf("%d", &choice) != 1) {
             printf("Invalid input. Please enter a number.\n");
             while (getchar() != '\n') { }
             choice = 0;
             continue;
         }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: markAttendance(); break;
            case 3: displayRecords(); break;
            case 4: searchStudent(); break;
            case 5: printf("Thank you. Program closed.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}

/* Adds a student and creates an attendance record */
void addStudent(void)
{
    FILE *sf, *af;
    Student s, temp;
    Attendance a;
    int found = 0;

    printf("Enter student ID: ");
    if (scanf("%d", &s.id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n') { }
        return;
    }

    sf = fopen(STUDENT_FILE, "ab+");
    if (sf == NULL) {



        printf("Unable to open student file.\n");
        return;
    }

    rewind(sf);
    while (fread(&temp, sizeof(Student), 1, sf) == 1) {
        if (temp.id == s.id) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Student ID already exists.\n");
        fclose(sf);
        return;
    }

    printf("Enter student name (one word): ");
    scanf("%49s", s.name);

    if (fwrite(&s, sizeof(Student), 1, sf) != 1) {
        printf("Unable to save student.\n");
        fclose(sf);
        return;
    }
    fclose(sf);

    a.id = s.id;
    a.present = 0;
    a.total = 0;

    af = fopen(ATTENDANCE_FILE, "ab");
    if (af == NULL) {
        printf("Unable to open attendance file.\n");
        return;
    }
    fwrite(&a, sizeof(Attendance), 1, af);
    fclose(af);

    printf("Student added successfully.\n");
}

/* Records one attendance entry: 1 = Present, 0 = Absent */
void markAttendance(void)
{
    FILE *fp;
    Attendance a;
    int id, status, found = 0;

    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n') { }
        return;
    }

    printf("Enter attendance (1 = Present, 0 = Absent): ");
    if (scanf("%d", &status) != 1 || (status != 0 && status != 1)) {
        printf("Enter only 1 or 0.\n");
        while (getchar() != '\n') { }
        return;
    }

    fp = fopen(ATTENDANCE_FILE, "rb+");
    if (fp == NULL) {
        printf("No attendance file found. Add a student first.\n");
        return;
    }

    while (fread(&a, sizeof(Attendance), 1, fp) == 1) {
        if (a.id == id) {
            a.total++;
            if (status == 1)
                a.present++;

            fseek(fp, -(long)sizeof(Attendance), SEEK_CUR);
            fwrite(&a, sizeof(Attendance), 1, fp);




            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
         printf("Attendance updated successfully.\n");
    else
         printf("Student ID not found.\n");
}

/* Displays student details and attendance percentage */
void displayRecords(void)
{
    FILE *sf, *af;
    Student s;
    Attendance a;
    int found;

    sf = fopen(STUDENT_FILE, "rb");
    if (sf == NULL) {
        printf("No student records available.\n");
        return;
    }

    printf("\nID     NAME                 PRESENT TOTAL PERCENTAGE\n");
    printf("------------------------------------------------------\n");

    while (fread(&s, sizeof(Student), 1, sf) == 1) {
        found = 0;
        af = fopen(ATTENDANCE_FILE, "rb");
        if (af == NULL)
            continue;

        while (fread(&a, sizeof(Attendance), 1, af) == 1) {
            if (a.id == s.id) {
                float percentage = 0.0f;
                if (a.total > 0)
                    percentage = (float)a.present / a.total * 100.0f;

                  printf("%-6d %-20s %-8d %-6d %6.2f%%\n",
                         s.id, s.name, a.present, a.total, percentage);
                  found = 1;
                  break;
            }
        }
        fclose(af);

        if (!found)
            printf("%-6d %-20s Attendance record unavailable\n",
                    s.id, s.name);
    }

    fclose(sf);
}

/* Searches and displays one student's record */
void searchStudent(void)
{
    FILE *sf, *af;
    Student s;
    Attendance a;
    int id, found = 0;

    printf("Enter student ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        while (getchar() != '\n') { }
        return;
    }

    sf = fopen(STUDENT_FILE, "rb");
    if (sf == NULL) {
        printf("No student records available.\n");
        return;
    }





    while (fread(&s, sizeof(Student), 1, sf) == 1) {
        if (s.id == id) {
            found = 1;
            printf("\nStudent ID   : %d\n", s.id);
            printf("Student Name : %s\n", s.name);
            break;
        }
    }
    fclose(sf);

    if (!found) {
        printf("Student not found.\n");
        return;
    }

    af = fopen(ATTENDANCE_FILE, "rb");
    if (af == NULL) {
        printf("Attendance file not found.\n");
        return;
    }

    while (fread(&a, sizeof(Attendance), 1, af) == 1) {
        if (a.id == id) {
            float percentage = 0.0f;
            if (a.total > 0)
                percentage = (float)a.present / a.total * 100.0f;

            printf("Present      : %d\n", a.present);
            printf("Total        : %d\n", a.total);
            printf("Percentage   : %.2f%%\n", percentage);
            break;
        }
    }
    fclose(af);
}




