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
void clear_screen() { //clears the console screen
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int read_int() { //take input; remove leftover; return number
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);
    getchar(); 
    return n;
}
void pause_screen(){
    char ch;
    printf("\nPress Enter to go back");
    ch = getchar();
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
} //modules to load, change password etc is yet remaining to be written


//Juthi's code - Add Entry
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


//Sanjida's code - Search Entry, Edit Entry, Delete Entry

void search_entries() {
    struct Entry e;
    char word[100];

    int mode, no = 0, found = 0;

    FILE *fp = fopen(DIARY_FILE, "rb");

    if (fp == NULL) {
        printf("No diary entries found.\n");
        return;
    }

    printf("1. Search by date (e.g., 17-10-2026 or 10-2026)\n");
    printf("2. Search by keyword (in title or content)\n");
    printf("Enter your choice: ");

    mode = read_int();

    if (mode != 1 && mode != 2) {
        printf("Invalid choice!\n");
        fclose(fp);
        return;
    }

    printf("Enter your search term: ");
    read_line(word, sizeof(word));

    if (strlen(word) == 0) {
        printf("No search term entered.\n");
        fclose(fp);
        return;
    }

    while (fread(&e, sizeof(struct Entry), 1, fp) == 1) {
        no++;

        crypt_entry(&e);

        int match;

        if (mode == 1)
            match = (strstr(e.date, word) != NULL);
        else
            match = contains_ignore_case(e.title, word) ||
                    contains_ignore_case(e.content, word);

        if (match) {
            print_entry(no, &e);
            found++;
        }
    }

    fclose(fp);

    if (found == 0)
        printf("\nNo matching entries found.\n");
    else
        printf("\n%d matching entries found.\n", found);
}


void edit_entry() {
    int total = count_entries();
    int n, i = 0;

    struct Entry e;

    char newtitle[50], newcontent[500];

    FILE *in, *out;

    if (total == 0) {
        printf("No diary entries found.\n");
        return;
    }

    view_entries();

    printf("\nWhich entry do you want to edit (1-%d, 0 = cancel): ", total);

    n = read_int();

    if (n == 0) {
        printf("Operation cancelled.\n");
        return;
    }

    if (n < 1 || n > total) {
        printf("Invalid entry number!\n");
        return;
    }

    in = fopen(DIARY_FILE, "rb");
    out = fopen(TEMP_FILE, "wb");

    if (in == NULL || out == NULL) {
        printf("Unable to open the file!\n");

        if (in)
            fclose(in);

        if (out)
            fclose(out);

        return;
    }

    while (fread(&e, sizeof(struct Entry), 1, in) == 1) {
        i++;

        if (i == n) {


            crypt_entry(&e);

            printf("\nEnter new title (press Enter to keep the old one)\n[%s]: ",
                   e.title);

            read_line(newtitle, sizeof(newtitle));

            printf("Enter new content (press Enter to keep the old one)\n[%s]: ",
                   e.content);

            read_line(newcontent, sizeof(newcontent));

            struct Entry ne;

            memset(&ne, 0, sizeof(ne));

            strcpy(ne.date, e.date);

            strcpy(ne.title,
                   strlen(newtitle) ? newtitle : e.title);

            strcpy(ne.content,
                   strlen(newcontent) ? newcontent : e.content);

            crypt_entry(&ne);

            e = ne;
        }

        fwrite(&e, sizeof(struct Entry), 1, out);
    }

    fclose(in);
    fclose(out);

    remove(DIARY_FILE);
    rename(TEMP_FILE, DIARY_FILE);

    printf("\nEntry updated successfully!\n");
}

void delete_entry() {
    int total = count_entries();
    int n, i = 0;
    char ans[10];
    struct Entry e;
    FILE *in, *out;

    if (total == 0) {
        printf("No diary entries found.\n");
        return;
    }

    view_entries();

    printf("\nWhich entry do you want to delete (1-%d, 0 = cancel): ",
           total);
    n = read_int();

    if (n == 0) {
        printf("Operation cancelled.\n");
        return;
    }

    if (n < 1 || n > total) {
        printf("Invalid number!\n");
        return;
    }

    printf("Are you sure you want to delete entry #%d? (y/n): ", n);
    read_line(ans, sizeof(ans));

    if (ans[0] != 'y' && ans[0] != 'Y') {
        printf("Entry was not deleted.\n");
        return;
    }
  in = fopen(DIARY_FILE, "rb");
    out = fopen(TEMP_FILE, "wb");

    if (in == NULL || out == NULL) {
        printf("Unable to open the file!\n");

        if (in)
            fclose(in);

        if (out)
            fclose(out);

        return;
    }

    while (fread(&e, sizeof(struct Entry), 1, in) == 1) {
        i++;

    
        if (i != n) {
            fwrite(&e, sizeof(struct Entry), 1, out);
        }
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
