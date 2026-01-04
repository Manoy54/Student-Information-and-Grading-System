#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

// --- FILE PATHS ---

#define DATA_DIR "data"
#define USER_FILE "data/users.txt"
#define STUDENT_FILE "data/students.txt"
#define GRADE_FILE "data/grades.txt"
#define ATTENDANCE_FILE "data/attendance.txt"
#define ANNOUNCEMENT_FILE "data/announcements.txt"
#define ASSIGNMENT_FILE "data/assignments.txt"
#define SUBMISSION_FILE "data/submissions.txt"

// --- MODELS (STRUCTS) ---

typedef struct {
  char username[30];
  char password[30];
  char role[10]; // "student" or "teacher"
} User;

typedef struct {
  char username[30];
  char name[50];
  char course[20];
  int year;
  char email[50];
  char contact[20];
} Student;

typedef struct {
  char student_user[30];
  char subject[20];
  float prelim;
  float final_mark;
  float average;
  char remarks[20];
} Grade;

typedef struct {
  char student_user[30];
  char date[20];
  char subject[20];
  char status[10]; // "present" or "absent"
} Attendance;

typedef struct {
  int id;
  char title[100];
  char message[500];
  char date[20];
  char author[30];
} Announcement;

typedef struct {
  int id;
  char title[100];
  char subject[20];
  char description[300];
  char deadline[20];
  char teacher[30];
} Assignment;

typedef struct {
  int assignment_id;
  char student_user[30];
  char submission_date[20];
  float score;
  char feedback[200];
} Submission;

// --- GLOBAL SESSION ---
User currentUser;

// --- FUNCTION PROTOTYPES ---
void initSystem();
void clearBuffer();
void registerAccount(int roleType);
int login();
void changePassword();
void viewProfile();
void editProfile();

// Student Functions
void studentMenu();
void viewOwnGrades();
void viewGradeStatistics();
void viewAttendance();
void viewAnnouncements();
void viewAssignments();
void submitAssignment();
void viewMySubmissions();
void calculateGPA();

// Teacher Functions
void teacherMenu();
void addGrade();
void editGrade();
void deleteGrade();
void viewAllStudents();
void searchStudent();
void viewStudentDetails();
void markAttendance();
void viewAttendanceReport();
void createAnnouncement();
void viewAllAnnouncements();
void deleteAnnouncement();
void createAssignment();
void viewAllAssignments();
void gradeSubmission();
void viewSubmissions();
void generateClassReport();
void exportGradesToFile();

// Utility Functions
void getCurrentDate(char *buffer);
int getNextAnnouncementID();
int getNextAssignmentID();

// --- MAIN CONTROL ---

int main() {
  initSystem();
  int choice;

  while (1) {
    printf("\n========================================\n");
    printf("   STUDENT GRADING SYSTEM (FILE DB)\n");
    printf("========================================\n");
    printf("1. Login\n");
    printf("2. Create Student Account\n");
    printf("3. Create Teacher Account\n");
    printf("4. Exit\n");
    printf("Choice: ");
    if (scanf("%d", &choice) != 1) {
      clearBuffer();
      continue;
    }
    clearBuffer();

    switch (choice) {
    case 1:
      if (login()) {
        if (strcmp(currentUser.role, "teacher") == 0)
          teacherMenu();
        else
          studentMenu();
      } else {
        printf("\n[!] Invalid Username or Password.\n");
      }
      break;
    case 2:
      registerAccount(1);
      break;
    case 3:
      registerAccount(2);
      break;
    case 4:
      printf("Exiting...\n");
      exit(0);
    default:
      printf("Invalid option.\n");
    }
  }
  return 0;
}

// --- CORE LOGIC FUNCTIONS ---

void initSystem() {
#ifdef _WIN32
  mkdir(DATA_DIR);
#else
  mkdir(DATA_DIR, 0777);
#endif
  // Ensure files exist
  FILE *f;
  f = fopen(USER_FILE, "a");
  if (f)
    fclose(f);
  f = fopen(STUDENT_FILE, "a");
  if (f)
    fclose(f);
  f = fopen(GRADE_FILE, "a");
  if (f)
    fclose(f);
  f = fopen(ATTENDANCE_FILE, "a");
  if (f)
    fclose(f);
  f = fopen(ANNOUNCEMENT_FILE, "a");
  if (f)
    fclose(f);
  f = fopen(ASSIGNMENT_FILE, "a");
  if (f)
    fclose(f);
  f = fopen(SUBMISSION_FILE, "a");
  if (f)
    fclose(f);
}

void clearBuffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void getCurrentDate(char *buffer) {
  time_t t = time(NULL);
  struct tm *tm_info = localtime(&t);
  strftime(buffer, 20, "%Y-%m-%d", tm_info);
}

