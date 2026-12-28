#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

string saved_students_names [10]=
{"ahmed omar",
"abdelrhman",
"Karim abed",
"yahia omar",
"omar ahmed",
"abdelaziz ",
"ahmed karm",
"yazid amer",
"abdelkader",
"tarek omar",
};

const int MAX_TEACHERS = 100;
const int MAX_STUDENTS = 100;
const int MAX_QUESTIONS = 100;
const int MAX_EXAM_QUESTIONS = 50;
const int saved_students = 10 ;
const int saved_marks_for_students = 8 ;

struct Teacher {
    string name;
    string ID;
    string password;
    string courseID;
};

struct Student {
    string name;
    string ID;
    string password;
    string email;
    int grades[MAX_EXAM_QUESTIONS];
    string answers[MAX_EXAM_QUESTIONS];
};

struct Question {
    string question;
    string answer;
    string choices[4];
};

struct Exam {
    Question questions[MAX_EXAM_QUESTIONS];
    int questionCount;
};

Teacher teachers[MAX_TEACHERS];
Student students[MAX_STUDENTS];
Question questions[MAX_QUESTIONS];
Exam exam;
int teacherCounter = 0;
int studentCounter = 0;
int questionCounter = 0;
bool isTeacherLoggedIn = false;
bool isStudentLoggedIn = false;
int loggedInTeacherIndex = -1;
int loggedInStudentIndex = -1;

void menu();
void teacherMenu();
void studentMenu();
double minimum (double [] [saved_marks_for_students] , int , int);
double maximum (double system [] [saved_marks_for_students] , int saved_students , int quizes );
double average (double system [saved_students] , int saved_students );
void print_all_students_grades (double system [] [saved_marks_for_students] , int saved_students , int quizes );

void signup() {
    if (teacherCounter >= MAX_TEACHERS) {
        cout << "Cannot signup more teachers. Maximum limit reached." << endl;
        return;
    }

    string name, ID, password, courseID;
    cout << "Enter name: ";
    cin.ignore(); // clear buffer
    getline(cin, name);
    cout << "Enter ID: ";
    getline(cin, ID);
    cout << "Enter password: ";
    getline(cin, password);
    cout << "Enter course ID: ";
    getline(cin, courseID);

    teachers[teacherCounter].name = name;
    teachers[teacherCounter].ID = ID;
    teachers[teacherCounter].password = password;
    teachers[teacherCounter].courseID = courseID;
    teacherCounter++;
    cout << "Account created successfully" << endl;
    cout << endl;
    menu();
}

void studentsignup() {
    if (studentCounter >= MAX_STUDENTS) {
        cout << "Cannot signup more students. Maximum limit reached." << endl;
        return;
    }

    string name, ID, password, email;
    cout << "Enter name: ";
    cin.ignore(); // clear buffer
    getline(cin, name);
    cout << "Enter ID: ";
    getline(cin, ID);
    cout << "Enter password: ";
    getline(cin, password);
    cout << "Enter email: ";
    getline(cin, email);

    students[studentCounter].name = name;
    students[studentCounter].ID = ID;
    students[studentCounter].password = password;
    students[studentCounter].email = email;
    for (int i = 0; i < MAX_EXAM_QUESTIONS; i++) {
        students[studentCounter].grades[i] = -1; // Initialize grades to -1 (not taken)
    }
    studentCounter++;
    cout << "Student account created successfully" << endl;
    cout << endl;
    menu();
}

void login() {
    int userType;
    cout << "1. Teacher Login" << endl;
    cout << "2. Student Login" << endl;
    cout << "Enter your choice: ";
    cin >> userType;

    string ID, password;
    cout << "Enter ID: ";
    cin >> ID;
    cout << "Enter password: ";
    cin >> password;

    if (userType == 1) {
        for (int i = 0; i < teacherCounter; i++) {
            if (teachers[i].ID == ID && teachers[i].password == password) {
                cout << "Login successful! Welcome " << teachers[i].name << endl;
                isTeacherLoggedIn = true;
                loggedInTeacherIndex = i;
                teacherMenu();
                return;
            }
        }
    } else if (userType == 2) {
        for (int i = 0; i < studentCounter; i++) {
            if (students[i].ID == ID && students[i].password == password) {
                cout << "Login successful! Welcome " << students[i].name << endl;
                isStudentLoggedIn = true;
                loggedInStudentIndex = i;
                studentMenu();
                return;
            }
        }
    }

    cout << "Invalid ID or password. Try again." << endl;
    login();
}

