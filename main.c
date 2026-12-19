//This contains all the code of the project
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define KEY 5                    
#define DIARY_FILE "diary.dat"   
#define TEMP_FILE  "temp.dat"   
#define PASS_FILE  "pass.dat"    
#define MAX_TRIES  3
#define PASS_LEN   30

struct Entry {
    char date[20];
    char title[50];
    char content[500];
};

//Jannati's code
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        exit(0);
    }

    if (strchr(buf, '\n') == NULL) {

              int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    } else {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

int read_int() {
    char buf[20];
    read_line(buf, sizeof(buf));
    return atoi(buf);
}

void pause_screen() {
    char buf[10];
    printf("\nPress Enter to go back...");
    read_line(buf, sizeof(buf));
}

void encrypt_decrypt(char *text) {
    int len = strlen(text);

    for (int i = 0; i < len; i++) {
        text[i] = text[i] ^ KEY;
    }
}


void crypt_entry(struct Entry *e) {
    encrypt_decrypt(e->title);
    encrypt_decrypt(e->content);
}

int contains_ignore_case(const char *text, const char *word) {
    char t[600], w[600];
    int i;

    for (i = 0; text[i] && i < 599; i++)
        t[i] = tolower((unsigned char)text[i]);

    t[i] = '\0';

    for (i = 0; word[i] && i < 599; i++)
        w[i] = tolower((unsigned char)word[i]);

    w[i] = '\0';

    return strstr(t, w) != NULL;
}

int count_entries() {
    FILE *fp = fopen(DIARY_FILE, "rb");
    struct Entry e;
    int count = 0;

    if (fp == NULL)
        return 0;

    while (fread(&e, sizeof(struct Entry), 1, fp) == 1)
        count++;

    fclose(fp);
    return count;
}

void print_entry(int no, struct Entry *e) {
    printf("\n----------------------------------------\n");
    printf("#%d  |  %s\n", no, e->date);
    printf("Title  : %s\n", e->title);
    printf("Content: %s\n", e->content);
}



//Zara's code - LOGIN
void save_password(const char *pass) {  //password is declared as a constant
    char buf[PASS_LEN];   //buff is a buffer to store the password temporarily
    FILE *fp;  //file pointer
    memset(buf, 0, sizeof(buf));  //setting buffer to all zeros
    strncpy(buf, pass, PASS_LEN - 1);
    encrypt_decrypt(buf);  //encryption and decryption together as XOR encryption is used
    fp = fopen(PASS_FILE, "wb");
    if (fp == NULL) {  //points to null
        printf("Password file could not be written!\n");
        return;
    }
    fwrite(buf, sizeof(buf), 1, fp);
    fclose(fp);
} 

/* Loads and decrypts the saved password.
   Returns 1 if successful, or 0 if the password cannot be loaded. */

int load_password(char *out) {
    FILE *fp = fopen(PASS_FILE, "rb");

    if (fp == NULL)
        return 0;

    memset(out, 0, PASS_LEN);

    if (fread(out, PASS_LEN, 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    fclose(fp);

    out[PASS_LEN - 1] = '\0';

    encrypt_decrypt(out);

    return 1;
}

/* Returns 1 if login is successful, or 0 otherwise. */

int login() {
    char saved[PASS_LEN], input[PASS_LEN], again[PASS_LEN];

    if (!load_password(saved)) {

        /* First-time setup: create a new password. */

        printf("=== First-Time Setup ===\n");

        while (1) {
            printf("Set a new password (at least 4 characters): ");
            read_line(input, sizeof(input));

            if (strlen(input) < 4) {
                printf("Password is too short!\n");
                continue;
            }

            printf("Enter the password again: ");
            read_line(again, sizeof(again));

            if (strcmp(input, again) != 0) {
                printf("Passwords do not match. Please try again.\n");
                continue;
            }

            break;
        }

        save_password(input);

        printf("Password set successfully!\n");

        return 1;
    }

    for (int tries = 1; tries <= MAX_TRIES; tries++) {
        printf("Enter password: ");
        read_line(input, sizeof(input));

        if (strcmp(input, saved) == 0) {
            printf("Login successful!\n");
            return 1;
        }

        printf("Incorrect password! (%d/%d)\n", tries, MAX_TRIES);
    }

    return 0;
}

/* Allows the user to change the existing password. */

void change_password() {
    char saved[PASS_LEN], old[PASS_LEN], p1[PASS_LEN], p2[PASS_LEN];

    if (!load_password(saved)) {
        printf("Password file not found.\n");
        return;
    }

    printf("Enter old password: ");
    read_line(old, sizeof(old));

    if (strcmp(old, saved) != 0) {
        printf("Incorrect password!\n");
        return;
    }

    printf("Enter new password (at least 4 characters): ");
    read_line(p1, sizeof(p1));

    if (strlen(p1) < 4) {
        printf("Password is too short!\n");
        return;
    }

    printf("Confirm new password: ");
    read_line(p2, sizeof(p2));

    if (strcmp(p1, p2) != 0) {
        printf("Passwords do not match.\n");
        return;
    }

    save_password(p1);

    printf("Password changed successfully!\n");
}



//Juthi's code - Add Entry,View Entry
/* ---------- Add ---------- */
void add_entry() {
    struct Entry e;
    FILE *fp;

    memset(&e, 0, sizeof(e));   /* so that no garbage data goes into the file */

    time_t t = time(NULL);
    struct tm *info = localtime(&t);
    strftime(e.date, sizeof(e.date), "%d-%m-%Y", info);

    printf("Title: ");
    read_line(e.title, sizeof(e.title));
    if (strlen(e.title) == 0) {
        printf("Title cannot be empty.\n");
        return;
    }
    printf("Content: ");
    read_line(e.content, sizeof(e.content));

    crypt_entry(&e);   /* encrypt before saving */

    fp = fopen(DIARY_FILE, "ab");
    if (fp == NULL) {
        printf("Could not open the file!\n");
        return;
    }
    fwrite(&e, sizeof(struct Entry), 1, fp);
    fclose(fp);

    printf("Entry saved (%s)\n", e.date);
}


/* ---------- View ---------- */
void view_entries() {
    struct Entry e;
    int count = 0;
    FILE *fp = fopen(DIARY_FILE, "rb");

    if (fp == NULL) {
        printf("No entries found.\n");
        return;
    }
    while (fread(&e, sizeof(struct Entry), 1, fp) == 1) {
        crypt_entry(&e);   /* decrypt */
        count++;
        print_entry(count, &e);
    }
    fclose(fp);

    if (count == 0) printf("No entries found.\n");
    else printf("\nTotal entries: %d\n", count);
}

// Sanjida's code - Search Entry, Edit Entry, Delete Entry
//Search Entry
void search_entries() {
    struct Entry e;
    char word[100];
    int mode, no = 0, found = 0;

    FILE *fp = fopen(DIARY_FILE, "rb");

    if (fp == NULL) {
        printf("No diary entries found.\n");
        return;
    }

    printf("1. Search by date\n");
    printf("2. Search by keyword\n");
    printf("Enter your choice: ");
    mode = read_int();

    if (mode != 1 && mode != 2) {
        printf("Invalid choice!\n");
        fclose(fp);
        return;
    }

    printf("Enter search term: ");
    read_line(word, sizeof(word));

    if (strlen(word) == 0) {
        printf("No search term entered.\n");
        fclose(fp);
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1) {
        no++;
        crypt_entry(&e);

        if ((mode == 1 && strstr(e.date, word)) ||
            (mode == 2 && (contains_ignore_case(e.title, word) ||
                           contains_ignore_case(e.content, word)))) {
            print_entry(no, &e);
            found++;
        }
    }

    fclose(fp);

    if (found == 0)
        printf("No matching entries found.\n");
    else
        printf("%d matching entries found.\n", found);
}

//Edit Entry
void edit_entry() {
    struct Entry e;
    char title[50], content[500];
    int total = count_entries(), n, i = 0;

    FILE *in, *out;

    if (total == 0) {
        printf("No diary entries found.\n");
        return;
    }

    view_entries();

    printf("Enter entry number to edit (0 = cancel): ");
    n = read_int();

    if (n == 0)
        return;

    if (n < 1 || n > total) {
        printf("Invalid entry number!\n");
        return;
    }

    in = fopen(DIARY_FILE, "rb");
    out = fopen(TEMP_FILE, "wb");

    if (in == NULL || out == NULL) {
        printf("Unable to open file!\n");
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    while (fread(&e, sizeof(e), 1, in) == 1) {
        i++;

        if (i == n) {
            crypt_entry(&e);

            printf("New title [%s]: ", e.title);
            read_line(title, sizeof(title));

            printf("New content [%s]: ", e.content);
            read_line(content, sizeof(content));

            if (strlen(title) > 0)
                strcpy(e.title, title);

            if (strlen(content) > 0)
                strcpy(e.content, content);

            crypt_entry(&e);
        }

        fwrite(&e, sizeof(e), 1, out);
    }

    fclose(in);
    fclose(out);

    remove(DIARY_FILE);
    rename(TEMP_FILE, DIARY_FILE);

    printf("Entry updated successfully!\n");
}

//Delete Entry
void delete_entry() {
    struct Entry e;
    char ans[10];
    int total = count_entries(), n, i = 0;

    FILE *in, *out;

    if (total == 0) {
        printf("No diary entries found.\n");
        return;
    }

    view_entries();

    printf("Enter entry number to delete (0 = cancel): ");
    n = read_int();

    if (n == 0)
        return;

    if (n < 1 || n > total) {
        printf("Invalid entry number!\n");
        return;
    }

    printf("Are you sure? (y/n): ");
    read_line(ans, sizeof(ans));

    if (ans[0] != 'y' && ans[0] != 'Y') {
        printf("Entry was not deleted.\n");
        return;
    }

    in = fopen(DIARY_FILE, "rb");
    out = fopen(TEMP_FILE, "wb");

    if (in == NULL || out == NULL) {
        printf("Unable to open file!\n");
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    while (fread(&e, sizeof(e), 1, in) == 1) {
        i++;

        if (i != n)
            fwrite(&e, sizeof(e), 1, out);
    }

    fclose(in);
    fclose(out);

    remove(DIARY_FILE);
    rename(TEMP_FILE, DIARY_FILE);

    printf("Entry deleted successfully!\n");
}



//Elma's code - main()
int main() {
    int choice;

    if (!login()) {
        printf("\nThe password has been entered incorrectly too many times. Program closed.\n");
        return 1;
    }
    pause_screen();

    while (1) {
        clear_screen();
        printf("=========== MY DIARY ===========\n");
        printf("1. Add Entry\n");
        printf("2. View All Entries\n");
        printf("3. Search Entry\n");
        printf("4. Edit Entry\n");
        printf("5. Delete Entry\n");
        printf("6. Change Password\n");
        printf("0. Exit\n");
        printf("================================\n");
        printf("Choice: ");
        choice = read_int();
        printf("\n");

        switch (choice) {
            case 1: add_entry();       break;
            case 2: view_entries();    break;
            case 3: search_entries();  break;
            case 4: edit_entry();      break;
            case 5: delete_entry();    break;
            case 6: change_password(); break;
            case 0:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
        pause_screen();
    }
}