void registerAccount(int roleType) {
  User u;
  FILE *uf = fopen(USER_FILE, "a");
  if (!uf) {
    printf("[!] Error opening user file.\n");
    return;
  }

  printf("\n--- Create Account ---\n");
  printf("Username: ");
  scanf("%29s", u.username);
  printf("Password: ");
  scanf("%29s", u.password);

  if (roleType == 1) {
    strcpy(u.role, "student");
    Student s;
    strcpy(s.username, u.username);
    clearBuffer();
    printf("Full Name: ");
    if (fgets(s.name, 50, stdin)) {
      s.name[strcspn(s.name, "\n")] = 0;
    }
    printf("Course: ");
    scanf("%19s", s.course);
    printf("Year Level: ");
    scanf("%d", &s.year);
    clearBuffer();
    printf("Email: ");
    scanf("%49s", s.email);
    printf("Contact Number: ");
    scanf("%19s", s.contact);

    FILE *sf = fopen(STUDENT_FILE, "a");
    if (sf) {
      fprintf(sf, "%s|%s|%s|%d|%s|%s\n", s.username, s.name, s.course, s.year,
              s.email, s.contact);
      fclose(sf);
    }
  } else {
    strcpy(u.role, "teacher");
  }

  fprintf(uf, "%s|%s|%s\n", u.username, u.password, u.role);
  fclose(uf);
  printf("\n[+] Account created successfully!\n");
}

int login() {
  char uname[30], pass[30];
  printf("\n--- Login ---\nUsername: ");
  scanf("%29s", uname);
  printf("Password: ");
  scanf("%29s", pass);

  FILE *f = fopen(USER_FILE, "r");
  if (!f) {
    printf("[!] Error opening user file.\n");
    return 0;
  }

  char line[100];
  while (fgets(line, sizeof(line), f)) {
    char f_name[30], f_pass[30], f_role[10];
    sscanf(line, "%[^|]|%[^|]|%s", f_name, f_pass, f_role);
    if (strcmp(uname, f_name) == 0 && strcmp(pass, f_pass) == 0) {
      strcpy(currentUser.username, f_name);
      strcpy(currentUser.password, f_pass);
      strcpy(currentUser.role, f_role);
      fclose(f);
      return 1;
    }
  }
  fclose(f);
  return 0;
}

void changePassword() {
  char oldPass[30], newPass[30], confirmPass[30];

  printf("\n--- Change Password ---\n");
  printf("Enter current password: ");
  scanf("%29s", oldPass);

  if (strcmp(oldPass, currentUser.password) != 0) {
    printf("[!] Incorrect current password.\n");
    return;
  }

  printf("Enter new password: ");
  scanf("%29s", newPass);
  printf("Confirm new password: ");
  scanf("%29s", confirmPass);

  if (strcmp(newPass, confirmPass) != 0) {
    printf("[!] Passwords do not match.\n");
    return;
  }

  // Update password in file
  FILE *f = fopen(USER_FILE, "r");
  FILE *temp = fopen("data/temp_users.txt", "w");

  if (!f || !temp) {
    printf("[!] Error updating password.\n");
    return;
  }

  char line[100];
  while (fgets(line, sizeof(line), f)) {
    char f_name[30], f_pass[30], f_role[10];
    sscanf(line, "%[^|]|%[^|]|%s", f_name, f_pass, f_role);
    if (strcmp(f_name, currentUser.username) == 0) {
      fprintf(temp, "%s|%s|%s\n", f_name, newPass, f_role);
      strcpy(currentUser.password, newPass);
    } else {
      fprintf(temp, "%s", line);
    }
  }

  fclose(f);
  fclose(temp);
  remove(USER_FILE);
  rename("data/temp_users.txt", USER_FILE);

  printf("[+] Password changed successfully!\n");
}

void viewProfile() {
  if (strcmp(currentUser.role, "student") == 0) {
    FILE *f = fopen(STUDENT_FILE, "r");
    if (!f)
      return;

    char line[200];
    while (fgets(line, sizeof(line), f)) {
      char u[30], n[50], c[20], e[50], cn[20];
      int y;
      sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%[^|]|%s", u, n, c, &y, e, cn);
      if (strcmp(u, currentUser.username) == 0) {
        printf("\n--- Student Profile ---\n");
        printf("Username: %s\n", u);
        printf("Name: %s\n", n);
        printf("Course: %s\n", c);
        printf("Year: %d\n", y);
        printf("Email: %s\n", e);
        printf("Contact: %s\n", cn);
        break;
      }
    }
    fclose(f);
  } else {
    printf("\n--- Teacher Profile ---\n");
    printf("Username: %s\n", currentUser.username);
    printf("Role: Teacher\n");
  }
}

// --- STUDENT FUNCTIONS ---

