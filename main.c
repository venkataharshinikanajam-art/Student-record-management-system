#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define STUD_FILE "students.dat"
#define USER_FILE "users.txt"
#define LOG_FILE  "activity.log"

typedef struct {
    int roll;
    char name[50];
    char department[30];
    float marks[5];
    float attendance;
} Student;

typedef struct {
    char username[30];
    char password[30];
    char role[15];   /* admin, staff, student, parent */
    char refId[10];  /* linked student roll for student/parent, "-" otherwise */
    char lastLogin[30];
} User;

User currentUser;
Student *students = NULL;
int studentCount = 0;

void write_log(const char *action, const char *user) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (!fp) return;
    time_t now = time(NULL);
    char *t = ctime(&now);
    if (t && t[strlen(t) - 1] == '\n') {
        t[strlen(t) - 1] = '\0';
    }
    fprintf(fp, "[%s] %s: %s\n", t ? t : "unknown", user, action);
    fclose(fp);
}

void load_students() {
    FILE *fp = fopen(STUD_FILE, "rb");
    if (!fp) {
        studentCount = 0;
        students = NULL;
        return;
    }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    studentCount = size / sizeof(Student);
    if (studentCount <= 0) {
        students = NULL;
        fclose(fp);
        return;
    }
    students = (Student *)malloc(studentCount * sizeof(Student));
    if (!students) {
        studentCount = 0;
        fclose(fp);
        return;
    }
    fread(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

void save_students() {
    FILE *fp = fopen(STUD_FILE, "wb");
    if (!fp) return;
    if (studentCount > 0 && students) {
        fwrite(students, sizeof(Student), studentCount, fp);
    }
    fclose(fp);
}

int load_users(User **arr) {
    FILE *fp = fopen(USER_FILE, "r");
    int count = 0;
    *arr = NULL;

    if (!fp) {
        fp = fopen(USER_FILE, "w");
        if (!fp) return 0;
        User admin;
        strcpy(admin.username, "admin");
        strcpy(admin.password, "admin123");
        strcpy(admin.role, "admin");
        strcpy(admin.refId, "-");
        strcpy(admin.lastLogin, "never");
        fprintf(fp, "%s %s %s %s %s\n",
                admin.username,
                admin.password,
                admin.role,
                admin.refId,
                admin.lastLogin);
        fclose(fp);
        return 1;
    }

    User tmp;
    while (fscanf(fp, "%29s %29s %14s %9s %29s",
                  tmp.username, tmp.password, tmp.role,
                  tmp.refId, tmp.lastLogin) == 5) {
        User *newArr = realloc(*arr, (count + 1) * sizeof(User));
        if (!newArr) {
            free(*arr);
            *arr = NULL;
            fclose(fp);
            return 0;
        }
        *arr = newArr;
        (*arr)[count] = tmp;
        count++;
    }
    fclose(fp);
    return count;
}

void save_users(User *arr, int count) {
    FILE *fp = fopen(USER_FILE, "w");
    int i;
    if (!fp) return;
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %s %s %s %s\n",
                arr[i].username,
                arr[i].password,
                arr[i].role,
                arr[i].refId,
                arr[i].lastLogin);
    }
    fclose(fp);
}

void update_last_login(User *arr, int count, int index) {
    time_t now = time(NULL);
    snprintf(arr[index].lastLogin, sizeof(arr[index].lastLogin), "%ld", (long)now);
    save_users(arr, count);
}

int login() {
    char uname[30], pass[30];
    User *users = NULL;
    int count = load_users(&users);
    int i;

    printf("\n===== STUDENT REPORT MANAGEMENT SYSTEM (C) =====\n");
    printf("Username: ");
    scanf("%29s", uname);
    printf("Password: ");
    scanf("%29s", pass);

    for (i = 0; i < count; i++) {
        if (strcmp(uname, users[i].username) == 0 &&
            strcmp(pass, users[i].password) == 0) {
            currentUser = users[i];
            update_last_login(users, count, i);
            write_log("Login successful", currentUser.username);
            free(users);
            return 1;
        }
    }
    write_log("Login failed", uname);
    free(users);
    return 0;
}

