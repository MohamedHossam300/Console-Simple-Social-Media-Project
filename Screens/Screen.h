#pragma once
#include <iostream>
#include <limits>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#include <string>
#include <vector>
using namespace std;
class Screen {
private:
  static void _WaitForKey() {
#ifdef _WIN32
    _getch();
#else
    termios oldSettings, newSettings;

    tcgetattr(STDIN_FILENO, &oldSettings);
    newSettings = oldSettings;

    newSettings.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    std::cin.get();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
#endif
  }

protected:
  static string ReadString() {
    string s;
    getline(cin >> ws, s);

    return s;
  }

  static void HeaderController(string title) {
    const int width = 24;
    const string border(width, '#');
    const int titleLength = static_cast<int>(title.length());
    const int padding = (titleLength < width) ? (width - titleLength) / 2 : 0;

    cout << border << '\n'
         << string(padding, ' ') << title << '\n'
         << border << '\n';
  }

  static int ChoiceController(vector<string> List) {
    if (List.empty()) {
      return 0;
    }

    const int n = List.size();
    for (int i = 0; i < n; ++i) {
      cout << '[' << (i + 1) << "] " << List[i] << '\n';
    }

    int choice = 0;
    while (true) {
      cout << "Input a Number from 1 ~ " << n << ": ";
      if (cin >> choice && choice >= 1 && choice <= n) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return choice;
      }

      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "Invalid input. Please enter a number from 1 ~ " << n << ".\n";
    }
  }

  static void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");

#endif
  }

  static void SuspendScreen() {
    std::cout << "Press any key to continue...";
    _WaitForKey();
  }
};
