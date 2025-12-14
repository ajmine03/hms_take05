
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- Platform-specific settings ---
#ifdef _WIN32
#define CLEAR_CMD "cls"
#else
#define CLEAR_CMD "clear"
#endif

// --- Constants ---
#define ADMIN_PASSWORD "admin123"
#define RECEPTION_PASSWORD "rece123"
#define MAX_LINE_LEN 1024
#define MAX_NAME_LEN 100

// --- Data Structures ---
struct Patient
{
    int id;
    char name[MAX_NAME_LEN];
    int age;
    char gender[20];
    char blood_group[10];
    char mobile[15];
};

struct Doctor
{
    int id;
    char name[MAX_NAME_LEN];
    char specialization[MAX_NAME_LEN];
};

// --- UTILITY FUNCTIONS ---

// Clears the console screen
void clearScreen()
{
    system(CLEAR_CMD);
}

// Pauses the program until the user presses Enter
void pauseProg()
{
    printf("\nPress Enter to continue...");
    while (getchar() != '\n')
        ;      // Consume any leftover characters
    getchar(); // Wait for the Enter key
}

// Safely reads a line of text, removing the trailing newline
void safeInput(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) != NULL)
    {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline
    }
}

// --- FILE HELPER FUNCTIONS ---

// Checks if an ID exists in a given file (returns 1 if yes, 0 if no)
int idExists(int id, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
        return 0; // File doesn't exist, so ID can't exist

    char line[MAX_LINE_LEN];
    int file_id;
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|", &file_id) == 1)
        {
            if (file_id == id)
            {
                fclose(file);
                return 1; // Found the ID
            }
        }
    }
    fclose(file);
    return 0; // ID not found
}

// --- TEAM MEMBER: AJMINE (Overview + Reception) ---