void add_user() {
    User *users = NULL;
    int count = load_users(&users);
    User u;
    int i;

    printf("New username: ");
    scanf("%29s", u.username);

    for (i = 0; i < count; i++) {
        if (strcmp(u.username, users[i].username) == 0) {
            printf("Username already exists.\n");
            free(users);
            return;
        }
    }

    printf("Password: ");
    scanf("%29s", u.password);
    printf("Role (admin/staff/student/parent): ");
    scanf("%14s", u.role);

    if (strcmp(u.role, "student") == 0 || strcmp(u.role, "parent") == 0) {
        printf("Linked student roll number: ");
        scanf("%9s", u.refId);
    } else {
        strcpy(u.refId, "-");
    }
    strcpy(u.lastLogin, "never");

    users = realloc(users, (count + 1) * sizeof(User));
    if (!users) {
        printf("Memory error.\n");
        return;
    }
    users[count] = u;
    count++;
    save_users(users, count);
    write_log("New user created", currentUser.username);
    printf("User created.\n");
    free(users);
}

void list_users() {
    User *users = NULL;
    int count = load_users(&users);
    int i;

    printf("\n%-15s %-10s %-8s %-12s\n", "Username", "Role", "RefID", "LastLogin");
    printf("------------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-15s %-10s %-8s %-12s\n",
               users[i].username,
               users[i].role,
               users[i].refId,
               users[i].lastLogin);
    }
    free(users);
}

void change_password() {
    char oldPass[30], newPass[30];
    User *users = NULL;
    int count = load_users(&users);
    int i, idx = -1;

    printf("Current password: ");
    scanf("%29s", oldPass);
    if (strcmp(oldPass, currentUser.password) != 0) {
        printf("Wrong password.\n");
        free(users);
        return;
    }
    printf("New password: ");
    scanf("%29s", newPass);

    for (i = 0; i < count; i++) {
        if (strcmp(users[i].username, currentUser.username) == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        free(users);
        return;
    }

    strcpy(users[idx].password, newPass);
    strcpy(currentUser.password, newPass);
    save_users(users, count);
    printf("Password changed.\n");
    free(users);
}

Student *find_student_by_roll(int roll) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].roll == roll) {
            return &students[i];
        }
    }
    return NULL;
}

float total_marks(Student *s) {
    int i;
    float sum = 0;
    for (i = 0; i < 5; i++) sum += s->marks[i];
    return sum;
}

float percentage(Student *s) {
    return total_marks(s) / 5.0f;
}

const char *grade(Student *s) {
    float p = percentage(s);
    if (p >= 90) return "A+";
    if (p >= 80) return "A";
    if (p >= 70) return "B";
    if (p >= 60) return "C";
    if (p >= 50) return "D";
    return "F";
}

int is_passed(Student *s) {
    int i;
    if (s->attendance < 75) return 0;
    for (i = 0; i < 5; i++) {
        if (s->marks[i] < 35) return 0;
    }
    return 1;
}

void print_student_report(Student *s) {
    const char *subs[5] = {"Math", "Physics", "Chem", "English", "Comp"};
    int i;

    printf("\n========== STUDENT REPORT ==========\n");
    printf("Roll      : %d\n", s->roll);
    printf("Name      : %s\n", s->name);
    printf("Dept      : %s\n", s->department);
    printf("\nSubject-wise marks:\n");
    for (i = 0; i < 5; i++) {
        printf("%-8s : %.2f\n", subs[i], s->marks[i]);
    }
    printf("\nTotal     : %.2f / 500\n", total_marks(s));
    printf("Percent   : %.2f%%\n", percentage(s));
    printf("Grade     : %s\n", grade(s));
    printf("Attendance: %.2f%%\n", s->attendance);
    printf("Status    : %s\n", is_passed(s) ? "PASSED" : "FAILED");
    printf("====================================\n");
}

