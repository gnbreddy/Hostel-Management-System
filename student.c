#include "hostel.h"

void addStudent() {
    FILE *fp;
    Student s;
    int r_choice, m_choice;
    
    clearScreen();
    printHeader();
    printf("\n\t\t--- Add New Student ---\n");

    fp = fopen(STUDENT_FILE, "ab");
    if(fp == NULL) {
        printf("\t\tError: Cannot open file.\n");
        return;
    }

    printf("\n\t\tEnter Student ID: ");
    fgets(s.id, sizeof(s.id), stdin);
    s.id[strcspn(s.id, "\n")] = 0; // Remove newline

    printf("\t\tEnter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("\t\tEnter Contact Number: ");
    fgets(s.contact, sizeof(s.contact), stdin);
    s.contact[strcspn(s.contact, "\n")] = 0;

    // Check if ID is empty, if so, abort to prevent silent bad writes
    if (strlen(s.id) == 0 || strlen(s.name) == 0) {
        printf("\t\tInput cannot be empty! Aborting...\n");
        fclose(fp);
        printf("\t\tPress Enter to return...");
        int c; while ((c = getchar()) != '\n' && c != EOF) { }
        return;
    }

    printf("\n\t\t--- Select Room Category ---\n");
    printf("\t\t(Enter 1 to %d, check Fee Structure from Main Menu for IDs)\n", NUM_ROOM_TYPES);
    printf("\t\tRoom Type ID: ");
    r_choice = getSafeInt();
    
    if(r_choice < 1 || r_choice > NUM_ROOM_TYPES) {
        printf("\t\tInvalid Room Type! Aborting...\n");
        fclose(fp);
        printf("\t\tPress Enter to return...");
        getchar(); return;
    }
    s.room_type_index = r_choice - 1;

    printf("\n\t\t--- Select Mess Type ---\n");
    printf("\t\t1. Veg\n\t\t2. Non-Veg\n\t\t3. Special\n");
    printf("\t\tMess Choice (1/2/3): ");
    m_choice = getSafeInt();
    
    if(m_choice < 1 || m_choice > 3) {
        printf("\t\tInvalid Mess Type! Aborting...\n");
        fclose(fp);
        printf("\t\tPress Enter to return...");
        getchar(); return;
    }
    s.mess_type = m_choice;

    // Calculate Total Fee based on matrix
    if (m_choice == 1) s.total_fee = room_matrix[s.room_type_index].veg_fee;
    else if (m_choice == 2) s.total_fee = room_matrix[s.room_type_index].non_veg_fee;
    else if (m_choice == 3) s.total_fee = room_matrix[s.room_type_index].special_fee;

    s.pending_dues = s.total_fee; // Initially, entire amount is pending
    
    // Generate dummy room based on length of ID (something simple for now)
    s.room_number = 1000 + strlen(s.id);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    printf("\n\t\t>>> Success: Student Added! <<<\n");
    printf("\t\tAllocated Room : %s (Room #%d)\n", room_matrix[s.room_type_index].type_name, s.room_number);
    printf("\t\tTotal Fee      : INR %.2f\n", s.total_fee);
    printf("\t\tPending Dues   : INR %.2f\n", s.pending_dues);
    
    printf("\n\t\tPress Enter to return to main menu...");
    int c; while ((c = getchar()) != '\n' && c != EOF) { }
}

void searchStudent() {
    FILE *fp;
    Student s;
    char searchId[20];
    int found = 0;

    clearScreen();
    printHeader();
    printf("\n\t\t--- Search Student ---\n");

    fp = fopen(STUDENT_FILE, "rb");
    if(fp == NULL) {
        printf("\n\t\tNo records found!\n");
        printf("\n\t\tPress Enter to return...");
        int c; while ((c = getchar()) != '\n' && c != EOF) { }
        return;
    }

    printf("\n\t\tEnter Student ID to search: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = 0;

    while(fread(&s, sizeof(Student), 1, fp) == 1) {
        if(strcmp(s.id, searchId) == 0) {
            char mess_str[20];
            if(s.mess_type == 1) strcpy(mess_str, "Veg");
            else if(s.mess_type == 2) strcpy(mess_str, "Non-Veg");
            else strcpy(mess_str, "Special");

            printf("\n\t\tRecord Found!\n");
            printf("\t\t-------------------------------------\n");
            printf("\t\tID             : %s\n", s.id);
            printf("\t\tName           : %s\n", s.name);
            printf("\t\tContact        : %s\n", s.contact);
            printf("\t\tRoom Category  : %s\n", room_matrix[s.room_type_index].type_name);
            printf("\t\tMess Type      : %s\n", mess_str);
            printf("\t\tAllocated Room : %d\n", s.room_number);
            printf("\t\tYearly Fee     : INR %.2f\n", s.total_fee);
            printf("\t\tPending Dues   : INR %.2f\n", s.pending_dues);
            printf("\t\t-------------------------------------\n");
            found = 1;
            break;
        }
    }
    fclose(fp);

    if(!found) printf("\n\t\tStudent with ID %s not found.\n", searchId);

    printf("\n\t\tPress Enter to return to main menu...");
    int c; while ((c = getchar()) != '\n' && c != EOF) { }
}

void updateStudent() {
    FILE *fp, *tempFp;
    Student s;
    char searchId[20];
    int found = 0;

    clearScreen();
    printHeader();
    printf("\n\t\t--- Update Student Contact ---\n");

    fp = fopen(STUDENT_FILE, "rb");
    if(fp == NULL) {
        printf("\n\t\tNo records found!\n");
        printf("\n\t\tPress Enter to return...");
        int c; while ((c = getchar()) != '\n' && c != EOF) { }
        return;
    }

    tempFp = fopen("temp.dat", "wb");
    if(tempFp == NULL) {
        printf("\n\t\tSystem Error: Cannot create temp file.\n");
        fclose(fp);
        return;
    }

    printf("\n\t\tEnter Student ID to update: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = 0;

    while(fread(&s, sizeof(Student), 1, fp) == 1) {
        if(strcmp(s.id, searchId) == 0) {
            found = 1;
            printf("\n\t\tStudent Found: %s\n", s.name);
            printf("\t\tCurrent Contact: %s\n\n", s.contact);
            
            printf("\t\tEnter New Contact (or press Enter to keep same): ");
            char newContact[20];
            fgets(newContact, sizeof(newContact), stdin);
            newContact[strcspn(newContact, "\n")] = 0;
            
            if (strlen(newContact) > 0) {
                strcpy(s.contact, newContact);
                printf("\n\t\t> Contact info updated successfully!\n");
            } else {
                printf("\n\t\t> No changes made.\n");
            }
        }
        fwrite(&s, sizeof(Student), 1, tempFp);
    }

    fclose(fp);
    fclose(tempFp);

    if(found) {
        remove(STUDENT_FILE);
        rename("temp.dat", STUDENT_FILE);
    } else {
        remove("temp.dat");
        printf("\n\t\tStudent with ID %s not found.\n", searchId);
    }

    printf("\n\t\tPress Enter to return to main menu...");
    int c; while ((c = getchar()) != '\n' && c != EOF) { }
}

void viewAllStudents() {
    FILE *fp;
    Student s;
    int count = 0;

    clearScreen();
    printHeader();
    printf("\n\t\t--- All Resident Students ---\n\n");

    fp = fopen(STUDENT_FILE, "rb");
    if(fp == NULL) {
        printf("\t\tNo records found! (File does not exist yet)\n");
    } else {
        printf("%-12s | %-20s | %-16s | %-15s | %-10s | %-12s\n", 
               "ID", "Name", "Room Category", "Mess Type", "Room #", "Dues(INR)");
        printf("----------------------------------------------------------------------------------------------\n");
        
        while(fread(&s, sizeof(Student), 1, fp) == 1) {
            char mess_str[20];
            if(s.mess_type == 1) strcpy(mess_str, "Veg");
            else if(s.mess_type == 2) strcpy(mess_str, "Non-Veg");
            else strcpy(mess_str, "Special");

            printf("%-12s | %-20s | %-16s | %-15s | %-10d | %-12.0f\n", 
                   s.id, s.name, room_matrix[s.room_type_index].type_name, mess_str, s.room_number, s.pending_dues);
            count++;
        }
        fclose(fp);
        
        if (count == 0) printf("\n\t\tNo records available.\n");
        else {
            printf("----------------------------------------------------------------------------------------------\n");
            printf("Total Students: %d\n", count);
        }
    }

    printf("\n\t\tPress Enter to return to main menu...");
    // Clear buffer in case rapid enter presses occurred
    int c; while ((c = getchar()) != '\n' && c != EOF) { } 
}

void payDues() {
    FILE *fp, *tempFp;
    Student s;
    char searchId[20];
    int found = 0;
    float payment;

    clearScreen();
    printHeader();
    printf("\n\t\t--- Pay Hostel Dues ---\n");

    fp = fopen(STUDENT_FILE, "rb");
    if(fp == NULL) {
        printf("\n\t\tNo records found!\n");
        printf("\n\t\tPress Enter to return...");
        getchar();
        return;
    }

    tempFp = fopen("temp.dat", "wb");
    if(tempFp == NULL) {
        printf("\n\t\tSystem Error: Cannot create temp file.\n");
        fclose(fp);
        return;
    }

    printf("\n\t\tEnter Student ID: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = 0;

    while(fread(&s, sizeof(Student), 1, fp) == 1) {
        if(strcmp(s.id, searchId) == 0) {
            found = 1;
            printf("\n\t\tStudent Found: %s\n", s.name);
            printf("\t\tTotal Yearly Fee: INR %.2f\n", s.total_fee);
            printf("\t\tCurrent Pending Dues: INR %.2f\n", s.pending_dues);
            
            if(s.pending_dues <= 0) {
                printf("\t\tNo pending dues for this student!\n");
            } else {
                printf("\n\t\tEnter Payment Amount (INR): ");
                if (scanf("%f", &payment) == 1) {
                    // Consume newline left behind by scanf so the next pressing enter works
                    int c; while ((c = getchar()) != '\n' && c != EOF) { }
                    
                    if(payment > s.pending_dues) {
                        printf("\t\tPayment exceeds pending amount! Refused.\n");
                    } else if(payment <= 0) { // Should not allow 0 or negative
                        printf("\t\tInvalid amount!\n");
                    } else {
                        s.pending_dues -= payment;
                        printf("\t\tPayment successful! Remaining dues: INR %.2f\n", s.pending_dues);
                    }
                } else {
                    int c; while ((c = getchar()) != '\n' && c != EOF) { }
                    printf("\t\tInvalid input format.\n");
                }
            }
        }
        fwrite(&s, sizeof(Student), 1, tempFp);
    }

    fclose(fp);
    fclose(tempFp);

    if(found) {
        remove(STUDENT_FILE);
        rename("temp.dat", STUDENT_FILE);
    } else {
        remove("temp.dat");
        printf("\n\t\tStudent with ID %s not found.\n", searchId);
    }

    printf("\n\t\tPress Enter to return to main menu...");
    getchar();
}
