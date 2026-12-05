#pragma once
#include <iostream>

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
  static void HeaderController(string title) {
    /*
     * print the header in this format
     *
     * ########################
     *          Title
     * ########################
     * /
  }

  static int ChoiceController(vector<string> List) {
    /*
     * print choices in this format
     *
     * [1] string 1
     * [2] string 2
     * [3] string 3
     * [4] string 4
     * [5] string 5
     * [6] string 6
     * ...
     * [n] string n
     * Input a Number from 1 ~ n
     * return the input number
     */
  }

  static void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");

#endif // _WIN32
  }

  static void SuspendScreen() {
    std::cout << "Press any key to continue...";
    _WaitForKey();
  }
};