void add_student() {
    Student s;
    int i;
    const char *subs[5] = {"Math", "Physics", "Chem", "English", "Comp"};

    printf("Roll number: ");
    scanf("%d", &s.roll);
    if (find_student_by_roll(s.roll)) {
        printf("Roll already exists.\n");
        return;
    }

    getchar();
    printf("Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Department: ");
    fgets(s.department, sizeof(s.department), stdin);
    s.department[strcspn(s.department, "\n")] = '\0';

    for (i = 0; i < 5; i++) {
        printf("%s marks: ", subs[i]);
        scanf("%f", &s.marks[i]);
        while (s.marks[i] < 0 || s.marks[i] > 100) {
            printf("Enter valid marks (0-100): ");
            scanf("%f", &s.marks[i]);
        }
    }

    printf("Attendance %%: ");
    scanf("%f", &s.attendance);

    students = realloc(students, (studentCount + 1) * sizeof(Student));
    if (!students) {
        studentCount = 0;
        printf("Memory error.\n");
        return;
    }
    students[studentCount] = s;
    studentCount++;
    save_students();
    write_log("Added student", currentUser.username);
    printf("Student added.\n");
}

void display_all_students() {
    int i;
    if (studentCount == 0) {
        printf("No students.\n");
        return;
    }
    printf("\n%-6s %-20s %-10s %-10s %-6s %-6s\n",
           "Roll", "Name", "Dept", "Percent", "Grade", "Res");
    printf("-----------------------------------------------------------\n");
    for (i = 0; i < studentCount; i++) {
        printf("%-6d %-20s %-10s %-10.2f %-6s %-6s\n",
               students[i].roll,
               students[i].name,
               students[i].department,
               percentage(&students[i]),
               grade(&students[i]),
               is_passed(&students[i]) ? "PASS" : "FAIL");
    }
}

void search_student() {
    int ch;
    printf("Search by:\n1. Roll\n2. Name\nChoice: ");
    scanf("%d", &ch);
    if (ch == 1) {
        int r;
        Student *s;
        printf("Enter roll: ");
        scanf("%d", &r);
        s = find_student_by_roll(r);
        if (s) print_student_report(s);
        else printf("Student not found.\n");
    } else {
        char name[50];
        int i, found = 0;

        getchar();
        printf("Enter name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        for (i = 0; i < studentCount; i++) {
            if (strstr(students[i].name, name) != NULL) {
                print_student_report(&students[i]);
                found = 1;
            }
        }
        if (!found) printf("Student not found.\n");
    }
}

void update_student(int fixedRoll) {
    int roll, i;
    Student *s;
    const char *subs[5] = {"Math", "Physics", "Chem", "English", "Comp"};

    if (fixedRoll == -1) {
        printf("Enter roll to update: ");
        scanf("%d", &roll);
    } else {
        roll = fixedRoll;
    }
    s = find_student_by_roll(roll);
    if (!s) {
        printf("Student not found.\n");
        return;
    }

    printf("1. Name\n2. Department\n3. Marks\n4. Attendance\n5. All\nChoice: ");
    scanf("%d", &i);
    getchar();

    if (i == 1 || i == 5) {
        printf("New name: ");
        fgets(s->name, sizeof(s->name), stdin);
        s->name[strcspn(s->name, "\n")] = '\0';
    }
    if (i == 2 || i == 5) {
        printf("New department: ");
        fgets(s->department, sizeof(s->department), stdin);
        s->department[strcspn(s->department, "\n")] = '\0';
    }
    if (i == 3 || i == 5) {
        int j;
        for (j = 0; j < 5; j++) {
            printf("%s: ", subs[j]);
            scanf("%f", &s->marks[j]);
        }
    }
    if (i == 4 || i == 5) {
        printf("Attendance %%: ");
        scanf("%f", &s->attendance);
    }

    save_students();
    write_log("Updated student", currentUser.username);
    printf("Student updated.\n");
}

