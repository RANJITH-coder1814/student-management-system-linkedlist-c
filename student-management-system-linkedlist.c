#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[20];
    char name[50];
    char programme[30];
    int semester;
    char phone[15];
    struct Student *next;
};

struct Student *head = NULL;

struct Student* createStudent() {
    struct Student *newStudent = (struct Student*)malloc(sizeof(struct Student));

    printf("Enter Student Details:\n");

    printf("USN: ");
    scanf("%s", newStudent->usn);

    printf("Name: ");
    getchar();
    fgets(newStudent->name, sizeof(newStudent->name), stdin);
    newStudent->name[strcspn(newStudent->name, "\n")] = 0;

    printf("Programme: ");
    fgets(newStudent->programme, sizeof(newStudent->programme), stdin);
    newStudent->programme[strcspn(newStudent->programme, "\n")] = 0;

    printf("Semester: ");
    scanf("%d", &newStudent->semester);

    printf("Phone Number: ");
    scanf("%s", newStudent->phone);

    newStudent->next = NULL;
    return newStudent;
}

void createList() {
    int n;
    printf("Enter number of students to add: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid number of students!\n");
        return;
    }

    printf("\n--- Creating Student List using Front Insertion ---\n");

    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);
        struct Student *newStudent = createStudent();

        newStudent->next = head;
        head = newStudent;

        printf("Student added successfully!\n");
    }

    printf("\n%d students added to the database.\n", n);
}

void display() {
    if (head == NULL) {
        printf("No student records found!\n");
        return;
    }

    struct Student *current = head;
    int count = 0;

    printf("\n=== STUDENT DATABASE ===\n");
    printf("%-15s %-20s %-15s %-8s %-15s\n",
           "USN", "Name", "Programme", "Semester", "Phone");
    printf("------------------------------------------------------------------------\n");

    while (current != NULL) {
        printf("%-15s %-20s %-15s %-8d %-15s\n",
               current->usn, current->name, current->programme,
               current->semester, current->phone);
        current = current->next;
        count++;
    }

    printf("------------------------------------------------------------------------\n");
    printf("Total number of students: %d\n", count);
}

void insertAtEnd() {
    struct Student *newStudent = createStudent();

    if (head == NULL) {
        head = newStudent;
    } else {
        struct Student *current = head;
        while (current->next != NULL)
            current = current->next;

        current->next = newStudent;
    }

    printf("Student record inserted at the end successfully!\n");
}

void deleteFromEnd() {
    if (head == NULL) {
        printf("List is empty! No student to delete.\n");
        return;
    }

    if (head->next == NULL) {
        printf("Deleted student: %s (%s)\n", head->name, head->usn);
        free(head);
        head = NULL;
        return;
    }

    struct Student *current = head;
    while (current->next->next != NULL)
        current = current->next;

    printf("Deleted student: %s (%s)\n",
           current->next->name, current->next->usn);

    free(current->next);
    current->next = NULL;
}

void insertAtFront() {
    struct Student *newStudent = createStudent();
    newStudent->next = head;
    head = newStudent;
    printf("Student record inserted at the front successfully!\n");
}

void deleteFromFront() {
    if (head == NULL) {
        printf("Stack Underflow! No student to delete.\n");
        return;
    }

    struct Student *temp = head;
    head = head->next;

    printf("Deleted student: %s (%s)\n", temp->name, temp->usn);
    free(temp);
}

void demonstrateStack() {
    int choice;

    printf("\n=== STACK OPERATIONS DEMONSTRATION ===\n");
    printf("Using front of the list as stack top\n");

    while (1) {
        printf("\nStack Operations:\n");
        printf("1. Push (Insert at front)\n");
        printf("2. Pop (Delete from front)\n");
        printf("3. Display Stack\n");
        printf("4. Return to main menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertAtFront(); break;
            case 2: deleteFromFront(); break;
            case 3: display(); break;
            case 4: return;
            default: printf("Invalid choice!\n");
        }
    }
}

int main() {
    int choice;

    printf("=== STUDENT INFORMATION MANAGEMENT SYSTEM ===\n");

    while (1) {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Create Student List (Front Insertion)\n");
        printf("2. Display All Students and Count\n");
        printf("3. Insert Student at End\n");
        printf("4. Delete Student from End\n");
        printf("5. Insert Student at Front\n");
        printf("6. Delete Student from Front\n");
        printf("7. Demonstrate Stack Operations\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createList(); break;
            case 2: display(); break;
            case 3: insertAtEnd(); break;
            case 4: deleteFromEnd(); break;
            case 5: insertAtFront(); break;
            case 6: deleteFromFront(); break;
            case 7: demonstrateStack(); break;
            case 8:
                printf("Thank you for using Student Management System!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}
