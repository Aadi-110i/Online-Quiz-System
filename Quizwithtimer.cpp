// #include <iostream> 
// #include <string>  //for managing data
// #include <vector>
// #include <thread>  //for timing
// #include <chrono>  //for timing
// #include <conio.h>  //for non blocking input detection

// using namespace std;

// struct Question {
//     string questionText;
//     vector<string> options;
//     char correctOption;
// };

// char askQuestionWithTimer(const Question& q, int timeLimitSeconds) {
//     cout << q.questionText << "\n";
//     for (int i = 0; i < q.options.size(); i++)
//         cout << char('A' + i) << ". " << q.options[i] << "\n";

//     cout << "You have " << timeLimitSeconds << " seconds to answer...\n";
//     char answer = ' ';
//     bool answered = false;

//     for (int i = 0; i < timeLimitSeconds * 10; i++) {
//         if (_kbhit()) {  //<conio.h> library function
//             answer = toupper(_getch());
//             answered = true;
//             break;
//         }
//         std::this_thread::sleep_for(std::chrono::milliseconds(100));
//     }

//     if (!answered)
//         cout << "Time's up! Moving to next question.\n";
//     return answer;
// }

// int main() {
//     vector<Question> quiz = {
//         {"What is the capital of France?",
//          {"Berlin", "Madrid", "Paris", "Rome"},
//          'C'},
//         {"Which planet is known as the Red Planet?",
//          {"Earth", "Mars", "Jupiter", "Venus"},
//          'B'},
//         {"Who wrote 'Romeo and Juliet'?",
//          {"Shakespeare", "Dickens", "Wordsworth", "Poe"},
//          'A'},
//         {"What is 9 x 9?", {"81", "72", "99", "108"}, 'A'}
//     };

//     int score = 0;
//     int total = quiz.size();
//     int timePerQuestion = 15;

//     cout << "==== Welcome to Online Quiz System ====\n";

//     for (int i = 0; i < total; i++) {
//         cout << "\nQuestion " << i + 1 << ":\n";
//         char userAnswer = askQuestionWithTimer(quiz[i], timePerQuestion);
//         if (userAnswer == quiz[i].correctOption) {
//             cout << "Correct!\n";
//             score++;
//         } else if (userAnswer != ' ') {
//             cout << "Wrong! Correct: " << quiz[i].correctOption << "\n";
//         }
//     }

//     cout << "\nQuiz Over! Your Score: " << score << " out of " << total << "\n";
//     return 0;
// }







#include <iostream>         // for input/output operations
#include <string>       // for managing strings (question text, options)
#include <vector>       // for dynamic arrays to store questions and options
#include <thread>         // for introducing delays in the timer
#include <chrono>       // for measuring elapsed time
#include <cctype>       // for toupper() to handle case-insensitive input

using namespace std;

struct Question {
    string questionText;         // Stores the question text
    vector<string> options;     // Stores multiple-choice options 
    char correctOption;         // Stores the correct answer 
};


char askQuestionWithTimer(const Question& q, int timeLimitSeconds) {
    
    cout << q.questionText << "\n";
    for (size_t i = 0; i < q.options.size(); i++) {  
        cout << char('A' + i) << ". " << q.options[i] << "\n";  
    }
    cout << "You have " << timeLimitSeconds << " seconds to answer...\n";  

    char answer = ' ';              
    bool answered = false;      
    string userInput;           
    auto start = chrono::steady_clock::now();   // timer started

    
    while (!answered) {
        auto now = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::seconds>(now - start).count();
        int remainingTime = timeLimitSeconds - elapsed;

        // display remaining time 
        cout << "\rTime remaining: " << remainingTime << "s  Enter answer (A-D): ";
        cout.flush();                 //  immediately displays the output

        // input wihtout blocking input , will not wait till the user will input
        if (cin.peek() != EOF) {    //end of file  //check if the input is available
            cin >> userInput;
            if (!userInput.empty()) {
                answer = toupper(userInput[0]);   
                
                if (answer >= 'A' && answer < 'A' + static_cast<char>(q.options.size())) {
                    answered = true;
                } else {
                    cout << "\nInvalid input! Please enter A, B, C, or D.\n";
                    cin.clear();     //clears any error flags
                    cin.ignore(10000, '\n');    //it will clear the input buffer ,discards upto 10000 chars unitl a new line is found
                }
            }
        }

        // Break if time is up
        if (elapsed >= timeLimitSeconds) {
            break;
        }

        this_thread::sleep_for(chrono::milliseconds(100)); // Small delay to reduce CPU usage
    }

    // Provide feedback based on whether an answer was given
    if (!answered) {
        cout << "\nTime's up! Moving to next question.\n";
    } else {
        // cout << "\nYou selected: " << answer << "\n";
    }

    return answer; 
}

int main() {
    
    vector<Question> quiz = {
        {
            "What is the capital of France?",
            {"Berlin", "Madrid", "Paris", "Rome"},
            'C'
        },
        {
            "Which planet is known as the Red Planet?",
            {"Earth", "Mars", "Jupiter", "Venus"},
            'B'
        },
        {
            "Who wrote 'Romeo and Juliet'?",
            {"Shakespeare", "Dickens", "Wordsworth", "Poe"},
            'A'
        },
        {
            "What is 9 x 9?",
            {"81", "72", "99", "108"},
            'A'
        }
    };

    int score = 0;     // tracks the number of correct answers
    int total = quiz.size();             // total number of questions
    int timePerQuestion = 15;       // time limit per question (seconds)

    
    cout << "====> Welcome to Online Quiz System <====\n";
    cout << "Answer each question by entering A, B, C, or D \n";
    cout << "You have " << timePerQuestion << " seconds per question.\n";
    cout << "Press Enter to start...";
    cin.get(); 

   
    for (int i = 0; i < total; i++) {
        cout << "\nQuestion " << i + 1 << " of " << total << ":\n";
        char userAnswer = askQuestionWithTimer(quiz[i], timePerQuestion);

        // imidiataly update scores
        if (userAnswer == quiz[i].correctOption) {
            cout << "Correct!\n";
            score++;
        } else if (userAnswer != ' ') {
            cout << "Wrong! Correct answer: " << quiz[i].correctOption << "\n";
        }
        cout << "Current score: " << score << "/" << (i + 1) << "\n";

        // clear input buffer for the next question
        cin.clear();    //clear errors flags
        cin.ignore(10000, '\n');
        this_thread::sleep_for(chrono::seconds(1)); // brief pause between questions
    }

    
    cout << "\n====> Quiz Over <====\n";
    cout << "Final Score: " << score << " out of " << total << "\n";
    double percentage = (static_cast<double>(score) / total) * 100;  //type conversion
    cout << "Percentage: " << percentage << "%\n";

    
    if (percentage >= 80) {
        cout << "Excellent performance!\n";
    } else if (percentage >= 50) {
        cout << "Good effort!\n";
    } else {
        cout << "Keep practicing!\n";
    }

    return 0;
}