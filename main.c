#include "hostel.h"

int main() {
    int choice;
    
    while(1) {
        clearScreen();
        printHeader();
        printf("\n");
        printf("\t\t1. View Fee Structure (VIT-AP)\n");
        printf("\t\t2. Add New Student (Auto-calculate Fee)\n");
        printf("\t\t3. View All Students\n");
        printf("\t\t4. Search for a Student\n");
        printf("\t\t5. Update Student Details\n");
        printf("\t\t6. Pay Dues\n");
        printf("\t\t7. Exit Program\n");
        printf("\t\t-------------------------------------\n");
        printf("\t\tEnter your choice (1-7): ");
        
        choice = getSafeInt();

        switch(choice) {
            case 1: displayFeeMatrix(); break;
            case 2: addStudent(); break;
            case 3: viewAllStudents(); break;
            case 4: searchStudent(); break;
            case 5: updateStudent(); break;
            case 6: payDues(); break;
            case 7: 
                printf("\n\t\tExiting Hostel Management System. Goodbye!\n\n");
                exit(0);
            default:
                printf("\n\t\tInvalid choice! Press Enter to try again.");
                getchar();
        }
    }
    return 0;
}
