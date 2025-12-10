# cpp-database-management-system
Custom C++ DBMS with CRUD operations, file I/O, exception handling, and system integration.

This repository contains a custom console-based Database Management System (DBMS) built in C++. The system supports full CRUD operations, file persistence, input validation, error handling, and internal automated testing. It was developed collaboratively using modular design principles and clear role distribution.
The goal of the project was to implement a lightweight DBMS from scratch without external libraries, demonstrating core programming concepts including data structures, dynamic collections, algorithmic manipulation, and file I/O.
________________________________________
Key Features
Custom Data Model
Records are represented using a structured, extensible model containing:
•	Unique ID
•	Name
•	Email
•	One or more phone numbers
The internal data store uses an unordered_map<int, Record> for efficient lookup and modification.
(Implementation Source) 
________________________________________
Full CRUD Functionality
The system implements:
•	Create — Add a new record with validation
•	Read — Display all records
•	Update — Modify existing data fields
•	Delete — Remove records safely
CRUD logic was implemented across multiple roles, with primary creation and reading logic written by Marc-Anthony Jones.
(CRUD Documentation) 
________________________________________
Persistent Storage
All records are saved to and loaded from a CSV file (database.csv) on start-up and exit.
Features include:
•	Custom serialization
•	Dynamic file reconstruction
•	Error-checked read/write routines
(File I/O Source) 
________________________________________
Validation & Error Handling
The system includes:
•	Input validation
•	Safe integer parsing
•	Structured error messages
•	Defensive checks for file operations
Quality assurance and error handling were supported by the QA lead.
________________________________________
Menu-Driven User Interface
The user interacts with a clean console menu:
1. Create Record
2. View Records
3. Update Record
4. Delete Record
5. Run Tests
6. Exit
Includes internal automated tests validating CRUD logic and file persistence.
(UI Source) 
________________________________________
Project Architecture
cpp-database-management-system/
│
├── cppDatabaseProject.cpp        # Full project source code
├── database.csv                  # Persistent data storage
│
├── Documentation/                # Project documentation and requirements
│   ├── Role Distribution.docx    # Team roles and assignments
│   ├── CRUD Documentation.docx   # CRUD logic summary
│   ├── Requirements.docx         # Official project specification
│   └── Peer Evaluation.docx
│
└── Executable/
    ├── cppDatabaseProject.exe    # Windows executable
    └── cppDatabaseProject.obj
________________________________________
Team Roles (Professional Summary)
Lead Developer — Marc-Anthony Jones
•	Designed the system structure and data model
•	Implemented Create and Read operations
•	Integrated team modules into a unified program
•	Authored CRUD documentation and assisted with logic verification
(Role Source) 
Data Structure & Validation
Designed the underlying record structure and contributed to validation logic.
CRUD Specialist (Update/Delete)
Implemented update and delete workflows, ensuring consistent state management.
File I/O Lead
Built the CSV persistence layer, including loading, saving, and serialization logic.
UI & Testing Lead
Developed the menu interface and internal automated test suite.
Error Handling & QA
Reinforced validation logic and tested for edge cases.
________________________________________
Compilation Instructions
Windows (MSVC)
cl /EHsc cppDatabaseProject.cpp
cppDatabaseProject.exe
(Build reference) 
Linux / macOS (G++)
g++ -std=c++17 cppDatabaseProject.cpp -o dbms
./dbms
________________________________________
Conclusion
This project demonstrates a complete implementation of a small-scale DBMS, incorporating:
•	Modular code organization
•	Strong separation of concerns
•	Data persistence
•	Error handling
•	Full CRUD lifecycle
•	Collaborative software development practices
The result is a functional and extensible system that showcases practical C++ programming, data management logic, and team-based engineering execution.

