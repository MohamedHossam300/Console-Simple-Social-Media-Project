#pragma once

#include "../DAL/UsersDAL.h"
#include "./Posts.h"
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

  /*
   * complete the getter and setter
   * Note: ID, _FollowingIDs are read only
   *       And the setter of password must checks that the old password that
   *       entered is correct and accepts the new password parameter
   */

  static User AddUser(string Name, string Username, string Password);

  bool Save(); // save the updates of this object

  bool followUser(int ID); // user can't follow himself or can't follow

  static vector<pair<int, string>> UserBeginWith(string s);

  // for the following funcions you must use the funcions in Posts class. Don't
  // build it again
  stack<Posts> getUserPosts();

  Posts PublishPost(string postContent);

  bool EditPost(Posts &post,
                string newPostContent); // the publisher is the only one that
                                        // able to edit the post

  void DeletePost(Posts &post); // the publisher is the only one that
                                // able to delete the post

  static bool IsExists(string Username, string password);

  static User *Find(int ID) {
    UsersDAL::stUser currentUser;

    if (UsersDAL::getUserByID(ID, currentUser)) {
      return new User(currentUser);
    } else
      return NULL;
  }

  vector<vector<pair<int, string>>> RecommendUsers() {
    vector<vector<pair<int, string>>> RecommendationVector;
    unordered_map<int, bool> visited;

    queue<pair<User *, int>> qu;

    User *currentUser = Find(this->ID());

    if (currentUser != NULL) {
      qu.push({currentUser, 0});
      visited[this->ID()] = true;

      while (!qu.empty()) {
        pair<User *, int> currentUser = qu.front();
        qu.pop();

        if (currentUser.second == 5)
          break;

        const vector<int> &FollowingIDs = currentUser.first->_FollowingIDs;

        User *searchedUser;
        for (int i = 0; i < FollowingIDs.size(); i++) {
          if (!visited[FollowingIDs[i]]) {
            searchedUser = Find(FollowingIDs[i]);
            if (searchedUser != NULL) {
              qu.push({searchedUser, currentUser.second + 1});
              visited[FollowingIDs[i]] = true;

              if (currentUser.second == RecommendationVector.size() + 1)
                RecommendationVector.push_back(vector<pair<int, string>>());

              if (currentUser.second != 0)
                RecommendationVector[currentUser.second - 1].push_back(
                    {searchedUser->ID(), searchedUser->Username()});
            }
          }
        }

        delete currentUser.first;
      }
    }

    return RecommendationVector;
  }

  unordered_map<int, int> UsersCloseness() {
    unordered_map<int, int> UsersClosenessMap;
    unordered_map<int, bool> visited;

    queue<pair<User *, int>> qu;

    User *currentUser = Find(this->ID());

    if (currentUser != NULL) {
      qu.push({currentUser, 0});
      visited[this->ID()] = true;
      UsersClosenessMap[this->ID()] = -1;

      while (!qu.empty()) {
        pair<User *, int> currentUser = qu.front();
        qu.pop();

        if (currentUser.second == 3)
          continue;

        const vector<int> &FollowingIDs = currentUser.first->_FollowingIDs;

        User *searchedUser;
        for (int i = 0; i < FollowingIDs.size(); i++) {
          if (!visited[FollowingIDs[i]]) {
            searchedUser = Find(FollowingIDs[i]);
            if (searchedUser != NULL) {
              qu.push({searchedUser, currentUser.second + 1});
              visited[FollowingIDs[i]] = true;

              UsersClosenessMap[searchedUser->ID()] = currentUser.second + 1;
            }
          }
        }

        delete currentUser.first;
      }
    }

    return UsersClosenessMap;
  }
};
