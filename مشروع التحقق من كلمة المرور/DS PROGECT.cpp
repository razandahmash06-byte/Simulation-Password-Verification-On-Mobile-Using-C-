#include <iostream>
#include <ctime>
#include <limits>
#include <thread>
#include <chrono>
#include <sstream>
using namespace std;

struct LoginAttempt {
    string password;    
    bool success;
    string timeStr;
};


string getCurrentTimeString() {
    time_t currentTime = time(nullptr);
    tm localTime = *localtime(&currentTime);

    string hour   = (localTime.tm_hour   < 10 ? "0" : "") + to_string(localTime.tm_hour);
    string minute = (localTime.tm_min    < 10 ? "0" : "") + to_string(localTime.tm_min);
    string second = (localTime.tm_sec    < 10 ? "0" : "") + to_string(localTime.tm_sec);

    return hour + ":" + minute + ":" + second;
}


class MyStack {
private:
    static const int MAX_HISTORY = 100;
    LoginAttempt attempts[MAX_HISTORY];
    int start = 0;
    int size = 0;
    int successCount = 0;
    int failCount = 0;

public:
    
    void push(const LoginAttempt& item) {
        if (size >= MAX_HISTORY) {
            cout << "Stack is full! Cannot add more attempts.\n";
            return;
        }

        attempts[size] = item;
        size++;

        if (item.success)
            successCount++;
        else
            failCount++;
    }

   
};


void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {

    string realPass = "12345"; 
    const int numLevels = 3;               
    int levels[numLevels] = {5, 3, 1};     

    int currentLevel = 0;                  
    int triesLeft = levels[currentLevel];  

    MyStack allLevels[numLevels];         

    while (true) {
        cout << "\n--- MENU ---\n";
        cout << "1. Enter Password\n";
        cout << "4. Exit\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;
        if (cin.fail()) { clearInput(); continue; }

        

        if (choice == 4) {
            cout << "Exiting...\n";
            break;
        }

        if (choice == 1) {

            
            if (triesLeft <= 0) {
                currentLevel++;
                if (currentLevel >= numLevels) {
                    cout << "\nToo many failed attempts! Device locked permanently.\n";
                    break;
                }

                cout << "\n[INFO] Moving to level " << currentLevel + 1
                     << " with " << levels[currentLevel] << " attempt(s).\n";

                cout << "Please wait 10 seconds before next level...\n";
                this_thread::sleep_for(chrono::seconds(10));

                triesLeft = levels[currentLevel];
            }

            string pass;
            cout << "\nEnter Password: ";
            cin >> pass;

            bool isCorrect = (pass == realPass);

            
            LoginAttempt attempt = {pass, isCorrect, getCurrentTimeString()};
            allLevels[currentLevel].push(attempt);

            if (isCorrect) {
                cout << "\nCorrect Password! Access Granted.\n";
                break;
            } else {
                triesLeft--;
                cout << "Incorrect! Attempts left: " << triesLeft << "\n";
            }
        }
    }

    return 0;
}