void studentMenu() {
  int choice;
  while (1) {
    printf("\n========================================\n");
    printf("   STUDENT DASHBOARD - %s\n", currentUser.username);
    printf("========================================\n");
    printf("1.  View My Grades\n");
    printf("2.  View Grade Statistics\n");
    printf("3.  Calculate GPA\n");
    printf("4.  View Attendance\n");
    printf("5.  View Announcements\n");
    printf("6.  View Assignments\n");
    printf("7.  Submit Assignment\n");
    printf("8.  View My Submissions\n");
    printf("9.  View Profile\n");
    printf("10. Change Password\n");
    printf("11. Logout\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
      clearBuffer();
      continue;
    }
    clearBuffer();

    switch (choice) {
    case 1:
      viewOwnGrades();
      break;
    case 2:
      viewGradeStatistics();
      break;
    case 3:
      calculateGPA();
      break;
    case 4:
      viewAttendance();
      break;
    case 5:
      viewAnnouncements();
      break;
    case 6:
      viewAssignments();
      break;
    case 7:
      submitAssignment();
      break;
    case 8:
      viewMySubmissions();
      break;
    case 9:
      viewProfile();
      break;
    case 10:
      changePassword();
      break;
    case 11:
      return;
    default:
      printf("Invalid option.\n");
    }
  }
}

void viewOwnGrades() {
  FILE *f = fopen(GRADE_FILE, "r");
  if (!f) {
    printf("[!] No grades recorded yet.\n");
    return;
  }

  char line[150];
  int found = 0;
  printf("\n%-15s %-10s %-10s %-10s %-15s\n", "Subject", "Prelim", "Final",
         "Average", "Remarks");
  printf("---------------------------------------------------------------\n");
  while (fgets(line, sizeof(line), f)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    if (strcmp(u, currentUser.username) == 0) {
      printf("%-15s %-10.2f %-10.2f %-10.2f %-15s\n", s, p, fn, avg, r);
      found = 1;
    }
  }
  if (!found) {
    printf("No grades found for your account.\n");
  }
  fclose(f);
}

void viewGradeStatistics() {
  FILE *f = fopen(GRADE_FILE, "r");
  if (!f) {
    printf("[!] No grades recorded yet.\n");
    return;
  }

  char line[150];
  float total = 0, highest = 0, lowest = 100;
  int count = 0;

  while (fgets(line, sizeof(line), f)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    if (strcmp(u, currentUser.username) == 0) {
      total += avg;
      count++;
      if (avg > highest)
        highest = avg;
      if (avg < lowest)
        lowest = avg;
    }
  }
  fclose(f);

  if (count > 0) {
    printf("\n--- Grade Statistics ---\n");
    printf("Total Subjects: %d\n", count);
    printf("Average Grade: %.2f\n", total / count);
    printf("Highest Grade: %.2f\n", highest);
    printf("Lowest Grade: %.2f\n", lowest);
  } else {
    printf("No grades found.\n");
  }
}

void calculateGPA() {
  FILE *f = fopen(GRADE_FILE, "r");
  if (!f) {
    printf("[!] No grades recorded yet.\n");
    return;
  }

  char line[150];
  float total = 0;
  int count = 0;

  while (fgets(line, sizeof(line), f)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    if (strcmp(u, currentUser.username) == 0) {
      // Convert to GPA scale (assuming 75-100 scale to 1.0-4.0)
      float gpa;
      if (avg >= 95)
        gpa = 4.0;
      else if (avg >= 90)
        gpa = 3.5;
      else if (avg >= 85)
        gpa = 3.0;
      else if (avg >= 80)
        gpa = 2.5;
      else if (avg >= 75)
        gpa = 2.0;
      else
        gpa = 1.0;

      total += gpa;
      count++;
    }
  }
  fclose(f);

  if (count > 0) {
    printf("\n--- GPA Calculation ---\n");
    printf("Cumulative GPA: %.2f\n", total / count);
  } else {
    printf("No grades available to calculate GPA.\n");
  }
}

void viewAttendance() {
  FILE *f = fopen(ATTENDANCE_FILE, "r");
  if (!f) {
    printf("[!] No attendance records yet.\n");
    return;
  }

  char line[100];
  int present = 0, absent = 0;
  printf("\n%-15s %-15s %-15s\n", "Date", "Subject", "Status");
  printf("-----------------------------------------------\n");

  while (fgets(line, sizeof(line), f)) {
    char u[30], d[20], subj[20], status[10];
    sscanf(line, "%[^|]|%[^|]|%[^|]|%s", u, d, subj, status);
    if (strcmp(u, currentUser.username) == 0) {
      printf("%-15s %-15s %-15s\n", d, subj, status);
      if (strcmp(status, "present") == 0)
        present++;
      else
        absent++;
    }
  }
  fclose(f);

  if (present + absent > 0) {
    printf("\n--- Attendance Summary ---\n");
    printf("Present: %d\n", present);
    printf("Absent: %d\n", absent);
    printf("Attendance Rate: %.2f%%\n",
           (float)present / (present + absent) * 100);
  }
}

