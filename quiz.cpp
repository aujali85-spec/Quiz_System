#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <limits>

using namespace std;

// Questions
vector<string> mathQuestions, physicsQuestions;
vector<vector<string>> mathOptions, physicsOptions;
vector<int> mathAnswers, physicsAnswers;

// Users
vector<string> userIDs;
vector<string> userPasswords;

// Results
vector<string> resultNames, resultSubjects;
vector<int> resultScores;

// Admin credentials
const string adminID = "admin";
const string adminPass = "5318008";

int answerLetterToIndex(char ch) {
    return (ch >= 'A' && ch <= 'D') ? ch - 'A' : -1;
}

void loadQuestionsFromFile(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        exit(1);
    }

    string line, currentSubject;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (line[0] == '#') {
            currentSubject = line.substr(2);
            continue;
        }

        if (line.substr(0, 2) == "Q:") {
            string questionText = line.substr(3);
            vector<string> opts(4);
            for (int i = 0; i < 4; i++) {
                getline(file, line);
                opts[i] = line.substr(3);
            }
            getline(file, line);
            int correct = answerLetterToIndex(line.back());

            if (currentSubject == "Math") {
                mathQuestions.push_back(questionText);
                mathOptions.push_back(opts);
                mathAnswers.push_back(correct);
            } else if (currentSubject == "Physics") {
                physicsQuestions.push_back(questionText);
                physicsOptions.push_back(opts);
                physicsAnswers.push_back(correct);
            }
        }
    }

    file.close();
}

bool studentSignup() {
    string id, pass;
    cout << "Choose your ID: ";
    cin >> id;
    for (string existing : userIDs) {
        if (existing == id) {
            cout << "ID already exists.\n";
            return false;
        }
    }
    cout << "Set your password: ";
    cin >> pass;
    userIDs.push_back(id);
    userPasswords.push_back(pass);
    cout << "Signup successful! Please login now.\n";
    return true;
}

bool studentLogin(string& name) {
    string id, pass;
    cout << "Enter ID: ";
    cin >> id;
    cout << "Enter Password: ";
    cin >> pass;

    for (int i = 0; i < userIDs.size(); i++) {
        if (userIDs[i] == id && userPasswords[i] == pass) {
            name = id;
            cout << "Login successful. Welcome " << name << "!\n";
            return true;
        }
    }

    cout << "Invalid credentials.\n";
    return false;
}

bool adminLogin() {
    string id, pass;
    cout << "Enter Admin ID: ";
    cin >> id;
    cout << "Enter Admin Password: ";
    cin >> pass;
    if (id == adminID && pass == adminPass) {
        cout << "Admin login successful!\n";
        return true;
    }
    cout << "Invalid admin credentials.\n";
    return false;
}

void takeQuiz(string name, string subject) {
    vector<string>* questions = (subject == "Math") ? &mathQuestions : &physicsQuestions;
    vector<vector<string>>* options = (subject == "Math") ? &mathOptions : &physicsOptions;
    vector<int>* answers = (subject == "Math") ? &mathAnswers : &physicsAnswers;

    int score = 0;
    time_t start = time(nullptr);

    for (int i = 0; i < questions->size(); ++i) {
        cout << "\nQ" << i + 1 << ": " << (*questions)[i] << "\n";
        for (int j = 0; j < 4; ++j)
            cout << j + 1 << ". " << (*options)[i][j] << "\n";

        int ans;
        cout << "Your answer (1-4): ";
        while (!(cin >> ans) || ans < 1 || ans > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again: ";
        }

        if (ans - 1 == (*answers)[i]) score++;
    }

    time_t end = time(nullptr);
    cout << "\nScore: " << score << "/" << questions->size();
    cout << "\nTime Taken: " << (end - start) << " seconds\n";

    resultNames.push_back(name);
    resultSubjects.push_back(subject);
    resultScores.push_back(score);
}

void showLeaderboard() {
    cout << "\n--- Leaderboard ---\n";
    vector<int> indices(resultScores.size());
    for (int i = 0; i < indices.size(); ++i) indices[i] = i;

    sort(indices.begin(), indices.end(), [](int a, int b) {
        return resultScores[a] > resultScores[b];
    });

    for (int i : indices)
        cout << resultNames[i] << " - " << resultSubjects[i]
             << " - Score: " << resultScores[i] << "\n";
}

void adminPanel() {
    int choice;
    do {
        cout << "\n--- Admin Panel ---\n";
        cout << "1. Show Leaderboard\n";
        cout << "2. Logout\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) showLeaderboard();
    } while (choice != 2);
}

void studentPanel(string name) {
    string subject;
    cout << "Choose subject (Math/Physics): ";
    cin >> subject;
    if (subject != "Math" && subject != "Physics") {
        cout << "Invalid subject.\n";
        return;
    }
    takeQuiz(name, subject);
}

int main() {
    loadQuestionsFromFile("questions.txt");

    int mainChoice;
    while (true) {
        cout << "\n=== QUIZ SYSTEM ===\n";
        cout << "1. Student Login\n";
        cout << "2. Student Signup\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "Choose option: ";
        cin >> mainChoice;

        if (mainChoice == 1) {
            string studentName;
            if (studentLogin(studentName))
                studentPanel(studentName);
        } else if (mainChoice == 2) {
            studentSignup();
        } else if (mainChoice == 3) {
            if (adminLogin())
                adminPanel();
        } else if (mainChoice == 4) {
            cout << "Exiting...\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
