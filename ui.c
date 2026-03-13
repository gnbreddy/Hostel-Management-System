#include "hostel.h"

// OS independent screen clear
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void printHeader() {
    printf("\n");
    printf("\t\t====================================================\n");
    printf("\t\t    VIT-AP HOSTEL MANAGEMENT SYSTEM (2025-26)       \n");
    printf("\t\t====================================================\n");
}

// Safely reads an integer, avoiding infinite loops on char input
int getSafeInt() {
    int value;
    if (scanf("%d", &value) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        return -1; // invalid
    }
    getchar(); // consume newline
    return value;
}

void displayFeeMatrix() {
    clearScreen();
    printHeader();
    printf("\n\t\t--- HOSTEL BOOKING FOR INDIAN CATEGORY AY 2025-26 ---\n\n");
    
    printf("%-5s | %-20s | %-12s | %-12s | %-12s\n", "ID", "Bed/Room Type", "Veg (INR)", "Non-Veg(INR)", "Special(INR)");
    printf("----------------------------------------------------------------------\n");
    
    for(int i = 0; i < NUM_ROOM_TYPES; i++) {
        printf("%-5d | %-20s | %-12.0f | %-12.0f | %-12.0f\n", 
            i+1, 
            room_matrix[i].type_name, 
            room_matrix[i].veg_fee, 
            room_matrix[i].non_veg_fee, 
            room_matrix[i].special_fee);
    }
    
    printf("\n\t\tPress Enter to return to main menu...");
    getchar();
}