void viewAnnouncements() {
  FILE *f = fopen(ANNOUNCEMENT_FILE, "r");
  if (!f) {
    printf("[!] No announcements yet.\n");
    return;
  }

  char line[700];
  printf("\n========== ANNOUNCEMENTS ==========\n");
  while (fgets(line, sizeof(line), f)) {
    int id;
    char title[100], msg[500], date[20], author[30];
    sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%s", &id, title, msg, date, author);
    printf("\n[ID: %d] %s\n", id, title);
    printf("Date: %s | By: %s\n", date, author);
    printf("Message: %s\n", msg);
    printf("-----------------------------------\n");
  }
  fclose(f);
}

void viewAssignments() {
  FILE *f = fopen(ASSIGNMENT_FILE, "r");
  if (!f) {
    printf("[!] No assignments yet.\n");
    return;
  }

  char line[500];
  printf("\n========== ASSIGNMENTS ==========\n");
  while (fgets(line, sizeof(line), f)) {
    int id;
    char title[100], subj[20], desc[300], deadline[20], teacher[30];
    sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%s", &id, title, subj, desc,
           deadline, teacher);
    printf("\n[ID: %d] %s\n", id, title);
    printf("Subject: %s\n", subj);
    printf("Description: %s\n", desc);
    printf("Deadline: %s\n", deadline);
    printf("Teacher: %s\n", teacher);
    printf("-----------------------------------\n");
  }
  fclose(f);
}

void submitAssignment() {
  int id;
  char date[20];

  printf("\nEnter Assignment ID: ");
  scanf("%d", &id);

  getCurrentDate(date);

  FILE *f = fopen(SUBMISSION_FILE, "a");
  if (!f) {
    printf("[!] Error submitting assignment.\n");
    return;
  }

  fprintf(f, "%d|%s|%s|0.00|Pending\n", id, currentUser.username, date);
  fclose(f);

  printf("[+] Assignment submitted successfully!\n");
}

void viewMySubmissions() {
  FILE *f = fopen(SUBMISSION_FILE, "r");
  if (!f) {
    printf("[!] No submissions yet.\n");
    return;
  }

  char line[300];
  int found = 0;
  printf("\n%-10s %-15s %-10s %-30s\n", "Assign ID", "Submit Date", "Score",
         "Feedback");
  printf("---------------------------------------------------------------\n");

  while (fgets(line, sizeof(line), f)) {
    int aid;
    char u[30], sdate[20], feedback[200];
    float score;
    sscanf(line, "%d|%[^|]|%[^|]|%f|%[^\n]", &aid, u, sdate, &score, feedback);
    if (strcmp(u, currentUser.username) == 0) {
      printf("%-10d %-15s %-10.2f %-30s\n", aid, sdate, score, feedback);
      found = 1;
    }
  }

  if (!found) {
    printf("No submissions found.\n");
  }
  fclose(f);
}

// --- TEACHER FUNCTIONS ---

void teacherMenu() {
  int choice;
  while (1) {
    printf("\n========================================\n");
    printf("   TEACHER DASHBOARD - %s\n", currentUser.username);
    printf("========================================\n");
    printf("1.  View All Students\n");
    printf("2.  Search Student\n");
    printf("3.  View Student Details\n");
    printf("4.  Add Grade\n");
    printf("5.  Edit Grade\n");
    printf("6.  Delete Grade\n");
    printf("7.  Mark Attendance\n");
    printf("8.  View Attendance Report\n");
    printf("9.  Create Announcement\n");
    printf("10. View All Announcements\n");
    printf("11. Delete Announcement\n");
    printf("12. Create Assignment\n");
    printf("13. View All Assignments\n");
    printf("14. Grade Submission\n");
    printf("15. View Submissions\n");
    printf("16. Generate Class Report\n");
    printf("17. Export Grades to File\n");
    printf("18. Change Password\n");
    printf("19. Logout\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
      clearBuffer();
      continue;
    }
    clearBuffer();

    switch (choice) {
    case 1:
      viewAllStudents();
      break;
    case 2:
      searchStudent();
      break;
    case 3:
      viewStudentDetails();
      break;
    case 4:
      addGrade();
      break;
    case 5:
      editGrade();
      break;
    case 6:
      deleteGrade();
      break;
    case 7:
      markAttendance();
      break;
    case 8:
      viewAttendanceReport();
      break;
    case 9:
      createAnnouncement();
      break;
    case 10:
      viewAllAnnouncements();
      break;
    case 11:
      deleteAnnouncement();
      break;
    case 12:
      createAssignment();
      break;
    case 13:
      viewAllAssignments();
      break;
    case 14:
      gradeSubmission();
      break;
    case 15:
      viewSubmissions();
      break;
    case 16:
      generateClassReport();
      break;
    case 17:
      exportGradesToFile();
      break;
    case 18:
      changePassword();
      break;
    case 19:
      return;
    default:
      printf("Invalid option.\n");
    }
  }
}

