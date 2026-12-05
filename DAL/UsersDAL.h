#pragma once

#include "../utils/StringLib.h"
#include "Trie.h"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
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
  inline static string _usersDatabaseFileDirectory =
      StringLib::PathOSAdapter("./Database/Users.txt");
  inline static string _dataSeparator = "#//#";
  inline static map<int, stUser> _users;
  inline static unordered_map<string, int> _usernamePasswordsPairs;
  inline static Trie trie;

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

  static string _convertUserToLinearString(stUser user) {
    string row = to_string(user.ID) + _dataSeparator + user.Name +
                 _dataSeparator + user.Password; // solve the bug here where i
                                                 // missed to store the username
    for (int i = 0; i < user.FollowingIDs.size(); i++)
      row += _dataSeparator + to_string(user.FollowingIDs[i]);

    return row;
  }

  static void _saveData() {
    fstream file;
    file.open(_usersDatabaseFileDirectory, ios::in);

    if (file.is_open()) {
      for (pair<int, stUser> user : _users) {
        string row = _convertUserToLinearString(user.second);
        file << row << endl;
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

  static bool addUser(stUser user); // user's username must be unique

  static bool update(stUser user);

  static bool followUser(int ID,
                         int followedID); // user can't follow himself or can't
                                          // follow an already followed user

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

  static vector<pair<int, string>> BeginWith(string s) {
    return trie.BeginsWith(s);
  }
};
