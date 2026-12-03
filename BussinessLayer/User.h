#pragma once

#include "../DAL/UsersDAL.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
class User {
private:
  int _ID;
  string _Name, _Username, _Password;
  vector<int> _FollowingIDs;

  User(int ID, string Name, string Username, string Password,
       vector<int> FollowingIDs) {
    _ID = ID;
    _Name = Name;
    _Username = Username;
    _Password = Password;
    _FollowingIDs = FollowingIDs;
  }

  User(UsersDAL::stUser user)
      : User(user.ID, user.Name, user.Username, user.Password,
             user.FollowingIDs) {}

public:
  int ID() { return _ID; }

  string Username() { return _Username; }

  static User *Find(int ID) {
    UsersDAL::stUser currentUser;

    if (UsersDAL::getUserByID(ID, currentUser)) {
      return new User(currentUser);
    } else
      return NULL;
  }

  static vector<vector<pair<int, string>>> RecommendationSystem(int ID) {
    vector<vector<pair<int, string>>> RecommendationVector;
    unordered_map<int, bool> visited;

    queue<pair<User *, int>> qu;

    User *currentUser = Find(ID);

    if (currentUser != NULL) {
      qu.push({currentUser, 0});
      visited[ID] = true;

      while (!qu.empty()) {
        pair<User *, int> currentUser = qu.front();
        qu.pop();

        vector<int> FollowingIDs = currentUser.first->_FollowingIDs;

        User *searchedUser;
        for (int i = 0; i < FollowingIDs.size(); i++) {
          if (!visited[FollowingIDs[i]]) {
            searchedUser = Find(FollowingIDs[i]);
            if (searchedUser != NULL) {
              qu.push({searchedUser, currentUser.second + 1});
              visited[FollowingIDs[i]] = true;

              if (currentUser.second == RecommendationVector.size())
                RecommendationVector.push_back(vector<pair<int, string>>());

              RecommendationVector[currentUser.second].push_back(
                  {searchedUser->ID(), searchedUser->Username()});
            }
          }
        }

        delete currentUser.first;
      }
    }

    return RecommendationVector;
  }
};