void editTeacherInfo() {
    if (!isTeacherLoggedIn) {
        cout << "Only teachers can edit their information." << endl;
        menu();
        return;
    }

    string name, password, courseID;
    cout << "Enter new name: ";
    cin.ignore(); // Clear the newline character from the input buffer
    getline(cin, name);
    cout << "Enter new password: ";
    getline(cin, password);
    cout << "Enter new course ID: ";
    getline(cin, courseID);

    teachers[loggedInTeacherIndex].name = name;
    teachers[loggedInTeacherIndex].password = password;
    teachers[loggedInTeacherIndex].courseID = courseID;
    cout << "Information updated successfully!" << endl;
    teacherMenu();
}

void createquestions() {
    if (!isTeacherLoggedIn) {
        cout << "Only teachers can create questions." << endl;
        menu();
        return;
    }

    if (questionCounter >= MAX_QUESTIONS) {
        cout << "Cannot create more questions. Maximum limit reached." << endl;
        return;
    }

    cout << "Enter question: ";
    cin.ignore(); //clear buffer
    getline(cin, questions[questionCounter].question);
    cout << "Enter answer: ";
    getline(cin, questions[questionCounter].answer);
    for (int i = 0; i < 4; i++) {
        cout << "Enter choice no." << i + 1 << ": ";
        getline(cin, questions[questionCounter].choices[i]);
    }
    questionCounter++;
    cout << "Question created successfully!" << endl;

    char choice;
    cout << "Do you want to create another question? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        createquestions();
    } else {
        teacherMenu();
    }
}

void createexam() {
    if (!isTeacherLoggedIn) {
        cout << "Only teachers can create exams." << endl;
        menu();
        return;
    }

    exam.questionCount = 0;
    int numQuestions;
    cout << "Enter number of questions for the exam: ";
    cin >> numQuestions;

    if (numQuestions > MAX_EXAM_QUESTIONS) {
        cout << "Cannot add more than " << MAX_EXAM_QUESTIONS << " questions to the exam." << endl;
        teacherMenu();
        return;
    }

    for (int i = 0; i < numQuestions; i++) {
        int questionIndex;
        cout << "Enter question index (0 to " << questionCounter - 1 << "): ";
        cin >> questionIndex;
        if (questionIndex >= 0 && questionIndex < questionCounter) {
            exam.questions[exam.questionCount++] = questions[questionIndex];
        } else {
            cout << "Invalid question index. Try again." << endl;
            i--;
        }
    }
    cout << "Exam created successfully!" << endl;
    teacherMenu();
}

void viewStudentGrades() {
    if (!isTeacherLoggedIn) {
        cout << "Only teachers can view student grades." << endl;
        menu();
        return;
    }

    cout << "Student Grades:" << endl;
    for (int i = 0; i < studentCounter; i++) {
        cout << "Student: " << students[i].name << endl;
        for (int j = 0; j < MAX_EXAM_QUESTIONS; j++) {
            if (students[i].grades[j] != -1) {
                cout << "Quiz " << j + 1 << ": " << students[i].grades[j] << endl;
            }
        }
        cout << endl;
    }
    teacherMenu();
}

void view_all_grades_and_evaluation ()
{
    srand(time(0));
    double system [saved_students] [saved_marks_for_students] ;
    double sum_of_average = 0 ;
    for (int i = 0 ; i < saved_students ; i ++)
        {
            for (int j = 0 ; j < saved_marks_for_students ; j++)
                {
                   system [i][j] = (1 + rand()%10);
                }
        }

    print_all_students_grades (system , saved_students , saved_marks_for_students);

    cout <<"The lowest grade is " <<minimum(system , saved_students , saved_marks_for_students) << endl;
    cout << "The highest grade is " << maximum(system , saved_students , saved_marks_for_students) << endl;
    for (int k = 0; k < saved_students; k++)
    {
        cout << "The average grade for student [" << k+1 << "] is " << average(system [k],saved_marks_for_students) << endl;
        sum_of_average += average(system [k],saved_marks_for_students);
    }
    cout <<"The average for all students is " << sum_of_average / saved_students << endl;
    cout<<"From the average grade for each student it seems like they are ";
    if (sum_of_average >= (10 * saved_marks_for_students) * (90.0/100) )
    {
        cout<< "very smart.\n";
    }
   else if (sum_of_average < (10 * saved_marks_for_students) * (90.0/100) && sum_of_average >= (10 * saved_marks_for_students) * (70.0/100))
    {
        cout<< "smart.\n";
    }
   else if (sum_of_average < (10 * saved_marks_for_students) * (70.0/100) && sum_of_average >= (10 * saved_marks_for_students) * (50.0/100))
    {
        cout<< "average.\n";
    }
   else  
    {
        cout<< "below average.\n";
    }
    teacherMenu();
}