void viewAllStudents() {
  FILE *f = fopen(STUDENT_FILE, "r");
  if (!f) {
    printf("[!] No students registered yet.\n");
    return;
  }

  char line[200];
  printf("\n%-15s %-25s %-10s %-5s %-25s\n", "User", "Name", "Course", "Year",
         "Email");
  printf("---------------------------------------------------------------------"
         "------------\n");
  while (fgets(line, sizeof(line), f)) {
    char u[30], n[50], c[20], e[50], cn[20];
    int y;
    sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%[^|]|%s", u, n, c, &y, e, cn);
    printf("%-15s %-25s %-10s %-5d %-25s\n", u, n, c, y, e);
  }
  fclose(f);
}

void searchStudent() {
  char search[30];
  printf("\nEnter student username or name: ");
  scanf("%29s", search);

  FILE *f = fopen(STUDENT_FILE, "r");
  if (!f) {
    printf("[!] No students registered yet.\n");
    return;
  }

  char line[200];
  int found = 0;
  while (fgets(line, sizeof(line), f)) {
    char u[30], n[50], c[20], e[50], cn[20];
    int y;
    sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%[^|]|%s", u, n, c, &y, e, cn);
    if (strstr(u, search) != NULL || strstr(n, search) != NULL) {
      printf("\n--- Student Found ---\n");
      printf("Username: %s\n", u);
      printf("Name: %s\n", n);
      printf("Course: %s\n", c);
      printf("Year: %d\n", y);
      printf("Email: %s\n", e);
      printf("Contact: %s\n", cn);
      found = 1;
    }
  }

  if (!found) {
    printf("Student not found.\n");
  }
  fclose(f);
}

void viewStudentDetails() {
  char username[30];
  printf("\nEnter student username: ");
  scanf("%29s", username);

  FILE *f = fopen(STUDENT_FILE, "r");
  char line[200];
  int found = 0;

  while (fgets(line, sizeof(line), f)) {
    char u[30], n[50], c[20], e[50], cn[20];
    int y;
    sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%[^|]|%s", u, n, c, &y, e, cn);
    if (strcmp(u, username) == 0) {
      printf("\n========== STUDENT DETAILS ==========\n");
      printf("Username: %s\n", u);
      printf("Name: %s\n", n);
      printf("Course: %s\n", c);
      printf("Year: %d\n", y);
      printf("Email: %s\n", e);
      printf("Contact: %s\n", cn);
      found = 1;
      break;
    }
  }
  fclose(f);

  if (!found) {
    printf("Student not found.\n");
    return;
  }

  printf("\n--- Grades ---\n");
  f = fopen(GRADE_FILE, "r");
  if (f) {
    while (fgets(line, sizeof(line), f)) {
      char u[30], s[20], r[20];
      float p, fn, avg;
      sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
      if (strcmp(u, username) == 0) {
        printf("%s: %.2f (Prelim: %.2f, Final: %.2f) - %s\n", s, avg, p, fn, r);
      }
    }
    fclose(f);
  }

  printf("\n--- Attendance ---\n");
  f = fopen(ATTENDANCE_FILE, "r");
  if (f) {
    int present = 0, absent = 0;
    while (fgets(line, sizeof(line), f)) {
      char u[30], d[20], subj[20], status[10];
      sscanf(line, "%[^|]|%[^|]|%[^|]|%s", u, d, subj, status);
      if (strcmp(u, username) == 0) {
        if (strcmp(status, "present") == 0)
          present++;
        else
          absent++;
      }
    }
    printf("Present: %d, Absent: %d\n", present, absent);
    fclose(f);
  }
}

void addGrade() {
  Grade g;
  printf("\nEnter Student Username: ");
  scanf("%29s", g.student_user);
  printf("Subject Code: ");
  scanf("%19s", g.subject);
  printf("Prelim Grade: ");
  scanf("%f", &g.prelim);
  printf("Final Grade: ");
  scanf("%f", &g.final_mark);
  g.average = (g.prelim + g.final_mark) / 2.0;

  if (g.average >= 75)
    strcpy(g.remarks, "PASSED");
  else
    strcpy(g.remarks, "FAILED");

  FILE *f = fopen(GRADE_FILE, "a");
  if (!f) {
    printf("[!] Error opening grade file.\n");
    return;
  }

  fprintf(f, "%s|%s|%.2f|%.2f|%.2f|%s\n", g.student_user, g.subject, g.prelim,
          g.final_mark, g.average, g.remarks);
  fclose(f);
  printf("\n[+] Grade recorded!\n");
}

