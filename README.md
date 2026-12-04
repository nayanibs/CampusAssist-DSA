# CampusAssist - Campus Management System

**CampusAssist** is a menu-driven C application developed as a Data Structures group project by a 6-member team. It unifies **Student Information Management**, **Library Catalog & Borrowing**, **Book Reservations**, and **Maintenance Complaint Processing** into a single consistent system with persistent file storage and a built-in performance benchmark.

---

## Features

1. **Student Information Management**
   - Register, update, remove, and look up students by unique Student ID.
   - Display student records sorted by **Name**, **Department**, or **CGPA**.
2. **Library Catalog & Borrowing**
   - Add, update, remove, and search books by ID or Title keyword.
   - Issue and return books while preventing negative available copy counts.
   - Track active borrowings linked to registered students.
3. **Book Reservation & Waiting List**
   - Queue students in a strict FIFO waiting list when all copies of a book are issued.
   - Automatically offer and issue returned copies to the next eligible student in the queue.
   - View waiting lists per book or across the library, and cancel reservations.
4. **Complaint Registration & Processing**
   - Submit facility complaints (`Classroom`, `Electrical`, `Water`, `Lab`, `Library`) with priority levels (`Critical`, `High`, `Medium`, `Low`).
   - Process complaints strictly by highest priority, using FIFO submission order as a fair tie-breaker.
   - Update complaint status (`Pending`, `In Progress`, `Resolved`) and let students track their own complaints.
5. **Reports, Persistence & Benchmarking**
   - Generate campus-wide summary reports and sorted reports across all modules.
   - Automatically load records on startup and save all records to `.txt` files on exit.
   - Run a comparative performance benchmark ($N = 100$ to $10,000$) measuring Hash Table lookup vs. Linear Scan vs. BST search.

---

## Team Division (6 Members)

| Member | Assigned Module & Files | Primary Data Structures | Key Responsibilities |
| :--- | :--- | :--- | :--- |
| **Member 1** | **Student Management**<br>`student.h`, `student.c` | **Hash Table** (Separate Chaining), **Merge Sort** | Student CRUD, $O(1)$ average ID lookup, and $O(n \log n)$ sorting by Name, Dept, or CGPA. |
| **Member 2** | **Library Catalog & Borrowing**<br>`library.h`, `library.c` | **Binary Search Tree (BST)**, **Singly Linked List** | Book catalog CRUD, ID/title search, copy availability checks, and active borrow tracking. |
| **Member 3** | **Book Reservations**<br>`reservation.h`, `reservation.c` | **FIFO Queue** (Linked List) | Waiting list management when copies hit `0`, duplicate prevention, and auto-issuing on return. |
| **Member 4** | **Complaint Processing**<br>`complaint.h`, `complaint.c` | **Max-Heap (Priority Queue)** with FIFO tie-breaker | Priority-based complaint triage (`Critical` to `Low`), fair tie-breaking, and status updates. |
| **Member 5** | **Reports & Benchmarking**<br>`report.h`, `report.c` | Cross-Module Aggregation & Timing Harness | Campus summary reports, sorted report generation, and $N=100\dots10000$ performance benchmarking. |
| **Member 6** | **Core Integration & Persistence**<br>`main.c`, `README.md`, Sample Data | Role-Based Control Flow & File I/O | Student/Admin portal menus, module integration, file persistence orchestration, and documentation. |

---

## Project Structure

```text
CampusAssist/
├── main.c              # Role-based menu interface & module integration (Member 6)
├── student.h           # Student module declarations (Member 1)
├── student.c           # Hash Table & Merge Sort implementation (Member 1)
├── library.h           # Library module declarations (Member 2)
├── library.c           # Book BST & Borrow Linked List implementation (Member 2)
├── reservation.h       # Reservation module declarations (Member 3)
├── reservation.c       # FIFO Waiting List Queue implementation (Member 3)
├── complaint.h         # Complaint module declarations (Member 4)
├── complaint.c         # Max-Heap Priority Queue implementation (Member 4)
├── report.h            # Reports & benchmark declarations (Member 5)
├── report.c            # Summary reports, sorted reports & timing benchmark (Member 5)
└── README.md           # Project overview, 6-member split, and build instructions (Member 6)
```

---

## Build and Run Instructions

### Prerequisites
- GCC compiler (`gcc`) installed on Linux, macOS, or Windows (MinGW).

### Compilation
Open a terminal inside the `CampusAssist` directory and compile all six `.c` source files together:
```bash
gcc -Wall -Wextra main.c student.c library.c reservation.c complaint.c report.c -o campus_assist
```

### Execution
- **Linux / macOS:**
  ```bash
  ./campus_assist
  ```
- **Windows (Command Prompt / PowerShell):**
  ```powershell
  campus_assist.exe
  ```

### Data Persistence
When you select **`0. Save & Exit`** from the main menu (or **`18. Save Records Now`** in the Administrator Portal), the application automatically creates/updates the following data files:
- `students.txt`
- `books.txt`
- `borrows.txt`
- `reservations.txt`
- `complaints.txt`