double minimum (double system [] [saved_marks_for_students] , int saved_students , int saved_marks_for_students )
{
    double minimum = 100;
    for (int i = 0; i < saved_students; i++)
    {
        for (int j = 0; j < saved_marks_for_students ; j++)
        {
            if (minimum > system [i] [j])
                {
                    minimum = system [i] [j];
                }
        }
    }
    return minimum;
}


double maximum (double system [] [saved_marks_for_students] , int saved_students , int saved_marks_for_students )
{
    double max = 0;
    for (int i = 0; i < saved_students; i++)
    {
        for (int j = 0; j < saved_marks_for_students ; j++)
        {
            if ( max < system [i] [j])
                {
                    max = system [i] [j] ;
                }
        }
    }
    return max ;
}

double average (double system [] , int saved_marks_for_students )
{
    double sum =0;
    for (int i = 0; i < saved_marks_for_students ; i++)
    {
        sum += system [i] ;
    }
    return  sum / saved_marks_for_students ;
}
void print_all_students_grades (double system [] [saved_marks_for_students] , int saved_students , int saved_marks_for_students )
{
    cout << "QUIZ       ";
    for (int k = 0; k < saved_marks_for_students; k++)
    {
        cout << setw (8) << "[" << k+1 << "]" ;
    }
    cout << endl;
    for (int i = 0; i < saved_students; i++)
    {
        cout << saved_students_names[i];
        for (int j = 0; j < saved_marks_for_students ; j++)
        {
            cout  << setw (10) << system [i] [j] ;
        }
        cout << endl;
    }
}

void editQuestions() {
    if (!isTeacherLoggedIn) {
        cout << "Only teachers can edit questions." << endl;
        menu();
        return;
    }

    int questionIndex;
    cout << "Enter question index to edit (0 to " << questionCounter - 1 << "): ";
    cin >> questionIndex;
    if (questionIndex >= 0 && questionIndex < questionCounter) {
        cout << "Enter new question: ";
        cin.ignore(); // clear buffer
        getline(cin, questions[questionIndex].question);
        cout << "Enter new answer: ";
        getline(cin, questions[questionIndex].answer);
        for (int i = 0; i < 4; i++) {
            cout << "Enter new choice no." << i + 1 << ": ";
            getline(cin, questions[questionIndex].choices[i]);
        }
        cout << "Question updated successfully!" << endl;
    } else {
        cout << "Invalid question index." << endl;
    }
    teacherMenu();
}

void logout() {
    isTeacherLoggedIn = false;
    isStudentLoggedIn = false;
    loggedInTeacherIndex = -1;
    loggedInStudentIndex = -1;
    cout << "Logged out successfully!" << endl;
    menu();
}

void teacherMenu() {
    int choice;
    cout << "1. Edit Information" << endl;
    cout << "2. Create Questions" << endl;
    cout << "3. Create Exam" << endl;
    cout << "4. View Student Grades" << endl;
    cout << "5. Edit Questions" << endl;
    cout << "6. View All Students grades from last semester" << endl;
    cout << "7. Logout" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            editTeacherInfo();
            break;
        case 2:
            createquestions();
            break;
        case 3:
            createexam();
            break;
        case 4:
            viewStudentGrades();
            break;
        case 5:
            editQuestions();
            break;
        case 6:
            view_all_grades_and_evaluation();
            break;
        case 7:
            logout();
            break;
        default:
            cout << "Invalid choice" << endl;
            teacherMenu();
            break;
    }
}

void selectQuiz() {
    if (!isStudentLoggedIn) {
        cout << "Only students can select quizzes." << endl;
        menu();
        return;
    }

    cout << "Available quizzes:" << endl;
    for (int i = 0; i < exam.questionCount; i++) {
        cout << i + 1 << ". Question: " << exam.questions[i].question.substr(0, 20) << "..." << endl; // Displaying question preview
    }

    int quizIndex;
    cout << "Select the quiz you want to attempt (1 to " << exam.questionCount << "): ";
    cin >> quizIndex;
    if (quizIndex < 1 || quizIndex > exam.questionCount) {
        cout << "Invalid quiz selection. Try again." << endl;
        selectQuiz();
        return;
    }

    quizIndex--; // Convert to 0-based index
    cout << "You have selected Quiz " << quizIndex + 1 << ". Answer the following questions:" << endl;

    for (int i = 0; i < exam.questionCount; i++) {
        cout << "Q" << i + 1 << ": " << exam.questions[i].question << endl;
        for (int j = 0; j < 4; j++) {
            cout << char('A' + j) << ". " << exam.questions[i].choices[j] << endl;
        }
        cout << "Enter your answer (A, B, C, D): ";
        char answer;
        cin >> answer;
        students[loggedInStudentIndex].answers[i] = string(1, answer);
    }
    cout << "Quiz completed successfully!" << endl;
    studentMenu();
}

