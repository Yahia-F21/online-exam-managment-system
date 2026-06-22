# Online Exam Management System

A C++ console-based application for managing online exams, teachers, students, and grades. This system allows teachers to create and manage exams with multiple-choice questions, while students can take quizzes, modify answers, and view their grades.

## Features

### Teacher Features
- **User Registration**: Create teacher accounts with name, ID, password, and course ID
- **Create Questions**: Add multiple-choice questions (4 options each) to the question bank
- **Edit Questions**: Modify existing questions and their answers
- **Create Exams**: Compose exams by selecting questions from the question bank
- **View Grades**: Monitor individual student performance across all quizzes
- **Grade Analysis**: View comprehensive statistics including:
  - Minimum and maximum grades
  - Average grades per student and overall
  - Student performance evaluation (very smart, smart, average, below average)

### Student Features
- **User Registration**: Create student accounts with name, ID, password, and email
- **Take Quizzes**: Attempt exams with multiple-choice questions
- **Modify Answers**: Change answers before final submission
- **Submit Answers**: Submit completed quizzes for automatic grading
- **View Grades**: Check individual quiz scores and all grades

### System Features
- **Role-Based Access**: Separate authentication and menus for teachers and students
- **Automatic Scoring**: Instant feedback after quiz submission
- **Pre-loaded Data**: 10 sample student accounts for testing
- **Session Management**: Login/logout functionality with protected menu access

## System Requirements

- C++ compiler (g++, clang, or MSVC)
- Standard C++ libraries (iostream, string, iomanip, cstdlib, ctime)
- Windows, Linux, or macOS

## Compilation & Execution

### Compile the Program
```bash
g++ -o exam_system main.cpp
```

### Run the Program
```bash
./exam_system
```

## Usage Guide

### Initial Menu
```
1. Teacher Signup
2. Student Signup
3. Login
```

### Teacher Workflow
1. **Signup** → Enter name, ID, password, course ID
2. **Login** → Use your ID and password
3. **Create Questions** → Add exam questions with 4 multiple-choice options
4. **Create Exam** → Select questions to form an exam
5. **View Grades** → Monitor student performance
6. **View Analytics** → See min/max/average grades and evaluations

### Student Workflow
1. **Signup** → Enter name, ID, password, email
2. **Login** → Use your ID and password
3. **Select Quiz** → Choose from available exams
4. **Answer Questions** → Select A, B, C, or D for each question
5. **Modify Answers** → Change answers before submission
6. **Submit** → Finalize answers and receive score
7. **View Grades** → Check individual or all quiz scores

## Data Structures

### Teacher
```cpp
struct Teacher {
    string name;
    string ID;
    string password;
    string courseID;
};
```

### Student
```cpp
struct Student {
    string name;
    string ID;
    string password;
    string email;
    int grades[MAX_EXAM_QUESTIONS];      // Scores for each quiz
    string answers[MAX_EXAM_QUESTIONS];  // Student's submitted answers
};
```

### Question
```cpp
struct Question {
    string question;
    string answer;           // Correct answer (A, B, C, or D)
    string choices[4];       // Four multiple-choice options
};
```

### Exam
```cpp
struct Exam {
    Question questions[MAX_EXAM_QUESTIONS];
    int questionCount;
};
```

## Constants & Limits

| Constant | Value | Description |
|----------|-------|-------------|
| MAX_TEACHERS | 100 | Maximum number of teacher accounts |
| MAX_STUDENTS | 100 | Maximum number of student accounts |
| MAX_QUESTIONS | 100 | Maximum questions in question bank |
| MAX_EXAM_QUESTIONS | 50 | Maximum questions per exam |
| saved_students | 10 | Pre-loaded student count |
| saved_marks_for_students | 8 | Quiz history per student |

## Pre-loaded Student Accounts

The system includes 10 sample student accounts for testing:
1. ahmed omar
2. abdelrhman
3. Karim abed
4. yahia omar
5. omar ahmed
6. abdelaziz
7. ahmed karm
8. yazid amer
9. abdelkader
10. tarek omar

## Known Limitations

- **In-Memory Storage**: All data is lost when the program closes. No file persistence
- **Single Exam Instance**: All students take the same exam; no multiple concurrent exams
- **Recursive Menus**: Menu functions use recursion, which could cause stack overflow with excessive use
- **No Data Validation**: Limited input validation for ID and password formats
- **Hardcoded Data**: Student names and test data are hardcoded in the source

## Future Improvements

- [ ] Add file I/O for data persistence (save/load from database or files)
- [ ] Support multiple concurrent exams for different courses
- [ ] Implement data validation and input sanitization
- [ ] Add result reporting and analytics dashboard
- [ ] Create separate exam instances per student
- [ ] Use iterative menus instead of recursion
- [ ] Add time limits for quizzes
- [ ] Implement password hashing for security
- [ ] Add admin functionality for system management
- [ ] Create GUI interface instead of console

## Example Usage Scenario

1. **Teacher creates exam**:
   - Run program → Option 1 (Teacher Signup) → Enter details
   - Login → Option 3 (Login) → Enter credentials
   - Option 2 (Create Questions) → Add 5 questions
   - Option 3 (Create Exam) → Select 5 questions for exam

2. **Student takes exam**:
   - Run program → Option 2 (Student Signup) → Enter details
   - Login → Option 3 (Login) → Enter credentials
   - Option 1 (Select Quiz) → Answer all questions
   - Option 3 (Submit Answers) → See score

3. **Teacher views results**:
   - Login → Option 4 (View Student Grades) → See all scores
   - Option 6 (View Analysis) → See statistics and evaluations

## Author Notes

This project demonstrates fundamental C++ programming concepts including:
- Struct definitions for data modeling
- Array operations and multi-dimensional arrays
- String handling and input/output
- Control flow and menu systems
- User authentication and role-based access control

## License

Educational project - No specific license

## Support

For issues or questions, review the code comments and documentation above.
