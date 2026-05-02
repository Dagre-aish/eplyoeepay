#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Employee
struct Employee {
    int id;
    char name[50];
    char department[50];
    float basic, allowance, deductions, net;
    struct Employee *next;
};

struct Employee *head = NULL;

// Function to calculate net salary
float calculateNet(float basic, float allowance, float deductions) {
    return basic + allowance - deductions;
}

// Add Employee
void addEmployee() {
    struct Employee *newNode = (struct Employee*)malloc(sizeof(struct Employee));

    printf("\nEnter Employee ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Department: ");
    scanf(" %[^\n]", newNode->department);

    printf("Enter Basic Salary: ");
    scanf("%f", &newNode->basic);

    printf("Enter Allowance: ");
    scanf("%f", &newNode->allowance);

    printf("Enter Deductions: ");
    scanf("%f", &newNode->deductions);

    newNode->net = calculateNet(newNode->basic, newNode->allowance, newNode->deductions);
    newNode->next = NULL;

    // Insert at beginning
    newNode->next = head;
    head = newNode;

    printf("\nEmployee added successfully!\n");
}

// Display Employees
void displayEmployees() {
    struct Employee *temp = head;

    if (temp == NULL) {
        printf("\nNo employee records found!\n");
        return;
    }

    printf("\nEmployee Records:\n");
    while (temp != NULL) {
        printf("\nID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nDepartment: %s", temp->department);
        printf("\nBasic Salary: %.2f", temp->basic);
        printf("\nAllowance: %.2f", temp->allowance);
        printf("\nDeductions: %.2f", temp->deductions);
        printf("\nNet Salary: %.2f\n", temp->net);
        printf("---------------------------\n");

        temp = temp->next;
    }
}

// Search Employee
void searchEmployee() {
    int id;
    printf("\nEnter Employee ID to search: ");
    scanf("%d", &id);

    struct Employee *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nEmployee Found:\n");
            printf("Name: %s\n", temp->name);
            printf("Department: %s\n", temp->department);
            printf("Net Salary: %.2f\n", temp->net);
            return;
        }
        temp = temp->next;
    }

    printf("\nEmployee not found!\n");
}

// Delete Employee
void deleteEmployee() {
    int id;
    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &id);

    struct Employee *temp = head, *prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL) {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }

            free(temp);
            printf("\nEmployee deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("\nEmployee not found!\n");
}

// Main Menu
int main() {
    int choice;

    while (1) {
        printf("\n===== Employee Payroll Management System =====\n");
        printf("1. Add Employee\n");
        printf("2. Display Employees\n");
        printf("3. Search Employee\n");
        printf("4. Delete Employee\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                displayEmployees();
                break;
            case 3:
                searchEmployee();
                break;
            case 4:
                deleteEmployee();
                break;
            case 5:
                printf("\nExiting program...\n");
                exit(0);
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
