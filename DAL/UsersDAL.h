#pragma once

#include "../utils/StringLib.h"
#include "Trie.h"

#include <algorithm>
#include <fstream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

class UsersDAL {
public:
  struct stUser {
    int ID;
    std::string Name, Username, Password;
    std::vector<int> FollowingIDs;
  };

private:
  inline static std::string _usersDatabaseFileDirectory =
      StringLib::PathOSAdapter("./Database/Users.txt");

  inline static const std::string _dataSeparator = "#//#";

  inline static std::map<int, stUser> _users;
  inline static std::unordered_map<std::string, int> _usernameToID;
  inline static Trie trie;

  // Prevents separator or newline characters from corrupting the row format.
  static bool _isSafeField(const std::string &s) {
    return s.find(_dataSeparator) == std::string::npos &&
           s.find('\n') == std::string::npos &&
           s.find('\r') == std::string::npos;
  }

  static void _LoadData() {
    std::ifstream file(_usersDatabaseFileDirectory);

    if (!file.is_open())
      return;

    _users.clear();
    _usernameToID.clear();
    trie.clear(); // REQUIRES: void clear() in Trie.h

    std::string line;

    while (std::getline(file, line)) {
      std::vector<std::string> cells = StringLib::split(line, _dataSeparator);

      if (cells.size() < 4)
        continue;

      try {
        stUser tempUser{std::stoi(cells[0]), cells[1], cells[2], cells[3],
                        std::vector<int>()};

        for (size_t i = 4; i < cells.size(); i++) {
          tempUser.FollowingIDs.push_back(std::stoi(cells[i]));
        }

        // Guard against duplicate rows in a corrupted/edited file.
        if (_users.count(tempUser.ID) || _usernameToID.count(tempUser.Username))
          continue;

        _usernameToID[tempUser.Username] = tempUser.ID;
        trie.insert(tempUser.Username, tempUser.ID);
        _users[tempUser.ID] = std::move(tempUser);
      } catch (
          const std::exception &) // std::invalid_argument or std::out_of_range
      {
        continue;
      }
    }
  }

  static std::string _convertUserToLinearString(const stUser &user) {
    std::string row = std::to_string(user.ID) + _dataSeparator + user.Name +
                      _dataSeparator + user.Username + _dataSeparator +
                      user.Password;

    for (int ID : user.FollowingIDs) {
      row += _dataSeparator + std::to_string(ID);
    }

    return row;
  }

  static bool _saveData() {
    std::ofstream file(_usersDatabaseFileDirectory,
                       std::ios::out | std::ios::trunc);

    if (!file.is_open())
      return false;

    for (const auto &entry : _users) //[id,user]
    {
      file << _convertUserToLinearString(entry.second) << '\n';
    }

    return file.good();
  }

public:
  static void DatabaseInit() { _LoadData(); }

  // Returns the new user's ID, or -1 on invalid input,
  // duplicate username, or storage failure.
  static int addUser(const std::string &Name, const std::string &Username,
                     const std::string &Password) {
    if (Name.empty() || Username.empty() || Password.empty())
      return -1; // Emptiness

    if (!_isSafeField(Name) || !_isSafeField(Username) ||
        !_isSafeField(Password))
      return -1; // Doesn't corrupt

    if (_usernameToID.find(Username) != _usernameToID.end())
      return -1; // Isn't duplicated

    int ID = _users.empty() ? 1 : _users.rbegin()->first + 1;

    stUser newUser{ID, Name, Username, Password, {}};

    _users[ID] = newUser;
    _usernameToID[Username] = ID;

    if (!_saveData()) {
      _usernameToID.erase(Username);
      _users.erase(ID);
      return -1;
    }

    trie.insert(Username, ID);
    return ID;
  }

  static bool update(const stUser &user) {
    auto userIt = _users.find(user.ID);

    if (userIt == _users.end())
      return false;

    if (user.Username != userIt->second.Username)
      return false;

    if (!_isSafeField(user.Name) || !_isSafeField(user.Password))
      return false;

    const std::string oldName = userIt->second.Name;
    const std::string oldPassword = userIt->second.Password;

    userIt->second.Name = user.Name;
    userIt->second.Password = user.Password;

    if (!_saveData()) {
      userIt->second.Name = oldName;
      userIt->second.Password = oldPassword;
      return false;
    }

    return true;
  }

  static bool getUserByID(int ID, stUser &foundUser) {
    auto it = _users.find(ID);

    if (it == _users.end())
      return false;

    foundUser = it->second;
    return true;
  }

  static bool getUserByUsername(const std::string &Username,
                                stUser &foundUser) {
    auto idIt = _usernameToID.find(Username);

    if (idIt == _usernameToID.end())
      return false;

    return getUserByID(idIt->second, foundUser);
  }

  static bool UsernameExists(const std::string &Username) {
    return _usernameToID.find(Username) != _usernameToID.end();
  }

  static bool followUser(int followerID, int targetID) {
    //  No self-follow
    if (followerID == targetID)
      return false;

    //  Is follower exists?
    auto followerIt = _users.find(followerID);
    if (followerIt == _users.end())
      return false;

    //  Is target exists?
    if (_users.find(targetID) == _users.end())
      return false;

    //  No duplicate follow
    auto &following = followerIt->second.FollowingIDs;
    if (std::find(following.begin(), following.end(), targetID) !=
        following.end())
      return false;

    following.push_back(targetID);

    if (!_saveData()) {
      following.pop_back();
      return false;
    }

    return true;
  }

  static bool IsExists(const std::string &Username,
                       const std::string &Password) {
    stUser foundUser;

    if (!getUserByUsername(Username, foundUser))
      return false;

    return foundUser.Password == Password;
  }

  static std::vector<std::pair<int, std::string>>
  BeginWith(const std::string &prefix) {
    return trie.BeginsWith(prefix);
  }
};