void editGrade() {
  char username[30], subject[20];
  float newPrelim, newFinal;

  printf("\nEnter Student Username: ");
  scanf("%29s", username);
  printf("Enter Subject: ");
  scanf("%19s", subject);
  printf("New Prelim Grade: ");
  scanf("%f", &newPrelim);
  printf("New Final Grade: ");
  scanf("%f", &newFinal);

  float newAvg = (newPrelim + newFinal) / 2.0;
  char remarks[20];
  if (newAvg >= 75)
    strcpy(remarks, "PASSED");
  else
    strcpy(remarks, "FAILED");

  FILE *f = fopen(GRADE_FILE, "r");
  FILE *temp = fopen("data/temp_grades.txt", "w");

  if (!f || !temp) {
    printf("[!] Error updating grade.\n");
    return;
  }

  char line[150];
  int found = 0;
  while (fgets(line, sizeof(line), f)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    if (strcmp(u, username) == 0 && strcmp(s, subject) == 0) {
      fprintf(temp, "%s|%s|%.2f|%.2f|%.2f|%s\n", u, s, newPrelim, newFinal,
              newAvg, remarks);
      found = 1;
    } else {
      fprintf(temp, "%s", line);
    }
  }

  fclose(f);
  fclose(temp);
  remove(GRADE_FILE);
  rename("data/temp_grades.txt", GRADE_FILE);

  if (found)
    printf("[+] Grade updated successfully!\n");
  else
    printf("[!] Grade not found.\n");
}

void deleteGrade() {
  char username[30], subject[20];

  printf("\nEnter Student Username: ");
  scanf("%29s", username);
  printf("Enter Subject: ");
  scanf("%19s", subject);

  FILE *f = fopen(GRADE_FILE, "r");
  FILE *temp = fopen("data/temp_grades.txt", "w");

  if (!f || !temp) {
    printf("[!] Error deleting grade.\n");
    return;
  }

  char line[150];
  int found = 0;
  while (fgets(line, sizeof(line), f)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    if (strcmp(u, username) == 0 && strcmp(s, subject) == 0) {
      found = 1;
      continue; // Skip this line
    }
    fprintf(temp, "%s", line);
  }

  fclose(f);
  fclose(temp);
  remove(GRADE_FILE);
  rename("data/temp_grades.txt", GRADE_FILE);

  if (found)
    printf("[+] Grade deleted successfully!\n");
  else
    printf("[!] Grade not found.\n");
}

void markAttendance() {
  char username[30], subject[20], status[10], date[20];

  printf("\nEnter Student Username: ");
  scanf("%29s", username);
  printf("Subject: ");
  scanf("%19s", subject);
  printf("Status (present/absent): ");
  scanf("%9s", status);

  getCurrentDate(date);

  FILE *f = fopen(ATTENDANCE_FILE, "a");
  if (!f) {
    printf("[!] Error marking attendance.\n");
    return;
  }

  fprintf(f, "%s|%s|%s|%s\n", username, date, subject, status);
  fclose(f);

  printf("[+] Attendance marked!\n");
}

void viewAttendanceReport() {
  char username[30];
  printf("\nEnter Student Username (or 'all' for class report): ");
  scanf("%29s", username);

  FILE *f = fopen(ATTENDANCE_FILE, "r");
  if (!f) {
    printf("[!] No attendance records.\n");
    return;
  }

  char line[100];
  int present = 0, absent = 0;

  printf("\n%-15s %-15s %-15s %-15s\n", "Student", "Date", "Subject", "Status");
  printf("---------------------------------------------------------------\n");

  while (fgets(line, sizeof(line), f)) {
    char u[30], d[20], subj[20], status[10];
    sscanf(line, "%[^|]|%[^|]|%[^|]|%s", u, d, subj, status);

    if (strcmp(username, "all") == 0 || strcmp(u, username) == 0) {
      printf("%-15s %-15s %-15s %-15s\n", u, d, subj, status);
      if (strcmp(status, "present") == 0)
        present++;
      else
        absent++;
    }
  }
  fclose(f);

  if (present + absent > 0) {
    printf("\n--- Summary ---\n");
    printf("Present: %d\n", present);
    printf("Absent: %d\n", absent);
    printf("Attendance Rate: %.2f%%\n",
           (float)present / (present + absent) * 100);
  }
}

int getNextAnnouncementID() {
  FILE *f = fopen(ANNOUNCEMENT_FILE, "r");
  if (!f)
    return 1;

  char line[700];
  int maxID = 0;
  while (fgets(line, sizeof(line), f)) {
    int id;
    sscanf(line, "%d|", &id);
    if (id > maxID)
      maxID = id;
  }
  fclose(f);
  return maxID + 1;
}

