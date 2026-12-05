#pragma once

#include <string>
#include <vector>
using namespace std;

class StringLib {
public:
  static vector<string> split(string s, string separator) {
    int index = 0;
    vector<string> cells;
    while ((index = s.find(separator)) != string::npos) {
      string cell = s.substr(0, index);
      if (cell != "")
        cells.push_back(cell);
      s.erase(0, index + separator.size());
    }
    string cell = s.substr(0, s.size());
    if (cell != "")
      cells.push_back(cell);

    return cells;
  }

  static string PathOSAdapter(string path) {
#ifdef _WIN32
    for (int i = 0; i < path.size(); i++) {
      if (path[i] == '/')
        path[i] = '\\';
    }
#endif // _WIN32
    return path;
  }
};
