#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <conio.h>
#include <cctype>
#include <iomanip>

using namespace std;

struct Question {
    string questionText;
    vector<string> options;
    char correctOption;
};

// Function to display question and take timed input
char askQuestionWithTimer(const Question& q, int timeLimitSeconds) {
    cout << q.questionText << "\n";
    for (int i = 0; i < q.options.size(); i++)
        cout << char('A' + i) << ". " << q.options[i] << "\n";

    cout << "You have " << timeLimitSeconds << " seconds to answer...\n";

    char answer = ' ';
    bool answered = false;

    for (int i = 0; i < timeLimitSeconds * 10; i++) {
        int remainingSec = timeLimitSeconds - (i / 10);
        cout << "\rTime left: " << setw(2) << remainingSec << " seconds  " << flush;

        if (_kbhit()) {
            answer = toupper(_getch());
            answered = true;
            break;
        }
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    cout << "\r                              \r"; // clear line

    if (!answered)
        cout << "Time's up! Moving to next question.\n";

    return answer;
}

// Function to load questions from a text file
vector<Question> loadQuestionsFromFile(const string& filename) {
    ifstream file(filename);
    vector<Question> quiz;
    if (!file) {
        cerr << "Error: Could not open file " << filename << "\n";
        return quiz;
    }

    string line;
    while (getline(file, line)) {
        Question q;
        q.questionText = line;
        q.options.clear();
        for (int i = 0; i < 4; i++) {
            getline(file, line);
            q.options.push_back(line);
        }
        getline(file, line);
        q.correctOption = toupper(line[0]);
        quiz.push_back(q);
    }

    file.close();
    return quiz;
}

// Save score to leaderboard file
void saveToLeaderboard(const string& filename, const string& name, int score, int total) {
    ofstream file(filename, ios::app);
    if (!file) {
        cerr << "Error writing leaderboard.\n";
        return;
    }
    file << name << " - " << score << "/" << total << "\n";
    file.close();
}

// Determine grade based on percentage
string getGrade(float percent) {
    if (percent >= 90) return "A+";
    else if (percent >= 80) return "A";
    else if (percent >= 70) return "B";
    else if (percent >= 60) return "C";
    else if (percent >= 50) return "D";
    else return "F";
}

int main() {
    string name;
    cout << "Enter your name: ";
    getline(cin, name);

    vector<Question> quiz = loadQuestionsFromFile("questions.txt");
    if (quiz.empty()) {
        cout << "No questions loaded. Exiting.\n";
        return 0;
    }

    int score = 0;
    int total = quiz.size();
    int timePerQuestion = 15;
    float negativeMarking = 0.25;

    cout << "\n==== Welcome to the Enhanced Quiz System ====\n";

    for (int i = 0; i < total; i++) {
        cout << "\nQuestion " << i + 1 << ":\n";
        char userAnswer = askQuestionWithTimer(quiz[i], timePerQuestion);

        if (userAnswer == quiz[i].correctOption) {
            cout << "Correct!\n";
            score++;
        } else if (userAnswer != ' ') {
            cout << "Wrong! Correct: " << quiz[i].correctOption << "\n";
            score -= negativeMarking; // deduct
        }
    }

    float percentage = (float(score) / total) * 100;
    string grade = getGrade(percentage);

    cout << "\nQuiz Over! Final Score: " << score << " out of " << total;
    cout << "\nPercentage: " << fixed << setprecision(2) << percentage << "%";
    cout << "\nGrade: " << grade << "\n";

    saveToLeaderboard("leaderboard.txt", name, score, total);

    cout << "Your result has been saved to leaderboard.txt.\n";
    return 0;
}
