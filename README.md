# Hostel Management System (C Console Application)

This is a complete, standalone Console Application written purely in the C programming language to manage hostel records.

## Features
- **Add New Student**: Register a new student with their details (ID, Name, Contact, Room Number, Pending Dues).
- **View All Students**: Display a tabular list of all students currently residing in the hostel.
- **Search for a Student**: Quickly find a student's complete details using their Student ID.
- **Update Student Details**: Modify an existing student's record (e.g., if they change rooms or pay their dues).
- **Remove a Student**: Delete a student's record when they leave the hostel.

## Technical Details
This application uses **Binary File I/O** (`fread`, `fwrite`) to persistently store data in a file named `hostel_records.dat`. 
Since it does not rely on text parsing, data retrieval and storage are extremely fast and efficient, allowing the application to scale to thousands of records seamlessly.

## How to Compile and Run (Windows)

You need a C compiler (like GCC from MinGW) installed on your system.

1. Open your terminal (Command Prompt or PowerShell).
2. Navigate to the folder containing `main.c`.
3. Compile the code using the following command:
   ```bash
   gcc main.c ui.c data.c student.c -o HostelManager.exe
   ```
4. Run the compiled executable:
   ```bash
   .\HostelManager.exe
   ```

## How to Compile and Run (Linux / macOS)

1. Open your terminal.
2. Compile the code:
   ```bash
   gcc main.c ui.c data.c student.c -o HostelManager
   ```
3. Run the executed file:
   ```bash
   ./HostelManager
   ```
