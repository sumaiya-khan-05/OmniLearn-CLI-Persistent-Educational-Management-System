-------------------------------------------------------
OmniLearn-CLI: Persistent Educational Management System
-------------------------------------------------------


A high-efficiency C++ platform for faculty-student data synchronization.

----------------------
1. System Architecture
----------------------

Dual-Node Interface: Separate modules for

Teacher: Content creation

Student: Content consumption

Role-Based Access:

Hardcoded credential mapping for faculty

Registration-number validation for students (batch 2024)

Subject Segregation: Dedicated tracks for:

Chemistry

Materials

Health

Communications

Computer Science

-----------------
2. Core Features
----------------

Notes Engine: Digitize lectures for instant student access

Active-Recall Flashcards: Implemented as 2D string arrays for interactive Q&A

Automated Quiz Module:

Real-time string-matching logic

Calculates student performance scores

Resource Mapping: Connects to external PDF assets for extended learning

-------------------------------
3. Data Handling & Persistence
------------------------------

Flat-File Storage:

Uses <fstream> to sync program memory with .txt databases

Ensures data persists across sessions

Automated Synchronization:

loadTeacherData() and saveTeacherData() handle memory-disk handshake

Subject-Specific Indexing: Dynamically generates and reads files based on active subject node (e.g., chemistry_notes.txt)

----------------------------
4. Technical Specifications
----------------------------

UI/UX: ANSI Escape Sequences for color-coded terminal experience

Complexity: Linear O(n) search for credential verification and data retrieval

Programming Paradigm: Procedural C++ using structs and multi-dimensional arrays

------------------
5. Software Stack
------------------

Language: C++

Persistence: Local File I/O

Libraries: <iostream>, <fstream>, <string>, <ctime>

Tools: VS Code, Visual Studio, MinGW
