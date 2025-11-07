#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student {
    int id;
    char name[50];
    int age;
    float marks;
};

void addRecord();
void displayRecords();
void modifyRecord();
void deleteRecord();

int main() {
    int choice;
    while (1) {
        printf("\n===== Student Record Management =====\n");
        printf("1. Add Record\n");
        printf("2. Display Records\n");
        printf("3. Modify Record\n");
        printf("4. Delete Record\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: modifyRecord(); break;
            case 4: deleteRecord(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void addRecord() {
    struct student s;
    FILE *fp = fopen("students.dat", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter ID: ");
    scanf("%d", &s.id);
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("Record added successfully!\n");
}

void displayRecords() {
    struct student s;
    FILE *fp = fopen("students.dat", "rb");
    if (!fp) {
        printf("No records found!\n");
        return;
    }
    printf("\nID\tName\tAge\tMarks\n");
    printf("----------------------------------\n");
    while (fread(&s, sizeof(s), 1, fp)) {
        printf("%d\t%s\t%d\t%.2f\n", s.id, s.name, s.age, s.marks);
    }
    fclose(fp);
}

void modifyRecord() {
    struct student s;
    int id, found = 0;
    FILE *fp = fopen("students.dat", "rb+");
    if (!fp) {
        printf("File not found!\n");
        return;
    }
    printf("Enter ID to modify: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            found = 1;
            printf("Enter new Name: ");
            scanf("%s", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Marks: ");
            scanf("%f", &s.marks);
            fseek(fp, -sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            printf("Record modified successfully!\n");
            break;
        }
    }
    if (!found) printf("Record not found!\n");
    fclose(fp);
}

void deleteRecord() {
    struct student s;
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    int id, found = 0;

    if (!fp) {
        printf("No records found!\n");
        return;
    }
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id != id)
            fwrite(&s, sizeof(s), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) printf("Record deleted successfully!\n");
    else printf("Record not found!\n");
}
