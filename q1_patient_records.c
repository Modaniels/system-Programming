/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 1:
 * Jesse is a doctor who wants a program that records patient names
 * and diagnoses as a 2D array. This program demonstrates dynamic
 * memory allocation for 2D arrays using malloc() and free().
 *
 * We use a char*** (triple pointer) because:
 *   - First level (char ***): array of patients (rows)
 *   - Second level (char **): each patient has 2 fields (columns)
 *   - Third level (char *): each field is a string (name or diagnosis)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 200

int main() {
    int num_patients;
    int i, j;
    int len;
    char buffer[MAX_INPUT];  // temp buffer to read user input
    int num_columns = 2;     // column 0 = name, column 1 = diagnosis

    printf("Dr. Jesse's Patient Record System\n\n");
    printf("How many patients do you want to record? ");
    scanf("%d", &num_patients);

    if (num_patients <= 0) {
        printf("Error: Number of patients must be positive.\n");
        return 1;
    }

    // clear leftover newline from scanf so fgets works properly
    getchar();

    // allocate an array of num_patients row pointers using malloc
    // each row pointer will point to an array of 2 strings (name + diagnosis)
    char ***records = (char ***)malloc(num_patients * sizeof(char **));
    if (records == NULL) {
        printf("Error: malloc failed for row pointers.\n");
        return 1;
    }

    // for each patient, allocate an array of 2 column pointers
    for (i = 0; i < num_patients; i++) {
        records[i] = (char **)malloc(num_columns * sizeof(char *));
        if (records[i] == NULL) {
            printf("Error: malloc failed for row %d.\n", i);
            return 1;
        }
        // set both columns to NULL initially
        for (j = 0; j < num_columns; j++) {
            records[i][j] = NULL;
        }
    }

    printf("\nEnter patient details\n");

    for (i = 0; i < num_patients; i++) {
        printf("Patient %d:\n", i + 1);

        // read patient name
        printf("  Name: ");
        fgets(buffer, MAX_INPUT, stdin);

        // remove the trailing newline that fgets adds
        len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n')
            buffer[len - 1] = '\0';

        // allocate just enough memory for the name string
        // strlen gives character count, +1 for the null terminator
        records[i][0] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (records[i][0] == NULL) {
            printf("Error: malloc failed for name.\n");
            return 1;
        }
        strcpy(records[i][0], buffer);

        // read diagnosis
        printf("  Diagnosis: ");
        fgets(buffer, MAX_INPUT, stdin);

        len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n')
            buffer[len - 1] = '\0';

        // allocate memory for diagnosis string
        records[i][1] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (records[i][1] == NULL) {
            printf("Error: malloc failed for diagnosis.\n");
            return 1;
        }
        strcpy(records[i][1], buffer);

        printf("\n");
    }

    // display all records
    printf("\nPatient Records Summary\n");
    printf("%-5s %-25s %-30s\n", "No.", "Patient Name", "Diagnosis");
   
    for (i = 0; i < num_patients; i++) {
        printf("%-5d %-25s %-30s\n", i + 1, records[i][0], records[i][1]);
    }

    printf("\nTotal patients recorded: %d\n", num_patients);

    // free all dynamically allocated memory
    // we free in reverse order: strings first, then row arrays, then the top array
    // if we free the top array first we lose access to the inner pointers (memory leak)
    for (i = 0; i < num_patients; i++) {
        for (j = 0; j < num_columns; j++) {
            free(records[i][j]);   // free each string
        }
        free(records[i]);          // free each row's column array
    }
    free(records);                 // free the top-level array


    return 0;
}
