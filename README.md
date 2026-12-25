<h1 align="center">🎓 Student Attendance Tracker</h1>

**A menu-driven C program for keeping attendance.** Add students, mark them present or absent, search by ID and see attendance percentages. Records are saved in files, so they remain after the program closes.

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="Language: C">
  <img src="https://img.shields.io/badge/Storage-Binary_files-24292F?style=for-the-badge" alt="Storage: binary files">
  <img src="https://img.shields.io/badge/Type-Mini_Project-E53935?style=for-the-badge" alt="Mini project">
</p>

> Mini project for **26GE005 Problem Solving Using C**, Bannari Amman Institute of Technology, Sathyamangalam. Academic year 2026–27, Semester I.

## 🧭 Quick navigation

[Preview](#-preview) · [Features](#-features) · [How it works](#-how-it-works) · [Run it](#-run-locally) · [Try it](#-try-it-step-by-step) · [Data](#-data-design) · [Tests](#-test-results) · [Help](#-troubleshooting) · [Viva](#-viva-questions) · [Team](#-team)

## 👀 Preview

```text
===== STUDENT ATTENDANCE TRACKER =====
1. Add Student
2. Mark Attendance
3. Display All Records
4. Search Student
5. Exit
Enter your choice:
```

## ✨ Features

| Feature | What it does |
|---|---|
| ➕ Add student | Saves a unique ID and a name, and rejects duplicate IDs |
| ✅ Mark attendance | Records `1` for present or `0` for absent |
| 📋 Display records | Lists every student with present days, total days and percentage |
| 🔍 Search | Finds one student by ID |
| 💾 File storage | Keeps records in `students.dat` and `attendance.dat` |

## 🔄 How it works

```mermaid
flowchart TD
    A([Start]) --> B[Show menu]
    B --> C{Choice}
    C -->|1| D[Add student]
    C -->|2| E[Mark attendance]
    C -->|3| F[Display all records]
    C -->|4| G[Search student]
    C -->|5| H([Exit])
    D --> S[(students.dat)]
    D --> T[(attendance.dat)]
    E --> T
    F --> S
    F --> T
    G --> S
    G --> T
    D --> B
    E --> B
    F --> B
    G --> B
```

## 🚀 Run locally

You need GCC or another C compiler.

<details>
<summary><b>🐧 Linux or macOS</b></summary>

```bash
gcc attendance_tracker_fixed.c -o tracker
./tracker
```

</details>

<details>
<summary><b>🪟 Windows (MinGW)</b></summary>

```bash
gcc attendance_tracker_fixed.c -o tracker.exe
tracker.exe
```

</details>

<details>
<summary><b>🧱 Code::Blocks</b></summary>

Open `attendance_tracker_fixed.c` and press **F9** (Build and run).

</details>

## 🎮 Try it step by step

Click each step to see what to type and what the program shows.

<details>
<summary><b>Step 1: Add a student</b></summary>

```text
Enter your choice: 1
Enter student ID: 101
Enter student name (one word): Asha
Student added successfully.
```

</details>

<details>
<summary><b>Step 2: Mark attendance</b></summary>

```text
Enter your choice: 2
Enter student ID: 101
Enter attendance (1 = Present, 0 = Absent): 1
Attendance updated successfully.
```

</details>

<details>
<summary><b>Step 3: Display all records</b></summary>

```text
Enter your choice: 3

ID     NAME                 PRESENT TOTAL PERCENTAGE
------------------------------------------------------
101    Asha                 1        1      100.00%
```

</details>

<details>
<summary><b>Step 4: Search for a student</b></summary>

```text
Enter your choice: 4
Enter student ID to search: 101

Student ID   : 101
Student Name : Asha
Present      : 1
Total        : 1
Percentage   : 100.00%
```

</details>

<details>
<summary><b>Step 5: Exit</b></summary>

```text
Enter your choice: 5
Thank you. Program closed.
```

</details>

## 🧱 Data design

| Structure | Members | Saved in |
|---|---|---|
| `Student` | `int id`, `char name[50]` | `students.dat` |
| `Attendance` | `int id`, `int present`, `int total` | `attendance.dat` |

**Attendance percentage** = present ÷ total × 100. It shows 0% until attendance is marked.

## 🧪 Test results

| Test | Result |
|---|---|
| Add the same ID twice | `Student ID already exists.` |
| Mark one present and one absent | 50.00% |
| Search for a missing ID | `Student not found.` |
| Type letters at the menu | `Invalid input. Please enter a number.` |
| Close and reopen the program | Records are still there |

## 🛟 Troubleshooting

<details>
<summary><b>Only the first part of a name was saved</b></summary>

The program reads one word, so `Asha Kumar` is saved as `Asha`, followed by an "Invalid input" message. Type a one-word name.

</details>

<details>
<summary><b>Old records still appear</b></summary>

Records are stored in `students.dat` and `attendance.dat`. Close the program and delete both files to start again.

</details>

## 🎤 Viva questions

<details>
<summary><b>Why are there two structures?</b></summary>

`Student` holds identity details and `Attendance` holds counts. The student ID links them.

</details>

<details>
<summary><b>Why is the student file opened with <code>ab+</code>?</b></summary>

It allows reading to check for a duplicate ID and appending the new record. It also creates the file if it does not exist.

</details>

<details>
<summary><b>How is one attendance record updated?</b></summary>

The file is opened with `rb+`. After reading the matching record, `fseek()` moves back by one record and `fwrite()` overwrites it.

</details>

<details>
<summary><b>How is division by zero avoided?</b></summary>

The percentage is calculated only when `total` is greater than 0.

</details>

## ⚠️ Limits

- Names must be a single word.
- Records cannot be edited or deleted from the menu.
- Attendance is counted as totals, not by date.
- To start afresh, delete both `.dat` files together.

## 🗺️ Roadmap

- Full names with spaces
- Edit and delete records
- Date-wise attendance and monthly summaries
- Export to CSV

## 👥 Team

| Member | Contribution |
|---|---|
| Sharvesh R | Program design and student structure |
| Shanjai K | Attendance structure and file handling |
| Saravana Sanjay S | Testing, documentation and presentation |