void registerPatient()
{
    struct Patient p;
    printf("\nEnter Patient ID: ");
    if (scanf("%d", &p.id) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ; // Clear buffer

    if (idExists(p.id, "patients.txt"))
    {
        printf("\nError: Patient ID %d already exists!\n", p.id);
        pauseProg();
        return;
    }

    printf("Enter Patient Name: ");
    safeInput(p.name, sizeof(p.name));
    printf("Enter Age: ");
    if (scanf("%d", &p.age) != 1)
    {
        printf("Invalid Age.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ; // Clear buffer
    printf("Enter Gender: ");
    safeInput(p.gender, sizeof(p.gender));
    printf("Enter Blood Group: ");
    safeInput(p.blood_group, sizeof(p.blood_group));
    printf("Enter Mobile Number: ");
    safeInput(p.mobile, sizeof(p.mobile));

    FILE *file = fopen("patients.txt", "a");
    if (file)
    {
        fprintf(file, "%d|%s|%d|%s|%s|%s\n", p.id, p.name, p.age, p.gender, p.blood_group, p.mobile);
        fclose(file);
        printf("\nPatient Registered Successfully!\n");
    }
    else
    {
        printf("\nError saving patient data.\n");
    }
    pauseProg();
}

void showAllPatients()
{
    FILE *file = fopen("patients.txt", "r");
    if (!file)
    {
        printf("\nNo patient records found.\n");
        pauseProg();
        return;
    }

    printf("\n--- All Patients ---\n");
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file))
    {
        printf("%s", line); // Print the whole line as is
    }
    fclose(file);
    pauseProg();
}

void bookAppointment()
{
    int pid, did;
    char date[20], time[20];
    printf("\nEnter Patient ID: ");
    if (scanf("%d", &pid) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (!idExists(pid, "patients.txt"))
    {
        printf("Error: Patient ID %d does not exist!\n", pid);
        pauseProg();
        return;
    }

    printf("Enter Doctor ID: ");
    if (scanf("%d", &did) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (!idExists(did, "doctors.txt"))
    {
        printf("Error: Doctor ID %d does not exist!\n", did);
        pauseProg();
        return;
    }

    printf("Enter Date (DD/MM/YYYY): ");
    safeInput(date, sizeof(date));
    printf("Enter Time (HH:MM): ");
    safeInput(time, sizeof(time));

    FILE *file = fopen("appointments.txt", "a");
    if (file)
    {
        fprintf(file, "%d|%d|%s|%s\n", pid, did, date, time);
        fclose(file);
        printf("\nAppointment booked successfully!\n");
    }
    else
    {
        printf("\nError saving appointment.\n");
    }
    pauseProg();
}

void receptionPortal()
{
    char password[50];
    int attempts = 3;
    while (attempts > 0)
    {
        printf("Enter Reception Password: ");
        safeInput(password, sizeof(password));
        if (strcmp(password, RECEPTION_PASSWORD) == 0)
            break;
        attempts--;
        printf("Incorrect password. %d attempts left.\n", attempts);
    }
    if (attempts == 0)
    {
        printf("Access denied.\n");
        pauseProg();
        return;
    }

    int choice;
    while (1)
    {
        clearScreen();
        printf("\n--- RECEPTION PORTAL ---\n");
        printf("1. Register New Patient\n");
        printf("2. Show All Patients\n");
        printf("3. Book Appointment\n");
        printf("4. Back to Main Menu\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ;

        if (choice == 1)
            registerPatient();
        else if (choice == 2)
            showAllPatients();
        else if (choice == 3)
            bookAppointment();
        else if (choice == 4)
            return;
        else
        {
            printf("Invalid choice!\n");
            pauseProg();
        }
    }
}

// --- TEAM MEMBER: NAIM (Doctor + Patient) ---

void viewPatientDetails()
{
    int id;
    printf("\nEnter your Patient ID: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (!idExists(id, "patients.txt"))
    {
        printf("Error: Patient ID %d does not exist!\n", id);
        pauseProg();
        return;
    }

    FILE *file = fopen("patients.txt", "r");
    printf("\n--- Your Details ---\n");
    char line[MAX_LINE_LEN];
    int found = 0;
    while (fgets(line, sizeof(line), file))
    {
        if (sscanf(line, "%d|", &id) == 1)
        {
            printf("%s", line);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Record not found.\n");
    fclose(file);
    pauseProg();
}

void writePrescription()
{
    int pid, did;
    char prescription[500];
    printf("\nEnter Patient ID: ");
    if (scanf("%d", &pid) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (!idExists(pid, "patients.txt"))
    {
        printf("Error: Patient ID %d does not exist!\n", pid);
        pauseProg();
        return;
    }

    printf("Enter Doctor ID: ");
    if (scanf("%d", &did) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (!idExists(did, "doctors.txt"))
    {
        printf("Error: Doctor ID %d does not exist!\n", did);
        pauseProg();
        return;
    }

    printf("Enter Prescription: ");
    safeInput(prescription, sizeof(prescription));

    FILE *file = fopen("prescriptions.txt", "a");
    if (file)
    {
        fprintf(file, "%d|%d|%s\n", pid, did, prescription);
        fclose(file);
        printf("\nPrescription saved!\n");
    }
    else
    {
        printf("\nError saving prescription.\n");
    }
    pauseProg();
}

void doctorPortal()
{
    int choice;
    while (1)
    {
        clearScreen();
        printf("\n--- DOCTOR PORTAL ---\n");
        printf("1. View All Patients\n");
        printf("2. Write Prescription\n");
        printf("3. Back to Main Menu\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ;

        if (choice == 1)
            showAllPatients();
        else if (choice == 2)
            writePrescription();
        else if (choice == 3)
            return;
        else
        {
            printf("Invalid choice!\n");
            pauseProg();
        }
    }
}

void patientPortal()
{
    int choice;
    while (1)
    {
        clearScreen();
        printf("\n--- PATIENT PORTAL ---\n");
        printf("1. View My Details\n");
        printf("2. View My Appointments\n");
        printf("3. View My Lab Reports\n");
        printf("4. View My Prescriptions\n");
        printf("5. Back to Main Menu\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ;

        if (choice == 1)
            viewPatientDetails();
        else if (choice == 2)
            printf("Feature to view appointments.\n"); // Placeholder
        else if (choice == 3)
            printf("Feature to view lab reports.\n"); // Placeholder
        else if (choice == 4)
            printf("Feature to view prescriptions.\n"); // Placeholder
        else if (choice == 5)
            return;
        else
        {
            printf("Invalid choice!\n");
            pauseProg();
        }
    }
}

// --- TEAM MEMBER: ZIHAD (Lab + Feedback) ---

void enterLabReport()
{
    int pid;
    char report[500];
    printf("\nEnter Patient ID: ");
    if (scanf("%d", &pid) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (!idExists(pid, "patients.txt"))
    {
        printf("Error: Patient ID %d does not exist!\n", pid);
        pauseProg();
        return;
    }

    printf("Enter Lab Report Details: ");
    safeInput(report, sizeof(report));

    FILE *file = fopen("labreports.txt", "a");
    if (file)
    {
        fprintf(file, "%d|%s\n", pid, report);
        fclose(file);
        printf("\nLab report saved!\n");
    }
    else
    {
        printf("\nError saving report.\n");
    }
    pauseProg();
}

void labPortal()
{
    int choice;
    while (1)
    {
        clearScreen();
        printf("\n--- LAB PORTAL ---\n");
        printf("1. Enter Lab Report\n");
        printf("2. Back to Main Menu\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ;

        if (choice == 1)
            enterLabReport();
        else if (choice == 2)
            return;
        else
        {
            printf("Invalid choice!\n");
            pauseProg();
        }
    }
}

void submitFeedback()
{
    int id;
    char feedback[500];
    printf("\nEnter Patient ID (or 0 for anonymous): ");
    if (scanf("%d", &id) != 1)
    {
        id = 0;
    }
    while (getchar() != '\n')
        ;
    if (id != 0 && !idExists(id, "patients.txt"))
    {
        printf("Warning: Patient ID %d not found. Submitting as anonymous.\n", id);
        id = 0;
    }

    printf("Enter your feedback: ");
    safeInput(feedback, sizeof(feedback));

    FILE *file = fopen("feedback.txt", "a");
    if (file)
    {
        fprintf(file, "%d|%s\n", id, feedback);
        fclose(file);
        printf("\nThank you for your feedback!\n");
    }
    else
    {
        printf("\nError saving feedback.\n");
    }
    pauseProg();
}

// --- TEAM MEMBER: SADMAN (Admin) ---

void addDoctor()
{
    struct Doctor d;
    printf("\nEnter Doctor ID: ");
    if (scanf("%d", &d.id) != 1)
    {
        printf("Invalid ID.\n");
        while (getchar() != '\n')
            ;
        pauseProg();
        return;
    }
    while (getchar() != '\n')
        ;
    if (idExists(d.id, "doctors.txt"))
    {
        printf("Error: Doctor ID %d already exists!\n", d.id);
        pauseProg();
        return;
    }

    printf("Enter Doctor Name: ");
    safeInput(d.name, sizeof(d.name));
    printf("Enter Specialization: ");
    safeInput(d.specialization, sizeof(d.specialization));

    FILE *file = fopen("doctors.txt", "a");
    if (file)
    {
        fprintf(file, "%d|%s|%s\n", d.id, d.name, d.specialization);
        fclose(file);
        printf("\nDoctor added successfully!\n");
    }
    else
    {
        printf("\nError saving doctor data.\n");
    }
    pauseProg();
}

void adminPortal()
{
    char password[50];
    int attempts = 3;
    while (attempts > 0)
    {
        printf("Enter Admin Password: ");
        safeInput(password, sizeof(password));
        if (strcmp(password, ADMIN_PASSWORD) == 0)
            break;
        attempts--;
        printf("Incorrect password. %d attempts left.\n", attempts);
    }
    if (attempts == 0)
    {
        printf("Access denied.\n");
        pauseProg();
        return;
    }

    int choice;
    while (1)
    {
        clearScreen();
        printf("\n--- ADMIN PORTAL ---\n");
        printf("1. Add New Doctor\n");
        printf("2. Back to Main Menu\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ;

        if (choice == 1)
            addDoctor();
        else if (choice == 2)
            return;
        else
        {
            printf("Invalid choice!\n");
            pauseProg();
        }
    }
}

// --- TEAM MEMBER: LIMON (Find Doctor + Conclusion) ---

void viewAllDoctors()
{
    FILE *file = fopen("doctors.txt", "r");
    if (!file)
    {
        printf("\nNo doctor records found.\n");
        pauseProg();
        return;
    }

    printf("\n--- All Doctors ---\n");
    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), file))
    {
        printf("%s", line);
    }
    fclose(file);
    pauseProg();
}

void findDoctorPortal()
{
    int choice;
    while (1)
    {
        clearScreen();
        printf("\n--- FIND DOCTOR PORTAL ---\n");
        printf("1. View All Doctors\n");
        printf("2. Back to Main Menu\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ;

        if (choice == 1)
            viewAllDoctors();
        else if (choice == 2)
            return;
        else
        {
            printf("Invalid choice!\n");
            pauseProg();
        }
    }
}

void showTeamDetails()
{
    clearScreen();
    printf("\n|-------------------------------------------------|\n");
    printf("|                 Team UpSideDown                |\n");
    printf("|------------------------------------------------|\n");
    printf("| Project: Hospital Management System (HMS)     |\n");
    printf("|------------------------------------------------|\n");
    printf("| Members:                                       |\n");
    printf("| 1. Ajmine Adil Sadik  (ID: 252-15-172)         |\n");
    printf("|    - Overview & Reception Module               |\n");
    printf("| 2. Naim Hossain       (ID: 252-15-178)         |\n");
    printf("|    - Doctor & Patient Module                  |\n");
    printf("| 3. Zihad Hasan        (ID: 252-15-436)         |\n");
    printf("|    - Lab & Feedback Module                    |\n");
    printf("| 4. Sadman Sakib Mahi (ID: 252-15-102)         |\n");
    printf("|    - Admin Module                             |\n");
    printf("| 5. Shahriar Ahmmed    (ID: 252-15-351)         |\n");
    printf("|    - Find Doctor & Conclusion                 |\n");
    printf("|------------------------------------------------|\n");
    pauseProg();
}

// --- MAIN FUNCTION ---
int main()
{
    int choice;
    while (1)
    {
        clearScreen();
        printf("\n+------------------------------------------------+\n");
        printf("|   HOSPITAL MANAGEMENT SYSTEM - TEAM UPSIDEDOWN |\n");
        printf("+------------------------------------------------+\n");
        printf("| 1. Reception Portal                           |\n");
        printf("| 2. Patient Portal                             |\n");
        printf("| 3. Doctor Portal                              |\n");
        printf("| 4. Lab Portal                                 |\n");
        printf("| 5. Admin Portal                               |\n");
        printf("| 6. Find Doctor                                |\n");
        printf("| 7. Submit Feedback                            |\n");
        printf("| 8. Team Details                               |\n");
        printf("| 9. Exit System                                |\n");
        printf("+------------------------------------------------+\n");
        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            choice = 0;
        }
        while (getchar() != '\n')
            ; // Clear input buffer

        switch (choice)
        {
        case 1:
            receptionPortal();
            break;
        case 2:
            patientPortal();
            break;
        case 3:
            doctorPortal();
            break;
        case 4:
            labPortal();
            break;
        case 5:
            adminPortal();
            break;
        case 6:
            findDoctorPortal();
            break;
        case 7:
            submitFeedback();
            break;
        case 8:
            showTeamDetails();
            break;
        case 9:
            printf("\nThank you for using the system!\n");
            exit(0);
        default:
            printf("\nInvalid choice! Please try again.\n");
            pauseProg();
            break;
        }
    }
    return 0;
}
