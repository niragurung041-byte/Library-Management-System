#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Member {
    int id;
    char name[50];
    char phone[20];
    char email[50];
};

void addMember() {
    struct Member m;
    FILE *fp = fopen("members.dat", "ab");

    if (fp == NULL) {
        printf("File opening error!\n");
        return;
    }

    printf("\nEnter Member ID: ");
    scanf("%d", &m.id);

    printf("Enter Member Name: ");
    scanf(" %49[^\n]", m.name);

    printf("Enter Phone Number: ");
    scanf(" %19s", m.phone);

    printf("Enter Email: ");
    scanf(" %49s", m.email);

    fwrite(&m, sizeof(m), 1, fp);
    fclose(fp);

    printf("\nMember added successfully!\n");
}

void displayMembers() {
    struct Member m;
    FILE *fp = fopen("members.dat", "rb");

    if (fp == NULL) {
        printf("\nNo member records found!\n");
        return;
    }

    printf("\n--- Member Records ---\n");

    while (fread(&m, sizeof(m), 1, fp)) {
        printf("\nMember ID: %d", m.id);
        printf("\nName: %s", m.name);
        printf("\nPhone: %s", m.phone);
        printf("\nEmail: %s\n", m.email);
    }

    fclose(fp);
}

void searchMember() {
    struct Member m;
    int id, found = 0;

    FILE *fp = fopen("members.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Member ID to search: ");
    scanf("%d", &id);

    while (fread(&m, sizeof(m), 1, fp)) {
        if (m.id == id) {
            printf("\nMember Found!");
            printf("\nID: %d", m.id);
            printf("\nName: %s", m.name);
            printf("\nPhone: %s", m.phone);
            printf("\nEmail: %s\n", m.email);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nMember not found!\n");

    fclose(fp);
}

void updateMember() {
    struct Member m;
    int id, found = 0;

    FILE *fp = fopen("members.dat", "rb+");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Member ID to update: ");
    scanf("%d", &id);

    while (fread(&m, sizeof(m), 1, fp)) {
        if (m.id == id) {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", m.name);

            printf("Enter New Phone: ");
            scanf(" %19s", m.phone);

            printf("Enter New Email: ");
            scanf(" %49s", m.email);

            fseek(fp, -(long)sizeof(m), SEEK_CUR);
            fwrite(&m, sizeof(m), 1, fp);

            found = 1;
            printf("\nMember updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("\nMember not found!\n");

    fclose(fp);
}

void deleteMember() {
    struct Member m;
    int id, found = 0;

    FILE *fp = fopen("members.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("\nFile opening error!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("\nEnter Member ID to delete: ");
    scanf("%d", &id);

    while (fread(&m, sizeof(m), 1, fp)) {
        if (m.id == id) {
            found = 1;
        } else {
            fwrite(&m, sizeof(m), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("members.dat");
    rename("temp.dat", "members.dat");

    if (found)
        printf("\nMember deleted successfully!\n");
    else
        printf("\nMember not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== LIBRARY MEMBER MANAGEMENT =====");
        printf("\n1. Add Member");
        printf("\n2. Display Members");
        printf("\n3. Search Member");
        printf("\n4. Update Member");
        printf("\n5. Delete Member");
        printf("\n6. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMember();
                break;

            case 2:
                displayMembers();
                break;

            case 3:
                searchMember();
                break;

            case 4:
                updateMember();
                break;

            case 5:
                deleteMember();
                break;

            case 6:
                printf("\nThank you!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
