# Online Exam Management System

A C++ console application for running multiple-choice exams: teachers create the question bank and assemble exams, students take them, and grades are scored and reported automatically. No database, no dependencies, one source file.

![Online exam system demo](docs/demo/online-exam-demo.gif)

[Watch the full demo (41s)](docs/demo/online-exam-demo.mp4) · [Session transcript](docs/demo/session.txt)

## What it does

**Teacher side.** Sign up with a name, ID, password and course ID, then log in to a menu that lets you:

- write multiple-choice questions (question text, correct answer, four choices) and keep adding to the bank in one pass
- create an exam by picking how many questions to include and which question indices to use
- view every student's grades for the quizzes they have taken
- view the previous semester's grade table with the lowest grade, the highest grade, each student's average and the class average, plus a performance label per student
- edit your own details and edit any question already in the bank

**Student side.** Sign up with a name, ID, password and email, then log in to a menu that lets you:

- pick a quiz and answer its questions (A/B/C/D)
- change answers before submitting
- submit for instant automatic scoring
- view your grade for the quiz you just took, and the full grade list

**Access control.** Teacher-only actions are refused when a student is logged in and the other way round, and the menus are separate. Logging out returns to the main menu.

## Build and run

```bash
g++ -std=c++17 -O2 -o online_exam_system online_exam_system.cpp
./online_exam_system
```

Built and run here with g++ 11.4 on Ubuntu 22.04 (`-std=c++17 -O2`). It needs nothing beyond the standard library (`iostream`, `iomanip`, `string`, `cstdlib`, `ctime`).

## Demo

The GIF above is the real program: teacher signup, student signup, teacher login, two questions created, an exam assembled from them, grades viewed, logout, student login, quiz taken, submitted and graded. The full recording and the verbatim terminal transcript are in [`docs/demo/`](docs/demo/).

| | |
|---|---|
| ![Teacher menu](docs/demo/01-teacher-menu.png) **Teacher menu after login** | ![Creating questions](docs/demo/02-create-questions.png) **Writing questions into the bank** |
| ![Student menu](docs/demo/03-student-menu.png) **Student menu after login** | |

## Structure

```
online_exam_system.cpp   the whole program: models, menus, auth, exam logic, reporting
docs/demo/               demo video, GIF, stills and the recorded session
```

Limits are compile-time constants: up to 100 teachers, 100 students, 100 questions in the bank and 50 questions per exam.

## Known limitations

- Everything lives in memory, so accounts, questions and grades are gone when the process exits. There is no file or database persistence.
- Passwords are stored and compared as plain text. That is fine for a course exercise and wrong for anything real; the next step would be a salted hash.
- The "last semester" report reads a hardcoded 10x8 grade table rather than a stored record.
- One exam at a time: the quiz a student takes is the most recently assembled exam.

## Author

Yahia Ahmed Kamal (24P0037).