void delete_student() {
    int roll, i, idx = -1;
    printf("Enter roll to delete: ");
    scanf("%d", &roll);
    for (i = 0; i < studentCount; i++) {
        if (students[i].roll == roll) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    printf("Delete %s (y/n)? ", students[idx].name);
    getchar();
    if (getchar() != 'y') return;

    for (i = idx; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;
    if (studentCount == 0) {
        free(students);
        students = NULL;
    } else {
        students = realloc(students, studentCount * sizeof(Student));
    }
    save_students();
    write_log("Deleted student", currentUser.username);
    printf("Student deleted.\n");
}

int cmp_student_desc(const void *a, const void *b) {
    const Student *sa = (const Student *)a;
    const Student *sb = (const Student *)b;
    float pa = percentage((Student *)sa);
    float pb = percentage((Student *)sb);
    if (pb > pa) return 1;
    if (pb < pa) return -1;
    return 0;
}

void show_toppers() {
    int n = 5, i, limit;
    if (studentCount == 0) {
        printf("No students.\n");
        return;
    }
    Student *copy = malloc(studentCount * sizeof(Student));
    if (!copy) return;
    for (i = 0; i < studentCount; i++) copy[i] = students[i];

    qsort(copy, studentCount, sizeof(Student), cmp_student_desc);
    limit = n < studentCount ? n : studentCount;

    printf("\nTop %d students:\n", limit);
    for (i = 0; i < limit; i++) {
        printf("%d. %s (Roll %d) - %.2f%%\n",
               i + 1, copy[i].name, copy[i].roll, percentage(&copy[i]));
    }
    free(copy);
}

void filter_by_department() {
    char dept[30];
    int i, found = 0;

    getchar();
    printf("Department: ");
    fgets(dept, sizeof(dept), stdin);
    dept[strcspn(dept, "\n")] = '\0';

    printf("\nStudents in %s:\n", dept);
    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].department, dept) == 0) {
            printf("%d - %s (%.2f%%)\n",
                   students[i].roll, students[i].name, percentage(&students[i]));
            found = 1;
        }
    }
    if (!found) printf("No students.\n");
}

void class_statistics() {
    int i, passed = 0;
    float total = 0, high = 0, low = 100;

    if (studentCount == 0) {
        printf("No students.\n");
        return;
    }
    for (i = 0; i < studentCount; i++) {
        float p = percentage(&students[i]);
        total += p;
        if (p > high) high = p;
        if (p < low) low = p;
        if (is_passed(&students[i])) passed++;
    }
    printf("\nClass stats:\n");
    printf("Total students : %d\n", studentCount);
    printf("Average        : %.2f%%\n", total / studentCount);
    printf("Highest        : %.2f%%\n", high);
    printf("Lowest         : %.2f%%\n", low);
    printf("Pass rate      : %.2f%%\n", (passed * 100.0f) / studentCount);
}

void export_csv() {
    FILE *fp = fopen("student_report.csv", "w");
    int i, j;
    if (!fp) {
        printf("Cannot open CSV file.\n");
        return;
    }
    fprintf(fp, "Roll,Name,Dept,Math,Physics,Chem,English,Comp,Total,Percent,Grade,Status,Attendance\n");
    for (i = 0; i < studentCount; i++) {
        fprintf(fp, "%d,%s,%s,", students[i].roll, students[i].name, students[i].department);
        for (j = 0; j < 5; j++) {
            fprintf(fp, "%.2f,", students[i].marks[j]);
        }
        fprintf(fp, "%.2f,%.2f,%s,%s,%.2f\n",
                total_marks(&students[i]),
                percentage(&students[i]),
                grade(&students[i]),
                is_passed(&students[i]) ? "PASSED" : "FAILED",
                students[i].attendance);
    }
    fclose(fp);
    printf("Exported to student_report.csv\n");
}

