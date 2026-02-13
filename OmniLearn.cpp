#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const string RESET = "\033[0m";
const string BLUE_TEXT = "\033[34m";
const string YELLOW_TEXT = "\033[33m";
const string GREEN_TEXT = "\033[32m";
const string RED_BG = "\033[41m";
const string YELLOW_BG = "\033[43m";
const string BLUE_BG = "\033[44m";
struct Teacher {
string name;
string password;
};
string selectedTeacher;
string activeTeacher;
string notes[10];
int noteCount = 0;
string flashcards[10][2];
int flashcardCount = 0;
string quizQuestions[10];
string quizAnswers[10];
int quizCount = 0;
string pdfPath = "";
Teacher teachers[5];

void initializeTeacherPasswords()
{
teachers[0] = { "chemistry", "1234A" };
teachers[1] = { "materials", "2345B" };
teachers[2] = { "health", "3456C" };
teachers[3] = { "communications", "4567D" };
teachers[4] = { "computers", "5678E" };
}
void loadTeacherData(const string& teacher);
void saveTeacherData();
bool teacherLogin();
bool studentLogin();
void studentMenu();
void teacherMenu();
void viewNotes();
void playFlashcards();

void playQuiz();
void viewPDF();
void selectTeacherForStudent();
int main()
{
initializeTeacherPasswords();
cout << BLUE_TEXT << YELLOW_BG;
cout << " ****** ***** * * ***** \n";
cout << " * * * * * \n";
cout << " * * * * * \n";
cout << " * **** * ** * \n";
cout << " * * * * * * \n";
cout << " * * * * * * \n";
cout << " ******** ***** * * ***** \n";
cout << RESET;
cout << YELLOW_TEXT << BLUE_BG;
cout << " * * ***** ****** ***** * * ***** *******\n";
cout << " ** * * * * * * * * *\n";
cout << " * * * * * * * ** * * * * *\n";
cout << " * ** * * * * * * * * * *\n";
cout << " * * ***** * ***** * * ***** *******\n";
cout << RESET;
int choice;
while (true)
{
cout << "\n--- Main Menu ---" << endl;
cout << "1. Teacher Login" << endl;
cout << "2. Student Login" << endl;
cout << "3. Exit" << endl;
cout << "Enter your choice: ";
cin >> choice;
switch (choice)
{
case 1:
if (teacherLogin())
{
teacherMenu();
}
break;
case 2:
if (studentLogin())
{
selectTeacherForStudent();
studentMenu();

}
break;
case 3:
cout << "Exiting program." << endl;
return 0;
default:
cout << "Invalid choice. Try again." << endl;
}
}
return 0;
}
void loadTeacherData(const string& teacher)
{
ifstream file;
file.open(("D:\\CS\\filess\\" + teacher + "_notes.txt").c_str());
noteCount = 0;
if (file)
{
while (getline(file, notes[noteCount]) && noteCount < 10)
{
noteCount++;
}
file.close();
}
file.clear();
file.open(("D:\\CS\\filess\\" + teacher + "_flashcards.txt").c_str());
flashcardCount = 0;
if (file)
{
while (getline(file, flashcards[flashcardCount][0]) &&
getline(file, flashcards[flashcardCount][1]) &&
flashcardCount < 10)
{
flashcardCount++;
}
file.close();
}
file.clear();
file.open(("D:\\CS\\filess\\" + teacher + "_quizzes.txt").c_str());
quizCount = 0;
if (file)
{
while (getline(file, quizQuestions[quizCount]) &&
getline(file, quizAnswers[quizCount]) &&
quizCount < 10)

{
quizCount++;
}
file.close();
}
file.clear();
file.open(("D:\\CS\\filess\\" + teacher + "_pdfpath.txt").c_str());
if (file)
{
getline(file, pdfPath);
file.close();
}
file.clear();
}
void saveTeacherData()
{
ofstream file;
file.open(("D:\\CS\\filess\\" + activeTeacher + "_notes.txt").c_str());
if (file)
{
for (int i = 0; i < noteCount; i++)
{
file << notes[i] << '\n';
}
file.close();
}
file.clear();
file.open(("D:\\CS\\filess\\" + activeTeacher + "_flashcards.txt").c_str());
if (file)
{
for (int i = 0; i < flashcardCount; i++)
{
file << flashcards[i][0] << '\n' << flashcards[i][1] << '\n';
}
file.close();
}
file.clear();
file.open(("D:\\CS\\filess\\" + activeTeacher + "_quizzes.txt").c_str());
if (file)
{
for (int i = 0; i < quizCount; i++)
{
file << quizQuestions[i] << '\n' << quizAnswers[i] << '\n';

}
file.close();
}
file.clear();
file.open(("D:\\CS\\filess\\" + activeTeacher + "_pdfpath.txt").c_str());
if (file && !pdfPath.empty())
{
file << pdfPath << '\n';
file.close();
}
file.clear();
}
bool teacherLogin()
{
string username, password;
cout << "Enter teacher username: ";
cin >> username;
cout << "Enter password: ";
cin >> password;
for (int i = 0; i < 5; i++)
{
if (teachers[i].name == username && teachers[i].password == password)
{
activeTeacher = username;
loadTeacherData(username);
cout << "Login successful. Welcome, " << username << "!" << endl;
return true;
}
}
cout << "Invalid credentials. Try again." << endl;
return false;
}
bool studentLogin()
{
int registrationNumber;
cout << "Enter registration number: ";
cin >> registrationNumber;
if (registrationNumber >= 2024001 && registrationNumber <= 2024999)
{
cout << "Login successful. Welcome, student!" << endl;
return true;
}

cout << "Invalid registration number. Try again." << endl;
return false;
}
void selectTeacherForStudent()
{
cout << "\n--- Select Teacher ---" << endl;
for (int i = 0; i < 5; i++)
{
cout << i + 1 << ". " << teachers[i].name << endl;
}
cout << "Enter your choice (1-5): ";
int choice;
cin >> choice;
if (choice >= 1 && choice <= 5)
{
selectedTeacher = teachers[choice - 1].name;
cout << "You have selected the " << selectedTeacher << " teacher." << endl;
loadTeacherData(selectedTeacher);
}
else
{
cout << "Invalid choice. Please select a valid teacher." << endl;
selectTeacherForStudent();
}
}
void studentMenu()
{
int choice;
do
{
cout << "\n--- Student Menu ---" << endl;
cout << "1. View notes" << endl;
cout << "2. Play flashcards" << endl;
cout << "3. Play quiz" << endl;
cout << "4. View PDF" << endl;
cout << "5. Exit to main menu" << endl;
cout << "Enter your choice: "<<endl;
cin >> choice;
switch (choice)
{
case 1:
viewNotes();
break;
case 2:

playFlashcards();
break;
case 3:
playQuiz();
break;
case 4:
viewPDF();
break;
case 5:
return;
default:
cout << "Invalid choice. Try again." << endl;
}
} while (true);
}
void viewNotes()
{
if (noteCount == 0)
{
cout << "No notes available." << endl;
return;
}
cout << "--- Notes ---" << endl;
for (int i = 0; i < noteCount; i++)
{
cout << i + 1 << ". " << notes[i] << endl;
}
char done;
cout << "Are you done reading the notes? (y): ";
cin >> done;
}
void playFlashcards()
{
if (flashcardCount == 0)
{
cout << "No flashcards available." << endl;
return;
}
string studentAnswer;
for (int i = 0; i < flashcardCount; i++)
{
cout << "Flashcard " << i + 1 << ":" << endl;
cout << "Question: " << flashcards[i][0] << endl;
cout << "Your answer: ";
cin.ignore();

getline(cin, studentAnswer);
cout << "Correct answer: " << flashcards[i][1] << endl;
}
char done;
cout << "Are you done with the flashcards? (y): ";
cin >> done;
}
void playQuiz()
{
if (quizCount == 0)
{
cout << "No quizzes available." << endl;
return;
}
int score = 0;
string studentAnswer;
for (int i = 0; i < quizCount; i++)
{
cout << "Question " << i + 1 << ": " << quizQuestions[i] << endl;
cout << "Your answer: ";
cin.ignore();
getline(cin, studentAnswer);
if (studentAnswer == quizAnswers[i])
{
score++;
}
}
cout << "You scored " << score << " out of " << quizCount << endl;
}
void viewPDF()
{
if (pdfPath.empty())
{
cout << "No PDF available." << endl;
return;
}
cout << "PDF Path: " << pdfPath << endl;
}
void teacherMenu()
{
int choice;
do
{
cout << "\n--- Teacher Menu ---" << endl;
cout << "1. Add note" << endl;

cout << "2. Add flashcard" << endl;
cout << "3. Add quiz" << endl;
cout << "4. Upload PDF" << endl;
cout << "5. Save and exit" << endl;
cout << "Enter your choice: ";
cin >> choice;
switch (choice)
{
case 1:
if (noteCount < 10)
{
cout << "Enter the note: ";
cin.ignore();
getline(cin, notes[noteCount++]);
cout << "Note added successfully." << endl;
}
else
{
cout << "Note limit reached (10)." << endl;
}
break;
case 2:
if (flashcardCount < 10)
{
cout << "Enter flashcard question: ";
cin.ignore();
getline(cin, flashcards[flashcardCount][0]);
cout << "Enter flashcard answer: ";
getline(cin, flashcards[flashcardCount][1]);
flashcardCount++;
cout << "Flashcard added successfully." << endl;
}
else
{
cout << "Flashcard limit reached (10)." << endl;
}
break;
case 3:
if (quizCount < 10)
{
cout << "Enter quiz question: ";
cin.ignore();
getline(cin, quizQuestions[quizCount]);
cout << "Enter quiz answer: ";
getline(cin, quizAnswers[quizCount]);
quizCount++;
cout << "Quiz added successfully." << endl;

}
else
{
cout << "Quiz limit reached (10)." << endl;
}
break;
case 4:
cout << "Enter PDF path: ";
cin.ignore();
getline(cin, pdfPath);
cout << "PDF uploaded successfully." << endl;
break;
case 5:
saveTeacherData();
cout << "Data saved successfully. Exiting..." << endl;
return;
default:
cout << "Invalid choice. Try again." << endl;
}
} while (true);
}