void createAnnouncement() {
  Announcement a;
  a.id = getNextAnnouncementID();

  clearBuffer();
  printf("\n--- Create Announcement ---\n");
  printf("Title: ");
  fgets(a.title, 100, stdin);
  a.title[strcspn(a.title, "\n")] = 0;

  printf("Message: ");
  fgets(a.message, 500, stdin);
  a.message[strcspn(a.message, "\n")] = 0;

  getCurrentDate(a.date);
  strcpy(a.author, currentUser.username);

  FILE *f = fopen(ANNOUNCEMENT_FILE, "a");
  if (!f) {
    printf("[!] Error creating announcement.\n");
    return;
  }

  fprintf(f, "%d|%s|%s|%s|%s\n", a.id, a.title, a.message, a.date, a.author);
  fclose(f);

  printf("[+] Announcement created! (ID: %d)\n", a.id);
}

void viewAllAnnouncements() {
  FILE *f = fopen(ANNOUNCEMENT_FILE, "r");
  if (!f) {
    printf("[!] No announcements yet.\n");
    return;
  }

  char line[700];
  printf("\n========== ALL ANNOUNCEMENTS ==========\n");
  while (fgets(line, sizeof(line), f)) {
    int id;
    char title[100], msg[500], date[20], author[30];
    sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%s", &id, title, msg, date, author);
    printf("\n[ID: %d] %s\n", id, title);
    printf("Date: %s | By: %s\n", date, author);
    printf("Message: %s\n", msg);
    printf("---------------------------------------\n");
  }
  fclose(f);
}

void deleteAnnouncement() {
  int delID;
  printf("\nEnter Announcement ID to delete: ");
  scanf("%d", &delID);

  FILE *f = fopen(ANNOUNCEMENT_FILE, "r");
  FILE *temp = fopen("data/temp_announcements.txt", "w");

  if (!f || !temp) {
    printf("[!] Error deleting announcement.\n");
    return;
  }

  char line[700];
  int found = 0;
  while (fgets(line, sizeof(line), f)) {
    int id;
    sscanf(line, "%d|", &id);
    if (id == delID) {
      found = 1;
      continue;
    }
    fprintf(temp, "%s", line);
  }

  fclose(f);
  fclose(temp);
  remove(ANNOUNCEMENT_FILE);
  rename("data/temp_announcements.txt", ANNOUNCEMENT_FILE);

  if (found)
    printf("[+] Announcement deleted!\n");
  else
    printf("[!] Announcement not found.\n");
}

int getNextAssignmentID() {
  FILE *f = fopen(ASSIGNMENT_FILE, "r");
  if (!f)
    return 1;

  char line[500];
  int maxID = 0;
  while (fgets(line, sizeof(line), f)) {
    int id;
    sscanf(line, "%d|", &id);
    if (id > maxID)
      maxID = id;
  }
  fclose(f);
  return maxID + 1;
}

void createAssignment() {
  Assignment a;
  a.id = getNextAssignmentID();

  clearBuffer();
  printf("\n--- Create Assignment ---\n");
  printf("Title: ");
  fgets(a.title, 100, stdin);
  a.title[strcspn(a.title, "\n")] = 0;

  printf("Subject: ");
  scanf("%19s", a.subject);
  clearBuffer();

  printf("Description: ");
  fgets(a.description, 300, stdin);
  a.description[strcspn(a.description, "\n")] = 0;

  printf("Deadline (YYYY-MM-DD): ");
  scanf("%19s", a.deadline);

  strcpy(a.teacher, currentUser.username);

  FILE *f = fopen(ASSIGNMENT_FILE, "a");
  if (!f) {
    printf("[!] Error creating assignment.\n");
    return;
  }

  fprintf(f, "%d|%s|%s|%s|%s|%s\n", a.id, a.title, a.subject, a.description,
          a.deadline, a.teacher);
  fclose(f);

  printf("[+] Assignment created! (ID: %d)\n", a.id);
}

void viewAllAssignments() {
  FILE *f = fopen(ASSIGNMENT_FILE, "r");
  if (!f) {
    printf("[!] No assignments yet.\n");
    return;
  }

  char line[500];
  printf("\n========== ALL ASSIGNMENTS ==========\n");
  while (fgets(line, sizeof(line), f)) {
    int id;
    char title[100], subj[20], desc[300], deadline[20], teacher[30];
    sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%s", &id, title, subj, desc,
           deadline, teacher);
    printf("\n[ID: %d] %s\n", id, title);
    printf("Subject: %s | Teacher: %s\n", subj, teacher);
    printf("Description: %s\n", desc);
    printf("Deadline: %s\n", deadline);
    printf("---------------------------------------\n");
  }
  fclose(f);
}

