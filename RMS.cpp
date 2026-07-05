#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STAFF 50
#define MAX_STUDENTS 100
#define STAFF_FILE "staff.dat"
#define STUDENT_FILE "students.dat"

// --- Data Structures ---
typedef struct {
    int id;
    char name[50];
    char role[20]; // "Teacher" or "HOD"
} Staff;

typedef struct {
    int id;
    char name[50];
    char department[50];
    float marks;
    int attendance; // Percentage (0-100)
} Student;

// --- Global Databases ---
Staff staffDb[MAX_STAFF];
int staffCount = 0;

Student studentDb[MAX_STUDENTS];
int studentCount = 0;
void saveStudents();
void loadStudents();

void saveStaff();
void loadStaff();


// --- Mock Data Initialization ---
void initData() {
    // Initial Staff
    staffDb[0] = (Staff){101, "Dr. Smith", "HOD"};
    staffDb[1] = (Staff){102, "Prof. Davis", "Teacher"};
    staffCount = 2;

    // Initial Students
    studentDb[0] = (Student){201, "Alice Brown", "Computer Science", 85.5, 92};
    studentDb[1] = (Student){202, "Bob Miller", "Electrical Eng", 42.0, 78};
    studentDb[2] = (Student){203, "Charlie Green", "Computer Science", 91.0, 95};
    studentCount = 3;
}

