#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "records.dat"
#define SWAP_FILE "swap.dat"

struct Student {
    int roll;
    char name[40];
    char branch[15];
    int year;
    float cgpa;
};

/* Reads one full line, so names may contain spaces */
void readText(const char *msg, char *out, int size)
{
    int ch;
    do {
        printf("%s", msg);
        if (fgets(out, size, stdin) == NULL) exit(0);
        if (strchr(out, '\n') == NULL)
            while ((ch = getchar()) != '\n' && ch != EOF);
        out[strcspn(out, "\n")] = '\0';
    } while (out[0] == '\0');
}

/* Repeats the question until the value is inside the range */
float readNumber(const char *msg, float low, float high)
{
    char line[30];
    float value;
    char extra;
    while (1) {
        readText(msg, line, sizeof line);
        if (sscanf(line, "%f %c", &value, &extra) == 1
            && value >= low && value <= high)
            return value;
        printf("Enter a value from %.0f to %.0f.\n", low, high);
    }
}

int readWhole(const char *msg, int low, int high)
{
    float v = readNumber(msg, low, high);
    while (v != (int)v)
        v = readNumber("Enter a whole number: ", low, high);
    return (int)v;
}

/* Returns the position of a record in the file, or -1 */
long findRecord(int roll, struct Student *s)
{
    long pos = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) return -1;
    while (fread(s, sizeof *s, 1, fp) == 1) {
        if (s->roll == roll) {
            fclose(fp);
            return pos;
        }
        pos++;
    }
    fclose(fp);
    return -1;
}

void readDetails(struct Student *s)
{
    readText("Name: ", s->name, sizeof s->name);
    readText("Branch: ", s->branch, sizeof s->branch);
    s->year = readWhole("Year (1-4): ", 1, 4);
    s->cgpa = readNumber("CGPA (0-10): ", 0, 10);
}

void showRecord(const struct Student *s)
{
    printf("%-8d %-18s %-8s %-4d %.2f\n",
           s->roll, s->name, s->branch, s->year, s->cgpa);
}

void addRecord(void)
{
    struct Student s = {0}, old;
    FILE *fp;
    s.roll = readWhole("Roll number: ", 1, 999999);
    if (findRecord(s.roll, &old) >= 0) {
        printf("This roll number already exists.\n");
        return;
    }
    readDetails(&s);
    fp = fopen(DATA_FILE, "ab");
    if (fp == NULL) {
        printf("Cannot open file.\n");
        return;
    }
    if (fwrite(&s, sizeof s, 1, fp) == 1)
        printf("Record saved.\n");
    else
        printf("Write failed.\n");
    fclose(fp);
}

void listRecords(void)
{
    struct Student s;
    int count = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp != NULL) {
        while (fread(&s, sizeof s, 1, fp) == 1) {
            showRecord(&s);
            count++;
        }
        fclose(fp);
    }
    printf("Total records: %d\n", count);
}

void searchRecord(void)
{
    struct Student s;
    int roll = readWhole("Roll number to search: ", 1, 999999);
    if (findRecord(roll, &s) >= 0)
        showRecord(&s);
    else
        printf("Record not found.\n");
}

void modifyRecord(void)
{
    struct Student s;
    FILE *fp;
    int roll = readWhole("Roll number to update: ", 1, 999999);
    long pos = findRecord(roll, &s);
    if (pos < 0) {
        printf("Record not found.\n");
        return;
    }
    readDetails(&s);
    fp = fopen(DATA_FILE, "r+b");
    if (fp == NULL) {
        printf("Cannot open file.\n");
        return;
    }
    fseek(fp, pos * (long)sizeof s, SEEK_SET);
    if (fwrite(&s, sizeof s, 1, fp) == 1)
        printf("Record updated.\n");
    else
        printf("Write failed.\n");
    fclose(fp);
}

void removeRecord(void)
{
    struct Student s;
    FILE *in, *out;
    int ok = 1;
    int roll = readWhole("Roll number to delete: ", 1, 999999);
    if (findRecord(roll, &s) < 0) {
        printf("Record not found.\n");
        return;
    }
    in = fopen(DATA_FILE, "rb");
    out = fopen(SWAP_FILE, "wb");
    if (in == NULL || out == NULL) {
        if (in) fclose(in);
        if (out) fclose(out);
        printf("Cannot open file.\n");
        return;
    }
    while (fread(&s, sizeof s, 1, in) == 1)
        if (s.roll != roll && fwrite(&s, sizeof s, 1, out) != 1)
            ok = 0;
    fclose(in);
    if (fclose(out) != 0) ok = 0;
    if (ok && remove(DATA_FILE) == 0
            && rename(SWAP_FILE, DATA_FILE) == 0)
        printf("Record deleted.\n");
    else
        printf("Delete failed.\n");
}

int main(void)
{
    int option;
    do {
        printf("\n1.Add 2.List 3.Search 4.Update 5.Delete 6.Exit\n");
        option = readWhole("Option: ", 1, 6);
        switch (option) {
        case 1: addRecord(); break;
        case 2: listRecords(); break;
        case 3: searchRecord(); break;
        case 4: modifyRecord(); break;
        case 5: removeRecord(); break;
        default: printf("Program closed.\n");
        }
    } while (option != 6);
    return 0;
}
