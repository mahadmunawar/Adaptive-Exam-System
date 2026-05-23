# Adaptive Exam System

An adaptive, performance-based exam system built in **C++** using core Data Structures. The system adjusts question difficulty in real-time based on the student's performance, simulating an intelligent examination environment.

> **Course:** Data Structures (CS2001) — NUCES-FAST  
> **Semester:** Spring 2026

---

## Team Members

| Name | ID |
|---|---|
| Mahad Munawar | 24I-0065 |
| Ayra Omar | 24L-0628 |
| Aleeza | 24K-3053 |

---

## Features

- **Adaptive Difficulty** — Questions dynamically shift between Easy, Medium, and Hard tiers based on correct/incorrect streaks
- **Skip System** — Students can skip a question (after answering 2) and return to it in Review Mode
- **Review Mode** — Skipped questions are surfaced after the exam for the student to answer before submitting
- **Leaderboard** — Persistent leaderboard saved to file, sorted using Merge Sort, displayed with rank and grade
- **Practice Questions** — Separate question bank with keyword search (linear search) for exam preparation
- **Grading Engine** — Submission queue processes the student's answers and generates a detailed result report
- **FTXUI Interface** — Full terminal UI with colors, progress bar, and keyboard navigation

---

## Data Structures Used

| Structure | Where Used |
|---|---|
| **Binary Search Tree (BST)** | Difficulty tier management — Easy, Medium, Hard nodes with parent pointers for adaptive traversal |
| **Doubly Linked List (DLL)** | Question storage per difficulty tier — supports forward/backward navigation |
| **Circular Linked List (CLL)** | AttemptedList (answered questions) and SkippedList (skipped questions) |
| **Queue** | Submission queue — student's exam is enqueued on submit and dequeued for grading |
| **Linear Search** | Keyword search across the practice question bank |
| **Sorting** | Leaderboard updates in real-time |

---

## Project Structure

```
Adaptive-Exam-System/
│
├── main_ui.cpp            # FTXUI UI — all screens and quiz logic
├── ExamManager.h/.cpp     # BST + DLL question management, file loading, Fisher-Yates shuffle
├── ExamSystem.h/.cpp      # Adaptive tier shift logic (getNextTier)
├── ReviewCLL.h/.cpp       # AttemptedList CLL, SkippedList CLL, unlinkFromExam
├── submission.h/.cpp      # SubmissionQueue and grading engine
├── PracticeManager.h/.cpp # Practice question DLL and keyword search
│
├── Foundational_Set_1.txt # Easy questions dataset
├── Intermediate_Set_2.txt # Medium questions dataset
├── Advanced_Set_3.txt     # Hard questions dataset
├── Practice_Questions.txt # Practice questions dataset (separate from exam)
├── Leaderboard.txt        # Persistent leaderboard storage
│
├── build.bat              # One-click build script (downloads FTXUI + compiles)
└── CMakeLists.txt         # CMake build configuration
```

---

## How to Build and Run

### Prerequisites
- [MinGW-w64](https://www.mingw-w64.org/) (GCC for Windows)
- [CMake](https://cmake.org/download/) 3.14 or higher
- Git

### Steps

**1. Clone the repository**
```bash
git clone https://github.com/mahadmunawar/Adaptive-Exam-System.git
cd Adaptive-Exam-System
```

**2. Run the build script**
```bash
.\build.bat
```
This will automatically download FTXUI, build it, and compile the project into `adaptive_exam.exe`.

**3. Run the program**
```bash
.\adaptive_exam.exe
```

> **Note:** Make sure all `.txt` dataset files are in the same directory as `adaptive_exam.exe` before running.

---

## How It Works

```
Student enters Name + ID
         ↓
Exam starts at Medium difficulty (BST root)
         ↓
Questions served from DLL of current tier
         ↓
2 correct in a row  →  upgrade tier (Easy → Medium → Hard)
2 wrong in a row    →  downgrade tier (Hard → Medium → Easy)
         ↓
Answered questions → AttemptedList CLL
Skipped questions  → SkippedList CLL
         ↓
After 15 questions → Review Mode (answer skipped questions)
         ↓
ExamSubmission enqueued → dequeued → graded
         ↓
Results screen + Leaderboard updated
```

---

## Screenshots

<img width="1416" height="715" alt="image" src="https://github.com/user-attachments/assets/97dc4382-4a31-45e9-abc6-913ba16c7518" />
<img width="1469" height="593" alt="image" src="https://github.com/user-attachments/assets/49166f02-de27-4dec-8605-9b163aefa795" />
<img width="1245" height="652" alt="image" src="https://github.com/user-attachments/assets/3f5c02f1-983c-4b2d-a0b6-75676d85587e" />
<img width="1462" height="539" alt="image" src="https://github.com/user-attachments/assets/6638fac1-8985-4f0a-8df9-22170ca625e7" />
<img width="1468" height="616" alt="image" src="https://github.com/user-attachments/assets/4ec13263-558f-41c9-993b-a55db3eeab4d" />
<img width="1471" height="899" alt="image" src="https://github.com/user-attachments/assets/a4a0980a-6571-4912-a4ac-a58ac61929e5" />
<img width="1447" height="885" alt="image" src="https://github.com/user-attachments/assets/f6e878e7-e6fd-4ebb-b278-a272b861913a" />


---

## License

This project was built for academic purposes as part of the CS2001 Data Structures course at NUCES-FAST.