// --- Common Helper Functions ---
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pressEnter() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void saveStudents()
{
    FILE *fp = fopen(STUDENT_FILE, "wb");

    if(fp == NULL)
    {
        printf("Error opening student file!\n");
        return;
    }

    fwrite(&studentCount, sizeof(int), 1, fp);
    fwrite(studentDb, sizeof(Student), studentCount, fp);

    fclose(fp);
}
void loadStudents()
{
    FILE *fp = fopen(STUDENT_FILE, "rb");

    if(fp == NULL)
        return;

    fread(&studentCount, sizeof(int), 1, fp);
    fread(studentDb, sizeof(Student), studentCount, fp);

    fclose(fp);
}
void saveStaff()
{
    FILE *fp = fopen(STAFF_FILE, "wb");

    if(fp == NULL)
    {
        printf("Error opening staff file!\n");
        return;
    }

    fwrite(&staffCount, sizeof(int), 1, fp);
    fwrite(staffDb, sizeof(Staff), staffCount, fp);

    fclose(fp);
}
void loadStaff()
{
    FILE *fp = fopen(STAFF_FILE, "rb");

    if(fp == NULL)
        return;

    fread(&staffCount, sizeof(int), 1, fp);
    fread(staffDb, sizeof(Staff), staffCount, fp);

    fclose(fp);
}
// ==========================================
// 1. ADMIN FUNCTIONS
// ==========================================
void adminMenu() {
    int choice;
    while(1) {
        clearScreen();
        printf("=== ADMIN PANEL ===\n");
        printf("1. Add Staff (Teacher/HOD)\n");
        printf("2. Delete Staff\n");
        printf("3. Edit/Update Staff\n");
        printf("4. Search Staff\n");
        printf("5. View Staff\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 6) break;

        switch(choice) {
            case 1: // Add Staff
                if (staffCount >= MAX_STAFF) {
                    printf("Database full!\n");
                } else {
                    Staff s;
                    printf("Enter Staff ID: "); scanf("%d", &s.id);
                    printf("Enter Name: "); scanf(" %[^\n]s", s.name);
                    printf("Enter Role (Teacher/HOD): "); scanf("%s", s.role);
                    staffDb[staffCount++] = s;
                    saveStaff();
                    printf("Staff added successfully!\n");
                }
                pressEnter();
                break;

            case 2: // Delete Staff
                {
                    int id, found = 0;
                    printf("Enter Staff ID to delete: "); scanf("%d", &id);
                    for(int i = 0; i < staffCount; i++) {
                        if(staffDb[i].id == id) {
                            found = 1;
                            for(int j = i; j < staffCount - 1; j++) {
                                staffDb[j] = staffDb[j+1];
                            }
                            staffCount--;
                            saveStaff();
                            printf("Staff deleted successfully!\n");
                            break;
                        }
                    }
                    if(!found) printf("Staff not found!\n");
                }
                pressEnter();
                break;

            case 3: // Edit Staff
                {
                    int id, found = 0;
                    printf("Enter Staff ID to update: "); scanf("%d", &id);
                    for(int i = 0; i < staffCount; i++) {
                        if(staffDb[i].id == id) {
                            found = 1;
                            printf("Enter New Name: "); scanf(" %[^\n]s", staffDb[i].name);
                            printf("Enter New Role (Teacher/HOD): "); scanf("%s", staffDb[i].role);
                            saveStaff();
                            printf("Staff updated successfully!\n");
                            break;
                        }
                    }
                    if(!found) printf("Staff not found!\n");
                }
                pressEnter();
                break;

            case 4: // Search Staff
                {
                    int id, found = 0;
                    printf("Enter Staff ID to search: "); scanf("%d", &id);
                    for(int i = 0; i < staffCount; i++) {
                        if(staffDb[i].id == id) {
                            found = 1;
                            printf("\nStaff Found:\nID: %d | Name: %s | Role: %s\n", staffDb[i].id, staffDb[i].name, staffDb[i].role);
                            break;
                        }
                    }
                    if(!found) printf("Staff not found!\n");
                }
                pressEnter();
                break;

            case 5: // View All Staff
                printf("\n--- STAFF LIST ---\n");
                for(int i = 0; i < staffCount; i++) {
                    printf("ID: %d | Name: %s | Role: %s\n", staffDb[i].id, staffDb[i].name, staffDb[i].role);
                }
                pressEnter();
                break;

            default:
                printf("Invalid choice!\n");
                pressEnter();
        }
    }
}

// ==========================================
// 2. HOD FUNCTIONS
// ==========================================
void hodMenu() {
    int choice;
    while(1) {
        clearScreen();
        printf("=== HOD PANEL ===\n");
        printf("1. Add Student\n");
        printf("2. Delete Student\n");
        printf("3. Edit Student\n");
        printf("4. Search Student\n");
        printf("5. View Student (Filtered View Options)\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 6) break;

        switch(choice) {
            case 1: // Add Student
                if (studentCount >= MAX_STUDENTS) {
                    printf("Student database full!\n");
                } else {
                    Student s;
                    printf("Enter Student ID: "); scanf("%d", &s.id);
                    printf("Enter Name: "); scanf(" %[^\n]s", s.name);
                    printf("Enter Department: "); scanf(" %[^\n]s", s.department);
                    s.marks = 0.0;     // Initial empty marks
                    s.attendance = 0;   // Initial empty attendance
                    studentDb[studentCount++] = s;
                    saveStudents();
                    printf("Student record added successfully!\n");
                }
                pressEnter();
                break;

            case 2: // Delete Student
                {
                    int id, found = 0;
                    printf("Enter Student ID to delete: "); scanf("%d", &id);
                    for(int i = 0; i < studentCount; i++) {
                        if(studentDb[i].id == id) {
                            found = 1;
                            for(int j = i; j < studentCount - 1; j++) {
                                studentDb[j] = studentDb[j+1];
                            }
                            studentCount--;
                            saveStudents();
                            printf("Student deleted successfully!\n");
                            break;
                        }
                    }
                    if(!found) printf("Student not found!\n");
                }
                pressEnter();
                break;

            case 3: // Edit Student
                {
                    int id, found = 0;
                    printf("Enter Student ID to edit: "); scanf("%d", &id);
                    for(int i = 0; i < studentCount; i++) {
                        if(studentDb[i].id == id) {
                            found = 1;
                            printf("Enter New Name: "); scanf(" %[^\n]s", studentDb[i].name);
                            printf("Enter New Department: "); scanf(" %[^\n]s", studentDb[i].department);
                            saveStudents();
                            printf("Student updated successfully!\n");
                            break;
                        }
                    }
                    if(!found) printf("Student not found!\n");
                }
                pressEnter();
                break;

            case 4: // Search Student
                {
                    int id, found = 0;
                    printf("Enter Student ID to search: "); scanf("%d", &id);
                    for(int i = 0; i < studentCount; i++) {
                        if(studentDb[i].id == id) {
                            found = 1;
                            printf("\nStudent Found:\nID: %d | Name: %s | Dept: %s\n", studentDb[i].id, studentDb[i].name, studentDb[i].department);
                            break;
                        }
                    }
                    if(!found) printf("Student not found!\n");
                }
                pressEnter();
                break;

            case 5: // View Student Sub-Menu
                {
                    int viewChoice;
                    printf("\nView Options:\n1. View by Name\n2. View by ID\n3. View by Department\nChoose: ");
                    scanf("%d", &viewChoice);
                    
                    if(viewChoice == 1) {
                        char searchName[50];
                        printf("Enter Exact Name to View: "); scanf(" %[^\n]s", searchName);
                        for(int i=0; i<studentCount; i++) {
                            if(strcmp(studentDb[i].name, searchName) == 0)
                                printf("Name: %s | ID: %d | Dept: %s\n", studentDb[i].name, studentDb[i].id, studentDb[i].department);
                        }
                    } else if(viewChoice == 2) {
                        int searchId;
                        printf("Enter ID to View: "); scanf("%d", &searchId);
                        for(int i=0; i<studentCount; i++) {
                            if(studentDb[i].id == searchId)
                                printf("ID: %d | Name: %s | Dept: %s\n", studentDb[i].id, studentDb[i].name, studentDb[i].department);
                        }
                    } else if(viewChoice == 3) {
                        char searchDept[50];
                        printf("Enter Department Name to Filter: "); scanf(" %[^\n]s", searchDept);
                        for(int i=0; i<studentCount; i++) {
                            if(strcmp(studentDb[i].department, searchDept) == 0)
                                printf("Dept: %s | ID: %d | Name: %s\n", studentDb[i].department, studentDb[i].id, studentDb[i].name);
                        }
                    } else {
                        printf("Invalid View choice.\n");
                    }
                }
                pressEnter();
                break;

            default:
                printf("Invalid choice!\n");
                pressEnter();
        }
    }
}

// ==========================================
// 3. TEACHER FUNCTIONS
// ==========================================
void teacherMenu() {
    int choice;
    while(1) {
        clearScreen();
        printf("=== TEACHER PANEL ===\n");
        printf("1. View Students (Course-wise / Dept-wise)\n");
        printf("2. Search Student\n");
        printf("3. Add Marks\n");
        printf("4. Edit Marks\n");
        printf("5. Delete Marks\n");
        printf("6. View Student Details (Name, ID, Dept, Attendance)\n");
        printf("7. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 7) break;

        switch(choice) {
            case 1: // View Students course-wise (Simulated via Dept matching)
                {
                    char course[50];
                    printf("Enter Course/Department to view: "); scanf(" %[^\n]s", course);
                    printf("\n--- Class Roll for %s ---\n", course);
                    for(int i=0; i<studentCount; i++) {
                        if(strcmp(studentDb[i].department, course) == 0) {
                            printf("ID: %d | Name: %s\n", studentDb[i].id, studentDb[i].name);
                        }
                    }
                }
                pressEnter();
                break;

            case 2:
                {
                    int id, found = 0;
                    printf("Enter Student ID to search: "); scanf("%d", &id);
                    for(int i = 0; i < studentCount; i++) {
                        if(studentDb[i].id == id) {
                            found = 1;
                            printf("Found! ID: %d | Name: %s\n", studentDb[i].id, studentDb[i].name);
                            break;
                        }
                    }
                    if(!found) printf("Student not found!\n");
                }
                pressEnter();
                break;

            case 3: // Add Marks
            case 4: // Edit Marks (Functionally same as updating the variable)
                {
                    int id, found = 0;
                    printf("Enter Student ID to assign/change marks: "); scanf("%d", &id);
                    for(int i = 0; i < studentCount; i++) {
                        if(studentDb[i].id == id) {
                            found = 1;
                            printf("Current Marks: %.2f\n", studentDb[i].marks);
                            printf("Enter New Marks: "); scanf("%f", &studentDb[i].marks);
                            saveStudents();
                            printf("Marks updated successfully!\n");
                            saveStudents();
                            break;
                        }
                    }
                    if(!found) printf("Student not found!\n");
                }
                pressEnter();
                break;

            case 5: // Delete Marks
                {
                    int id, found = 0;
                    printf("Enter Student ID to clear marks: "); scanf("%d", &id);
                    for(int i = 0; i < studentCount; i++) {
                        if(studentDb[i].id == id) {
                            found = 1;
                            studentDb[i].marks = 0.0; // Resetting to zero represents deleted
                            saveStudents();
                            printf("Marks cleared to 0.0 successfully!\n");
                            break;
                        }
                    }
                    if(!found) printf("Student not found!\n");
                }
                pressEnter();
                break;

            case 6: // Comprehensive student details view (Includes Attendance)
                printf("\n--- STUDENT GRADES & ATTENDANCE RECORD ---\n");
                for(int i = 0; i < studentCount; i++) {
                    printf("Name: %-15s | ID: %d | Dept: %-15s | Attendance: %d%% | Marks: %.2f\n", 
                           studentDb[i].name, studentDb[i].id, studentDb[i].department, studentDb[i].attendance, studentDb[i].marks);
                }
                pressEnter();
                break;

            default:
                printf("Invalid choice!\n");
                pressEnter();
        }
    }
}

// ==========================================
// 4. STUDENT FUNCTIONS
// ==========================================
void studentMenu() {
    int id, found = 0;
    clearScreen();
    printf("=== STUDENT LOGIN ===\n");
    printf("Enter your Student ID to verify: ");
    scanf("%d", &id);

    // Find if student exists
    int currentStudentIndex = -1;
    for(int i = 0; i < studentCount; i++) {
        if(studentDb[i].id == id) {
            found = 1;
            currentStudentIndex = i;
            break;
        }
    }

    if(!found) {
        printf("Access Denied! Invalid Student ID.\n");
        pressEnter();
        return;
    }

    int choice;
    while(1) {
        clearScreen();
        printf("=== WELCOME %s ===\n", studentDb[currentStudentIndex].name);
        printf("1. View Own Record\n");
        printf("2. View Marks\n");
        printf("3. View Attendance\n");
        printf("4. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 4) break;

        switch(choice) {
            case 1: // View complete profile
                printf("\n--- YOUR PROFILE ---\n");
                printf("ID        : %d\n", studentDb[currentStudentIndex].id);
                printf("Name      : %s\n", studentDb[currentStudentIndex].name);
                printf("Department: %s\n", studentDb[currentStudentIndex].department);
                printf("Marks     : %.2f\n", studentDb[currentStudentIndex].marks);
                printf("Attendance: %d%%\n", studentDb[currentStudentIndex].attendance);
                pressEnter();
                break;

            case 2: // View only marks
                printf("\nYour Registered Marks: %.2f\n", studentDb[currentStudentIndex].marks);
                pressEnter();
                break;

            case 3: // View only attendance
                printf("\nYour Tracked Attendance: %d%%\n", studentDb[currentStudentIndex].attendance);
                pressEnter();
                break;

            default:
                printf("Invalid choice!\n");
                pressEnter();
        }
    }
}

// ==============================================
// MAIN GATEWAY LOOPS (LOGIN SIMULATION)
// ==========================================
int main() {

    loadStudents();
    loadStaff();

    // Agar file pehli baar run ho rahi hai
    if(studentCount == 0 && staffCount == 0)
    {
        initData();      // Default records memory mein load karega

        saveStudents();  // students.dat ban jayegi
        saveStaff();     // staff.dat ban jayegi
    }

    int roleChoice;

    while(1) {
        clearScreen();
        printf("=============================================\n");
        printf("||   STUDENT RECORD MANAGEMENT SYSTEM APP   ||\n");
        printf("=============================================\n");
        printf("Select Your Identity Role:\n");
        printf("1. Admin\n");
        printf("2. HOD\n");
        printf("3. Teacher\n");
        printf("4. Student\n");
        printf("5. Exit Application\n");
        printf("-------------------------------------\n");
        printf("Enter choice: ");
        scanf("%d", &roleChoice);

        if (roleChoice == 5) {
            printf("\nExiting System. Goodbye!\n");
            break;
        }

        switch(roleChoice) {
            case 1:
                printf("\nEntering Admin Console...\n");
                adminMenu();
                break;

            case 2:
                printf("\nEntering HOD Dashboard...\n");
                hodMenu();
                break;

            case 3:
                printf("\nEntering Teacher Dashboard...\n");
                teacherMenu();
                break;

            case 4:
                studentMenu();
                break;

            default:
                printf("Invalid selection!\n");
                pressEnter();
        }
    }

    return 0;
}
