/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 4:
 * Create a text file "foo.txt", then write a C program that searches
 * for the file named "foo.txt", reads its content and displays it.
 *
 * This program first creates foo.txt and writes some sample text into it,
 * then searches for it using access(), opens it with fopen(),
 * reads line by line with fgets(), and prints everything to the screen.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // access()

int main() {
    FILE *fp;
    char line[256];  // buffer to read one line at a time
    char *filename = "foo.txt";

    // STEP 1: Create the file and write some content into it
    printf("Creating '%s' and writing content...\n\n", filename);

    fp = fopen(filename, "w");  // open for writing, creates file if it doesn't exist
    if (fp == NULL) {
        printf("Error: Could not create '%s'.\n", filename);
        return 1;
    }

    // write some sample content using fprintf
    fprintf(fp, "Hello, this is Dr. Jesse's notes.\n");
    fprintf(fp, "Patient 1: John - Malaria\n");
    fprintf(fp, "Patient 2: Jane - Flu\n");
    fprintf(fp, "Patient 3: Alex - Fracture\n");
    fprintf(fp, "End of records.\n");

    fclose(fp);  // close the file after writing
    printf("File created successfully.\n\n");

    // STEP 2: Search for the file using access()
    // access() checks if a file exists and if we have permission to read it
    // F_OK checks for existence, R_OK checks for read permission
    printf("Searching for '%s'...\n", filename);

    if (access(filename, F_OK) != 0) {
        printf("Error: File '%s' not found.\n", filename);
        return 1;
    }

    if (access(filename, R_OK) != 0) {
        printf("Error: No read permission for '%s'.\n", filename);
        return 1;
    }

    printf("File found!\n\n");

    // STEP 3: Open the file for reading and display its contents
    fp = fopen(filename, "r");  // open for reading
    if (fp == NULL) {
        printf("Error: Could not open '%s' for reading.\n", filename);
        return 1;
    }

    printf("--- Contents of %s ---\n", filename);

    // read and print line by line using fgets
    // fgets returns NULL when it reaches the end of the file
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);  // line already has a newline from the file
    }

    printf("--- End of file ---\n");

    fclose(fp);  // close the file when done

    return 0;
}
