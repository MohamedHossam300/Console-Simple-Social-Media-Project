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
  static void WaitForKey() {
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
  static void HeaderController(string title) {}

  static int ChoiceController(vector<string> List) {}

public:
  static void SuspendScreen() {
    std::cout << "Press any key to continue...";
    WaitForKey();
  }
};
