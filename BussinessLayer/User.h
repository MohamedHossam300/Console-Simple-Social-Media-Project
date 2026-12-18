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

  string Name() const { return _Name; }

  vector<int> FollowingIDs() const { return _FollowingIDs; }

  void setName(string Name) {
    if (!Name.empty()) {
      _Name = Name;
    }
  }

  bool setPassword(string oldPassword, string newPassword) {
    if (oldPassword == _Password && !newPassword.empty()) {
      _Password = newPassword;
      return true;
    }
    return false;
  }

  static User AddUser(string Name, string Username, string Password) {
    UsersDAL::stUser newUser;
    newUser.Name = Name;
    newUser.Username = Username;
    newUser.Password = Password;

    newUser.ID = UsersDAL::addUser(Name, Username, Password);

    return User(newUser);
  }

  bool Save() {
    UsersDAL::stUser currentUser;
    currentUser.ID = _ID;
    currentUser.Name = _Name;
    currentUser.Username = _Username;
    currentUser.Password = _Password;
    currentUser.FollowingIDs = _FollowingIDs;

    return UsersDAL::update(currentUser);
  }

  bool followUser(int ID) {
    if (ID == _ID) {
      return false;
    }

    for (int followedID : _FollowingIDs) {
      if (followedID == ID) {
        return false;
      }
    }

    if (UsersDAL::followUser(_ID, ID)) {
      _FollowingIDs.push_back(ID);
      return true;
    }

    return false;
  }
  static vector<pair<int, string>> UserBeginWith(string s) {
    return UsersDAL::BeginWith(s);
  }

  static bool IsExists(string Username, string password) {
    return UsersDAL::IsExists(Username, password);
  }

  // for the following funcions you must use the funcions in Posts class. Don't
  // build it again
  stack<Posts> getUserPosts() { return Posts::getPostsByUserID(_ID); }

  Posts PublishPost(string postContent) {
    return Posts::PublishPost(_ID, postContent);
  }

  bool EditPost(Posts &post, string newPostContent) {
    if (post.getUserID() != _ID) {
      return false;
    }
    return post.EditPost(newPostContent);
  }

  void DeletePost(Posts &post) {
    if (post.getUserID() != _ID) {
      return;
    }
    post.deletePost();
  }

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
