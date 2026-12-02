#pragma once

#include "../utils/StringLib.h"
#include <fstream>
#include <map>
#include <unordered_map>
#include <vector>
using namespace std;
class UsersDAL {
public:
  struct stUser {
    int ID;
    string Name, Username, Password;
    vector<int> FollowingIDs;
  };

private:
  inline static string _usersDatabaseFileDirectory = "../Database/Users.txt";
  inline static string _dataSeparator = "#//#";
  static map<int, stUser> _users;
  static unordered_map<string, int> _usernamePasswordsPairs;

  static void _LoadData() {
    fstream file;
    file.open(_usersDatabaseFileDirectory, ios::in);

    if (file.is_open()) {
      string line;

      while (getline(file, line)) {
        stUser tempUser;
        vector<string> cells = StringLib::split(line, _dataSeparator);

        tempUser = {stoi(cells[0]), cells[1], cells[2], cells[3]};

        for (int i = 4; i < cells.size(); i++) {
          tempUser.FollowingIDs.push_back(stoi(cells[i]));
        }

        _usernamePasswordsPairs[tempUser.Username] = tempUser.ID;
        _users[tempUser.ID] = tempUser;
      }

      file.close();
    }
  }

public:
  static void DatabaseInit() { _LoadData(); }

  static bool getUserByID(int id, stUser &foundUser) {
    auto it = _users.find(id);

    if (it == _users.end())
      return false;

    else {
      foundUser = it->second;
      return true;
    }
  }

  static int IsExists(string Username, string Password) {
    int ID = _usernamePasswordsPairs[Username];

    if (ID == 0)
      return -1;

    stUser searchedUser = _users[ID];
    if (searchedUser.Password == Password)
      return searchedUser.ID;
    else
      return -1;
  }
};