void gradeSubmission() {
  int aid;
  char student[30], feedback[200];
  float score;

  printf("\nEnter Assignment ID: ");
  scanf("%d", &aid);
  printf("Enter Student Username: ");
  scanf("%29s", student);
  printf("Enter Score: ");
  scanf("%f", &score);
  clearBuffer();
  printf("Feedback: ");
  fgets(feedback, 200, stdin);
  feedback[strcspn(feedback, "\n")] = 0;

  FILE *f = fopen(SUBMISSION_FILE, "r");
  FILE *temp = fopen("data/temp_submissions.txt", "w");

  if (!f || !temp) {
    printf("[!] Error grading submission.\n");
    return;
  }

  char line[300];
  int found = 0;
  while (fgets(line, sizeof(line), f)) {
    int id;
    char u[30], sdate[20], oldfb[200];
    float oldscore;
    sscanf(line, "%d|%[^|]|%[^|]|%f|%[^\n]", &id, u, sdate, &oldscore, oldfb);

    if (id == aid && strcmp(u, student) == 0) {
      fprintf(temp, "%d|%s|%s|%.2f|%s\n", id, u, sdate, score, feedback);
      found = 1;
    } else {
      fprintf(temp, "%s", line);
    }
  }

  fclose(f);
  fclose(temp);
  remove(SUBMISSION_FILE);
  rename("data/temp_submissions.txt", SUBMISSION_FILE);

  if (found)
    printf("[+] Submission graded!\n");
  else
    printf("[!] Submission not found.\n");
}

void viewSubmissions() {
  int aid;
  printf("\nEnter Assignment ID (or 0 for all): ");
  scanf("%d", &aid);

  FILE *f = fopen(SUBMISSION_FILE, "r");
  if (!f) {
    printf("[!] No submissions yet.\n");
    return;
  }

  char line[300];
  printf("\n%-10s %-15s %-15s %-10s %-30s\n", "Assign ID", "Student",
         "Submit Date", "Score", "Feedback");
  printf("---------------------------------------------------------------------"
         "------------\n");

  while (fgets(line, sizeof(line), f)) {
    int id;
    char u[30], sdate[20], feedback[200];
    float score;
    sscanf(line, "%d|%[^|]|%[^|]|%f|%[^\n]", &id, u, sdate, &score, feedback);

    if (aid == 0 || id == aid) {
      printf("%-10d %-15s %-15s %-10.2f %-30s\n", id, u, sdate, score,
             feedback);
    }
  }
  fclose(f);
}

void generateClassReport() {
  printf("\n========== CLASS PERFORMANCE REPORT ==========\n");

  FILE *f = fopen(GRADE_FILE, "r");
  if (!f) {
    printf("[!] No grade data available.\n");
    return;
  }

  char line[150];
  float totalAvg = 0;
  int totalCount = 0;
  int passed = 0, failed = 0;

  while (fgets(line, sizeof(line), f)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    totalAvg += avg;
    totalCount++;
    if (strcmp(r, "PASSED") == 0)
      passed++;
    else
      failed++;
  }
  fclose(f);

  if (totalCount > 0) {
    printf("Total Grade Entries: %d\n", totalCount);
    printf("Class Average: %.2f\n", totalAvg / totalCount);
    printf("Passed: %d (%.2f%%)\n", passed, (float)passed / totalCount * 100);
    printf("Failed: %d (%.2f%%)\n", failed, (float)failed / totalCount * 100);
  } else {
    printf("No data available.\n");
  }

  f = fopen(ATTENDANCE_FILE, "r");
  if (f) {
    int present = 0, absent = 0;
    while (fgets(line, sizeof(line), f)) {
      char status[10];
      sscanf(line, "%*[^|]|%*[^|]|%*[^|]|%s", status);
      if (strcmp(status, "present") == 0)
        present++;
      else
        absent++;
    }
    fclose(f);

    if (present + absent > 0) {
      printf("\n--- Attendance Summary ---\n");
      printf("Total Present: %d\n", present);
      printf("Total Absent: %d\n", absent);
      printf("Overall Attendance Rate: %.2f%%\n",
             (float)present / (present + absent) * 100);
    }
  }
}

void exportGradesToFile() {
  char filename[50];
  printf("\nEnter filename (e.g., grades_export.txt): ");
  scanf("%49s", filename);

  FILE *src = fopen(GRADE_FILE, "r");
  FILE *dest = fopen(filename, "w");

  if (!src || !dest) {
    printf("[!] Error exporting grades.\n");
    return;
  }

  fprintf(dest, "%-15s %-15s %-10s %-10s %-10s %-15s\n", "Student", "Subject",
          "Prelim", "Final", "Average", "Remarks");
  fprintf(dest, "--------------------------------------------------------------"
                "---------\n");

  char line[150];
  while (fgets(line, sizeof(line), src)) {
    char u[30], s[20], r[20];
    float p, fn, avg;
    sscanf(line, "%[^|]|%[^|]|%f|%f|%f|%s", u, s, &p, &fn, &avg, r);
    fprintf(dest, "%-15s %-15s %-10.2f %-10.2f %-10.2f %-15s\n", u, s, p, fn,
            avg, r);
  }

  fclose(src);
  fclose(dest);

  printf("[+] Grades exported to %s!\n", filename);
}