void modifyAnswers() {
    if (!isStudentLoggedIn) {
        cout << "Only students can modify answers." << endl;
        menu();
        return;
    }

    cout << "Your submitted answers:" << endl;
    for (int i = 0; i < exam.questionCount; i++) {
        cout << "Q" << i + 1 << ": " << exam.questions[i].question << endl;
        cout << "Your answer: " << students[loggedInStudentIndex].answers[i] << endl;
    }

    int questionIndex;
    cout << "Enter the question number you want to modify (1 to " << exam.questionCount << "): ";
    cin >> questionIndex;

    if (questionIndex < 1 || questionIndex > exam.questionCount) {
        cout << "Invalid question number. Try again." << endl;
        modifyAnswers();
        return;
    }

    questionIndex--; // Convert to 0-based index

    cout << "Q" << questionIndex + 1 << ": " << exam.questions[questionIndex].question << endl;
    for (int i = 0; i < 4; i++) {
        cout << char('A' + i) << ". " << exam.questions[questionIndex].choices[i] << endl;
    }

    cout << "Enter your new answer (A, B, C, D): ";
    char newAnswer;
    cin >> newAnswer;

    if (newAnswer < 'A' || newAnswer > 'D') {
        cout << "Invalid answer. Please enter A, B, C, or D." << endl;
        modifyAnswers();
        return;
    }

    students[loggedInStudentIndex].answers[questionIndex] = string(1, newAnswer);
    cout << "Answer modified successfully!" << endl;

    char modifyMore;
    cout << "Do you want to modify another answer? (y/n): ";
    cin >> modifyMore;

    if (modifyMore == 'y' || modifyMore == 'Y') {
        modifyAnswers();
    } else {
        studentMenu();
    }
}


void submitAnswers() {
    if (!isStudentLoggedIn) {
        cout << "Only students can submit answers." << endl;
        menu();
        return;
    }

    int score = 0;
    for (int i = 0; i < exam.questionCount; i++) {
        if (students[loggedInStudentIndex].answers[i] == exam.questions[i].answer) {
            score++;
        }
    }
    students[loggedInStudentIndex].grades[0] = score; // Assuming one quiz for simplicity
    cout << "Answers submitted successfully! You scored " << score << " out of " << exam.questionCount << endl;
    studentMenu();
}

void viewGrade() {
    if (!isStudentLoggedIn) {
        cout << "Only students can view grades." << endl;
        menu();
        return;
    }

    if (students[loggedInStudentIndex].grades[0] == -1) {
        cout << "You haven't completed any quizzes yet." << endl;
    } else {
        cout << "Your grade for the last quiz is: " << students[loggedInStudentIndex].grades[0] << endl;
    }
    studentMenu();
}

void viewAllGrades() {
    if (!isStudentLoggedIn) {
        cout << "Only students can view all grades." << endl;
        menu();
        return;
    }

    cout << "Your grades for all quizzes:" << endl;
    for (int i = 0; i < MAX_EXAM_QUESTIONS; i++) {
        if (students[loggedInStudentIndex].grades[i] != -1) {
            cout << "Quiz " << i + 1 << ": " << students[loggedInStudentIndex].grades[i] << endl;
        }
    }
    studentMenu();
}

void studentMenu() {
    int choice;
    cout << "1. Select Quiz" << endl;
    cout << "2. Modify Answers" << endl;
    cout << "3. Submit Answers" << endl;
    cout << "4. View Grade" << endl;
    cout << "5. View All Grades" << endl;
    cout << "6. Logout" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            selectQuiz();
            break;
        case 2:
            modifyAnswers();
            break;
        case 3:
            submitAnswers();
            break;
        case 4:
            viewGrade();
            break;
        case 5:
            viewAllGrades();
            break;
        case 6:
            logout();
            break;
        default:
            cout << "Invalid choice" << endl;
            studentMenu();
            break;
    }
}

void menu() {
    int choice;
    cout << "1. Teacher Signup" << endl;
    cout << "2. Student Signup" << endl;
    cout << "3. Login" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            signup();
            break;
        case 2:
            studentsignup();
            break;
        case 3:
            login();
            break;
        default:
            cout << "Invalid choice" << endl;
            menu();
            break;
    }
}

int main() {

    menu();
    
    return 0;
}
