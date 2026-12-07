#include <stdio.h>

#define MAX 100

struct Employee {
    int id;
    char name[50];
    char dept[30];
    float salary;
};

struct Employee emp[MAX];
int count = 0;

/* Read all employees from employee.json into the array */
void loadFromFile() {
    char line[200];
    FILE *fp = fopen("employee.json", "r");

    count = 0;
    if (fp == NULL)
        return;   /* file not created yet */

    while (fgets(line, sizeof(line), fp) != NULL && count < MAX) {
        if (sscanf(line, " {\"id\": %d, \"name\": \"%49[^\"]\", \"dept\": \"%29[^\"]\", \"salary\": %f",
                   &emp[count].id, emp[count].name, emp[count].dept, &emp[count].salary) == 4) {
            count++;
        }
    }
    fclose(fp);
}

/* Write the whole array to employee.json */
void saveToFile() {
    int i;
    FILE *fp = fopen("employee.json", "w");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "[\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "  {\"id\": %d, \"name\": \"%s\", \"dept\": \"%s\", \"salary\": %.2f}",
                emp[i].id, emp[i].name, emp[i].dept, emp[i].salary);
        if (i < count - 1)
            fprintf(fp, ",");   /* comma after every record except the last */
        fprintf(fp, "\n");
    }
    fprintf(fp, "]\n");
    fclose(fp);
}

void addEmployee() {
    if (count == MAX) {
        printf("List is full!\n");
        return;
    }

    printf("Enter ID: ");
    scanf("%d", &emp[count].id);
    printf("Enter Name: ");
    scanf("%s", emp[count].name);
    printf("Enter Department: ");
    scanf("%s", emp[count].dept);
    printf("Enter Salary: ");
    scanf("%f", &emp[count].salary);

    count++;
    saveToFile();
    printf("Employee added!\n");
}

void displayEmployees() {
    int i;

    if (count == 0) {
        printf("No records found.\n");
        return;
    }

    printf("\nID\tName\tDepartment\tSalary\n");
    for (i = 0; i < count; i++) {
        printf("%d\t%s\t%s\t\t%.2f\n", emp[i].id, emp[i].name, emp[i].dept, emp[i].salary);
    }
}

void searchEmployee() {
    int i, id, found = 0;

    printf("Enter ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (emp[i].id == id) {
            printf("ID: %d\nName: %s\nDepartment: %s\nSalary: %.2f\n",
                   emp[i].id, emp[i].name, emp[i].dept, emp[i].salary);
            found = 1;
        }
    }
    if (found == 0)
        printf("Employee not found.\n");
}

void deleteEmployee() {
    int i, j, id, found = 0;

    printf("Enter ID to delete: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (emp[i].id == id) {
            /* shift the rest of the array one place left */
            for (j = i; j < count - 1; j++) {
                emp[j] = emp[j + 1];
            }
            count--;
            found = 1;
            break;
        }
    }

    if (found == 1) {
        saveToFile();
        printf("Employee deleted!\n");
    } else {
        printf("Employee not found.\n");
    }
}

int main() {
    int choice;

    loadFromFile();

    while (1) {
        printf("\n--- Employee Management System (JSON) ---\n");
        printf("1. Add Employee\n");
        printf("2. Display Employees\n");
        printf("3. Search Employee\n");
        printf("4. Delete Employee\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: deleteEmployee(); break;
            case 5: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
