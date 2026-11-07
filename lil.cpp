#include <iostream>
#include <vector>
#include <random>

using namespace std;

vector<int> num = {10, 50 ,100};

int getRandomNumber() {
    static random_device randomDevice;
    static mt19937 generator(randomDevice());
    uniform_int_distribution<int> distribution(
        0,
        static_cast<int>(num.size()) - 1
    );

    int index = distribution(generator);

    return num[index];
}

string pname;
int lvl;
int count = 0;
int lead = 0;
int stage = 2;

void showLeaderboard() {
    cout << "\nLEADERBOARD\n";
    cout << pname << " " << lead << endl;
    cout << "=============\n\n";
}

void pressEnterToContinue() {
    cout << "\nPress ENTER to continue...";
    cin.ignore();
    cin.get();
}

int main() {
    cout << "Enter your stupid name ";
    cin >> pname;

    cout << R"(
Choose lvl:

1. number from 1 to 10
2. number from 1 to 50
3. number from 1 to 100

)";
    cout << "Your choose:";
    cin >> lvl;

    int max_num = 10;
    if (lvl == 1) {
        max_num = 10;
        stage = 2;
    } else if (lvl == 2) {
        max_num = 50;
        stage = 5;
    } else if (lvl == 3) {
        max_num = 100;
        stage = 10;
    }
    num.clear();
    for (int i = 0; i < max_num; i++) {
        num.push_back(i + 1);
    }

    string playAgain = "yes";
    while (playAgain == "yes") {
        int comp = getRandomNumber();
        cout << comp;
        cout << "\nI guessed a number from 1 to "<< max_num << ". Try to guess it!\n";
        cout << "======REMEMBE:=======\n";
        cout << "You have FIVE attempts!\n";
        cout << "You lose 10 points for each incorrect attempt; if you run out of attempts, you lose 50 points!";
        cout << "\n=====================\n\n";
        int player;
        while (player != comp) {
            count += 1;
            cout << "Enter an number from 1 to " << max_num << "\n";
            cin >> player;

            if (player > comp) {
                if (player + stage == comp || player - stage == comp) {
                    cout << "SO SO SO BLIZKO" << endl;
                }
                cout << "The secret num is smaller\n";
                cout << "you lose 10 points" << endl;
                lead -= 10;
            } else if (player < comp) {
                if (player + stage == comp || player - stage == comp) {
                    cout << "SO SO SO BLIZKO" << endl;
                }
                cout << "The secret num is largest\n";
                cout << "you lose 10 points" << endl;
                lead -= 10;
            } else {
                lead += 100;
                showLeaderboard();
                cout << "Congratulations " << pname << ", you gussed the number " << comp << endl;

                cout << "NICE, you win 100 points!" << endl;
                cout << "Number of attempts: " << count << endl;
            }
            if (count >= 5) {
                lead -= 50;
                showLeaderboard();
                cout << "AHHAHAHAHAH EBAT LOX\n";
                cout << "UNLUCK, you lose 50 points" << endl;
                break;
            } else {
                cout << "U TYA OSTALOS " << 5 - count << " popit`" << endl;
            }
        }

        pressEnterToContinue();

        playAgain = " ";
        while (playAgain != "yes") {
            cout << "play Again(yes/no)\n";
            string answer;
            cin >> answer;
            for (char& character : answer) {
                character = static_cast<char>(
                    tolower(static_cast<unsigned char>(character)));
            }
            playAgain = answer;

            if (playAgain == "no") {
                cout << "SPASIBO " << pname << endl;
                break;
            }
        }
        count = 0;
    }
    cout << "\nFinally Score";
    showLeaderboard();

    cout << "\nPress ENTER for exit...";
    cin.ignore();
    cin.get();
    return 0;
}