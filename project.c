#include <stdio.h>
#include <string.h>

#define MAX 100
#define VAT_RATE 0.05

int job_no[MAX];
char customer[MAX][50];
char device[MAX][30];
char part_name[MAX][40];

int category[MAX];
int month[MAX];
int warranty[MAX];
int parts_qty[MAX];

double parts_price[MAX];
double labour[MAX];
double subtotal[MAX];
double vat[MAX];
double total[MAX];

int n = 0;

void read_text(char message[], char text[], int size);
int read_int(char message[], int min, int max);
double read_double(char message[]);
void calculate(int i);
void add_job(void);
void search_id(int key, int *pos, int *found);
void search_name(char key[], int *pos, int *found);
void update_job(void);
void delete_job(void);
void list_jobs(void);
void display_job(int i);
void monthly_report(void);
void save_to_file(void);
void load_from_file(void);
void copy_job(int destination, int source);

void read_text(char message[], char text[], int size)
{
    printf("%s", message);
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int read_int(char message[], int min, int max)
{
    char line[100];
    int value;
    char extra;

    while (1) {
        printf("%s", message);
        fgets(line, sizeof(line), stdin);

        if (sscanf(line, "%d %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }

        printf("Invalid input. Try again.\n");
    }
}

double read_double(char message[])
{
    char line[100];
    double value;
    char extra;

    while (1) {
        printf("%s", message);
        fgets(line, sizeof(line), stdin);

        if (sscanf(line, "%lf %c", &value, &extra) == 1 &&
            value >= 0) {
            return value;
        }

        printf("Invalid amount. Try again.\n");
    }
}

void calculate(int i)
{
    subtotal[i] = parts_qty[i] * parts_price[i] + labour[i];
    vat[i] = subtotal[i] * VAT_RATE;
    total[i] = subtotal[i] + vat[i];
}

void add_job(void)
{
    int id, pos, found;

    if (n >= MAX) {
        printf("Job record limit reached.\n");
        return;
    }

    id = read_int("JOB NO      : ", 1, 999999);

    search_id(id, &pos, &found);

    if (found) {
        printf("This Job ID already exists.\n");
        return;
    }

    job_no[n] = id;

    read_text("CUSTOMER    : ", customer[n], 50);
    read_text("DEVICE      : ", device[n], 30);
    read_text("PART NAME   : ", part_name[n], 40);

    category[n] = read_int("CATEGORY (1.Phone 2.Tablet 3.Laptop): ", 1, 3);
    month[n] = read_int("MONTH       : ", 1, 12);
    warranty[n] = read_int("WARRANTY    : ", 0, 3650);
    parts_qty[n] = read_int("PARTS QTY   : ", 0, 10000);

    parts_price[n] = read_double("PARTS PRICE : ");
    labour[n] = read_double("LABOUR COST : ");

    calculate(n);

    printf("Job added successfully.\n");

    n++;
}

void search_id(int key, int *pos, int *found)
{
    int i;

    *found = 0;
    *pos = -1;

    for (i = 0; i < n; i++) {
        if (job_no[i] == key) {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void search_name(char key[], int *pos, int *found)
{
    int i;

    *found = 0;
    *pos = -1;

    for (i = 0; i < n; i++) {
        if (strstr(part_name[i], key) != NULL) {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void display_job(int i)
{
    printf("\n----------------------------------\n");

    printf("JOB NO    : %d\n", job_no[i]);
    printf("CUSTOMER  : %s\n", customer[i]);
    printf("DEVICE    : %s\n", device[i]);
    printf("PART NAME : %s\n", part_name[i]);
    printf("WARRANTY  : %d days\n", warranty[i]);
    printf("QUANTITY  : %d\n", parts_qty[i]);

    printf("SUBTOTAL  : %.2f\n", subtotal[i]);
    printf("VAT       : %.2f\n", vat[i]);
    printf("TOTAL     : %.2f\n", total[i]);

    printf("----------------------------------\n");
}

void update_job(void)
{
    int id, pos, found;

    id = read_int("Enter Job ID to update: ", 1, 999999);

    search_id(id, &pos, &found);

    if (!found) {
        printf("Job not found.\n");
        return;
    }

    printf("Enter updated information:\n");

    read_text("CUSTOMER    : ", customer[pos], 50);
    read_text("DEVICE      : ", device[pos], 30);
    read_text("PART NAME   : ", part_name[pos], 40);

    category[pos] = read_int("CATEGORY (1-3): ", 1, 3);
    month[pos] = read_int("MONTH       : ", 1, 12);
    warranty[pos] = read_int("WARRANTY    : ", 0, 3650);
    parts_qty[pos] = read_int("PARTS QTY   : ", 0, 10000);

    parts_price[pos] = read_double("PARTS PRICE : ");
    labour[pos] = read_double("LABOUR COST : ");

    calculate(pos);

    printf("Job updated successfully.\n");
}

void copy_job(int destination, int source)
{
    job_no[destination] = job_no[source];

    strcpy(customer[destination], customer[source]);
    strcpy(device[destination], device[source]);
    strcpy(part_name[destination], part_name[source]);

    category[destination] = category[source];
    month[destination] = month[source];
    warranty[destination] = warranty[source];
    parts_qty[destination] = parts_qty[source];

    parts_price[destination] = parts_price[source];
    labour[destination] = labour[source];
    subtotal[destination] = subtotal[source];
    vat[destination] = vat[source];
    total[destination] = total[source];
}

void delete_job(void)
{
    int id, pos, found, i;

    id = read_int("Enter Job ID to delete: ", 1, 999999);

    search_id(id, &pos, &found);

    if (!found) {
        printf("Job not found.\n");
        return;
    }

    for (i = pos; i < n - 1; i++) {
        copy_job(i, i + 1);
    }

    n--;

    printf("Job deleted successfully.\n");
}

void list_jobs(void)
{
    int i;

    if (n == 0) {
        printf("No job records available.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        display_job(i);
    }
}

void monthly_report(void)
{
    int report[3][12] = {0};
    int i, j;

    for (i = 0; i < n; i++) {
        report[category[i] - 1][month[i] - 1]++;
    }

    printf("\nMONTHLY JOB REPORT\n");

    printf("Category ");

    for (j = 0; j < 12; j++) {
        printf("%4d", j + 1);
    }

    printf("\n");

    for (i = 0; i < 3; i++) {

        if (i == 0)
            printf("Phone    ");
        else if (i == 1)
            printf("Tablet   ");
        else
            printf("Laptop   ");

        for (j = 0; j < 12; j++) {
            printf("%4d", report[i][j]);
        }

        printf("\n");
    }
}

void save_to_file(void)
{
    FILE *fp;
    int i;

    fp = fopen("jobs.txt", "w");

    if (fp == NULL) {
        printf("Cannot save the file.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        fprintf(fp,
        "%d|%49s|%29s|%39s|%d|%d|%d|%d|%.2f|%.2f\n",
        job_no[i],
        customer[i],
        device[i],
        part_name[i],
        category[i],
        month[i],
        warranty[i],
        parts_qty[i],
        parts_price[i],
        labour[i]);
    }

    fclose(fp);

    printf("Records saved successfully.\n");
}

void load_from_file(void)
{
    FILE *fp;

    fp = fopen("jobs.txt", "r");

    if (fp == NULL) {
        return;
    }

    n = 0;

    while (n < MAX &&
        fscanf(fp,
        "%d|%49[^|]|%29[^|]|%39[^|]|%d|%d|%d|%d|%lf|%lf",
        &job_no[n],
        customer[n],
        device[n],
        part_name[n],
        &category[n],
        &month[n],
        &warranty[n],
        &parts_qty[n],
        &parts_price[n],
        &labour[n]) == 10) {

        calculate(n);
        n++;
    }

    fclose(fp);
}

int main(void)
{
    int choice;
    int id, pos, found;
    char name[40];

    load_from_file();

    printf("====================================\n");
    printf("   MOBILE REPAIR SHOP MANAGEMENT\n");
    printf("====================================\n");

    printf("Loaded %d job record(s).\n", n);

    do {
        printf("\n1. Add New Job");
        printf("\n2. Search by Job ID");
        printf("\n3. Search by Part Name");
        printf("\n4. Update Job");
        printf("\n5. Delete Job");
        printf("\n6. Show All Jobs");
        printf("\n7. Monthly Report");
        printf("\n8. Exit\n");

        choice = read_int("Enter Choice: ", 1, 8);

        switch (choice) {

        case 1:
            add_job();
            break;

        case 2:
            id = read_int("Enter Job ID: ", 1, 999999);

            search_id(id, &pos, &found);

            if (found)
                display_job(pos);
            else
                printf("Job not found.\n");

            break;

        case 3:
            read_text("Enter Part Name: ", name, 40);

            search_name(name, &pos, &found);

            if (found)
                display_job(pos);
            else
                printf("Part name not found.\n");

            break;

        case 4:
            update_job();
            break;

        case 5:
            delete_job();
            break;

        case 6:
            list_jobs();
            break;

        case 7:
            monthly_report();
            break;

        case 8:
            save_to_file();
            printf("Goodbye!\n");
            break;
        }

    } while (choice != 8);

    return 0;
}
