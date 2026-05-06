/*
 * ICS 2305 - Systems Programming
 * Name: Daniel Okinda
 * Reg No: SCT211-0272/2024
 *
 * Question 3:
 * Write a C program that lists subdirectories in alphabetical order
 * in a given directory. The user should be prompted to enter the path.
 *
 * On Linux there are no drive letters like C: so we prompt for a
 * directory path instead (e.g. /home or /etc).
 *
 * We use opendir() and readdir() to read directory entries,
 * stat() to check if an entry is a subdirectory,
 * and qsort() with strcmp() to sort the names alphabetically.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>     // opendir, readdir, closedir
#include <sys/stat.h>   // stat, S_ISDIR

#define MAX_DIRS 1000
#define MAX_PATH 512

int main() {
    char path[MAX_PATH];
    char fullpath[MAX_PATH];
    char *subdirs[MAX_DIRS];  // array of pointers to store subdirectory names
    int count = 0;
    int i, j;
    DIR *dir;
    struct dirent *entry;
    struct stat info;
    char *temp;

    printf("List Subdirectories in Alphabetical Order\n\n");
    printf("Enter directory path (e.g. /home): ");
    fgets(path, MAX_PATH, stdin);

    // remove trailing newline from fgets
    int len = strlen(path);
    if (len > 0 && path[len - 1] == '\n')
        path[len - 1] = '\0';

    // try to open the directory
    dir = opendir(path);
    if (dir == NULL) {
        printf("Error: Cannot open directory '%s'.\n", path);
        return 1;
    }

    // read each entry in the directory
    while ((entry = readdir(dir)) != NULL) {
        // skip the current directory "." and parent directory ".."
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        // build the full path so we can check if it is a directory
        // e.g. if path is "/home" and entry is "user", fullpath becomes "/home/user"
        snprintf(fullpath, MAX_PATH, "%s/%s", path, entry->d_name);

        // use stat() to get info about this entry
        if (stat(fullpath, &info) != 0)
            continue;  // skip if stat fails

        // check if this entry is a directory using S_ISDIR macro
        if (S_ISDIR(info.st_mode)) {
            if (count >= MAX_DIRS) {
                printf("Warning: too many subdirectories, showing first %d.\n", MAX_DIRS);
                break;
            }

            // allocate memory and store the directory name
            subdirs[count] = (char *)malloc((strlen(entry->d_name) + 1) * sizeof(char));
            if (subdirs[count] == NULL) {
                printf("Error: malloc failed.\n");
                break;
            }
            strcpy(subdirs[count], entry->d_name);
            count++;
        }
    }

    closedir(dir);

    if (count == 0) {
        printf("No subdirectories found in '%s'.\n", path);
        return 0;
    }

    // sort alphabetically using a simple bubble sort with strcmp
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (strcmp(subdirs[j], subdirs[j + 1]) > 0) {
                // swap the two pointers
                temp = subdirs[j];
                subdirs[j] = subdirs[j + 1];
                subdirs[j + 1] = temp;
            }
        }
    }

    // print the sorted subdirectories
    printf("\nSubdirectories in '%s' (alphabetical order):\n", path);
   for (i = 0; i < count; i++) {
        printf("  %d. %s\n", i + 1, subdirs[i]);
    }

    printf("Total subdirectories: %d\n", count);

    // free all allocated memory
    for (i = 0; i < count; i++) {
        free(subdirs[i]);
    }

    return 0;
}
