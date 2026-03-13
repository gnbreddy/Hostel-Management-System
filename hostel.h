#ifndef HOSTEL_H
#define HOSTEL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students_vitap.dat"
#define NUM_ROOM_TYPES 22

// Structure for Room Category & Pricing
typedef struct {
    char type_name[50];
    float veg_fee;
    float non_veg_fee;
    float special_fee;
} RoomCategory;

// Structure for Student Data
typedef struct {
    char id[20];   // Changed from int to char array to support IDs like "22mic123"
    char name[100];
    char contact[20];
    
    int room_type_index;  // Index in the global RoomCategory array
    int mess_type;        // 1=Veg, 2=Non-Veg, 3=Special
    
    int room_number;
    
    float total_fee;
    float pending_dues;
} Student;

// Global array holding the exact VIT-AP 2025-26 fee structure
// Defined in data.c
extern RoomCategory room_matrix[NUM_ROOM_TYPES];

// Function Prototypes for UI Components
void clearScreen();
void printHeader();
int getSafeInt();
void displayFeeMatrix();

// Function Prototypes for Student Components
void addStudent();
void viewAllStudents();
void payDues();
void searchStudent();
void updateStudent();

#endif // HOSTEL_H