void view_own_report_from_link() {
    int roll = -1;
    Student *s;
    if (strcmp(currentUser.refId, "-") == 0) {
        printf("Account not linked to any roll.\n");
        return;
    }
    roll = atoi(currentUser.refId);
    if (roll <= 0) {
        printf("Invalid linked roll.\n");
        return;
    }
    s = find_student_by_roll(roll);
    if (!s) {
        printf("No record for linked roll.\n");
        return;
    }
    print_student_report(s);
}

void admin_menu() {
    int ch;
    while (1) {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add student\n");
        printf("2. View all students\n");
        printf("3. Search student\n");
        printf("4. Update student\n");
        printf("5. Delete student\n");
        printf("6. Filter by department\n");
        printf("7. Show toppers\n");
        printf("8. Class statistics\n");
        printf("9. Export CSV\n");
        printf("10. Manage users\n");
        printf("11. Change password\n");
        printf("0. Logout\n");
        printf("Choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: add_student(); break;
            case 2: display_all_students(); break;
            case 3: search_student(); break;
            case 4: update_student(-1); break;
            case 5: delete_student(); break;
            case 6: filter_by_department(); break;
            case 7: show_toppers(); break;
            case 8: class_statistics(); break;
            case 9: export_csv(); break;
            case 10: {
                int u;
                printf("1. Add user\n2. List users\nChoice: ");
                scanf("%d", &u);
                if (u == 1) add_user();
                else list_users();
                break;
            }
            case 11: change_password(); break;
            case 0: return;
        }
    }
}

void staff_menu() {
    int ch;
    while (1) {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Add student\n");
        printf("2. View all students\n");
        printf("3. Search student\n");
        printf("4. Update student\n");
        printf("5. Filter by department\n");
        printf("6. Show toppers\n");
        printf("7. Class statistics\n");
        printf("8. Export CSV\n");
        printf("9. Change password\n");
        printf("0. Logout\n");
        printf("Choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: add_student(); break;
            case 2: display_all_students(); break;
            case 3: search_student(); break;
            case 4: update_student(-1); break;
            case 5: filter_by_department(); break;
            case 6: show_toppers(); break;
            case 7: class_statistics(); break;
            case 8: export_csv(); break;
            case 9: change_password(); break;
            case 0: return;
        }
    }
}

void student_menu() {
    int ch;
    while (1) {
        printf("\n===== STUDENT MENU =====\n");
        printf("1. View my report\n");
        printf("2. Change password\n");
        printf("0. Logout\n");
        printf("Choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: view_own_report_from_link(); break;
            case 2: change_password(); break;
            case 0: return;
        }
    }
}

void parent_menu() {
    int ch;
    while (1) {
        printf("\n===== PARENT MENU =====\n");
        printf("1. View child report\n");
        printf("2. Change password\n");
        printf("0. Logout\n");
        printf("Choice: ");
        scanf("%d", &ch);
        switch (ch) {
            case 1: view_own_report_from_link(); break;
            case 2: change_password(); break;
            case 0: return;
        }
    }
}

int main() {
    int attempts = 3;
    load_students();

    while (attempts > 0) {
        if (login()) {
            printf("\nWelcome, %s (%s)\n", currentUser.username, currentUser.role);
            if (strcmp(currentUser.role, "admin") == 0) {
                admin_menu();
            } else if (strcmp(currentUser.role, "staff") == 0) {
                staff_menu();
            } else if (strcmp(currentUser.role, "student") == 0) {
                student_menu();
            } else if (strcmp(currentUser.role, "parent") == 0) {
                parent_menu();
            } else {
                printf("Unknown role.\n");
            }
            printf("Logged out.\n");
            break;
        } else {
            attempts--;
            printf("Invalid credentials. %d attempts left.\n", attempts);
        }
    }

    if (attempts == 0) {
        printf("Too many failed attempts.\n");
    }

    if (students) free(students);
    return 0;
}
