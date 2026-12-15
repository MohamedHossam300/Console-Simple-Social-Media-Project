#pragma once

#include "../utils/StringLib.h"
#include <exception>
#include <filesystem>
#include <fstream>
#include <map>
#include <stack>
#include <string>
#include <vector>

using namespace std;
class PostsDAL {
public:
  struct stPost {
    int ID = 0;
    string postDetails;
    int likes = 0, UserID = 0;
    bool is_deleted = false;
  };

private:
  inline static string _postsDatabaseFileDirectory =
      StringLib::PathOSAdapter("./Database/Posts.txt");
  inline static string _dataSeparator = "#//#";

  inline static map<int, stPost> _posts;

  static int GeneratePostID() {

    if (_posts.empty())
      return 1;

    return _posts.rbegin()->first + 1;
  }

  // One validation function used by AddPost and UpdatePost
  static bool _IsValid(const stPost &post) {

    if (post.likes < 0 || post.UserID <= 0)
      return false;

    if (post.postDetails.empty())
      return false;

    if (post.postDetails.find(_dataSeparator) != string::npos)
      return false;

    return true;
  }

  // Turn \ and line breaks into text so each post stays on one line in the file
  static string _Escape(const string &text) {

    string result;
    result.reserve(text.size());

    for (char c : text) {

      if (c == '\\')
        result += "\\\\";
      else if (c == '\n')
        result += "\\n";
      else if (c == '\r')
        result += "\\r";
      else
        result += c;
    }

    return result;
  }

  // Reverse of _Escape
  static string _Unescape(const string &text) {

    string result;
    result.reserve(text.size());

    for (size_t i = 0; i < text.size(); i++) {

      if (text[i] == '\\' && i + 1 < text.size()) {

        char next = text[i + 1];

        if (next == '\\') {
          result += '\\';
          i++;
          continue;
        }

        if (next == 'n') {
          result += '\n';
          i++;
          continue;
        }

        if (next == 'r') {
          result += '\r';
          i++;
          continue;
        }
      }

      result += text[i];
    }

    return result;
  }

  static void _LoadData() {

    try {
      filesystem::create_directories("./Database");
    } catch (const filesystem::filesystem_error &) {
      return;
    }

    ifstream file(_postsDatabaseFileDirectory);

    if (!file.is_open()) {
      ofstream createFile(_postsDatabaseFileDirectory);
      createFile.close();
      return;
    }

    string line;

    while (getline(file, line)) {

      if (line.empty())
        continue;

      try {

        vector<string> fields;

        size_t start = 0;
        size_t pos;

        while ((pos = line.find(_dataSeparator, start)) != string::npos) {

          fields.push_back(line.substr(start, pos - start));

          start = pos + _dataSeparator.length();
        }

        fields.push_back(line.substr(start));

        if (fields.size() < 4 || fields.size() > 5)
          continue;

        stPost post;

        size_t numberOfCharacters;

        post.ID = stoi(fields[0], &numberOfCharacters);

        if (numberOfCharacters != fields[0].length())
          continue;

        post.postDetails = _Unescape(fields[1]);

        post.likes = stoi(fields[2], &numberOfCharacters);

        if (numberOfCharacters != fields[2].length())
          continue;

        post.UserID = stoi(fields[3], &numberOfCharacters);

        if (numberOfCharacters != fields[3].length())
          continue;

        // Validate numeric values
        if (post.ID <= 0 || post.likes < 0 || post.UserID <= 0)
          continue;

        // Validate is_deleted value
        if (fields.size() == 5) {

          if (fields[4] == "1" || fields[4] == "true")
            post.is_deleted = true;

          else if (fields[4] == "0" || fields[4] == "false")
            post.is_deleted = false;

          else
            continue;
        } else {
          post.is_deleted = false;
        }

        _posts[post.ID] = post;
      } catch (const exception &) {
        continue;
      }
    }

    file.close();
  }

  // Save all posts directly to the database file
  static void _SaveChanges() {

    ofstream file(_postsDatabaseFileDirectory);

    if (!file.is_open())
      return;

    for (const auto &item : _posts) {

      const stPost &post = item.second;

      file << post.ID << _dataSeparator << _Escape(post.postDetails)
           << _dataSeparator << post.likes << _dataSeparator << post.UserID
           << _dataSeparator << (post.is_deleted ? 1 : 0) << '\n';
    }

    file.close();
  }

public:
  static void DatabaseInit() {
    _posts.clear();
    _LoadData();
  }

  // Add new active post
  static int AddPost(stPost post) {

    if (!_IsValid(post))
      return 0;

    int newID = GeneratePostID();

    post.ID = newID;
    post.is_deleted = false;

    _posts[newID] = post;

    _SaveChanges();

    return newID;
  }

  // Update only existing active posts (only content and likes can change)
  static void UpdatePost(stPost post) {

    if (post.ID <= 0 || !_IsValid(post))
      return;

    auto it = _posts.find(post.ID);

    if (it == _posts.end())
      return;

    if (it->second.is_deleted || post.is_deleted)
      return;

    it->second.postDetails = post.postDetails;
    it->second.likes = post.likes;

    _SaveChanges();
  }

  // Find active post only
  static bool Find(int ID, stPost &post) {

    auto it = _posts.find(ID);

    if (it == _posts.end() || it->second.is_deleted)
      return false;

    post = it->second;

    return true;
  }

  // Soft delete active post only
  static void DeletePost(int ID) {

    auto it = _posts.find(ID);

    if (it == _posts.end() || it->second.is_deleted)
      return;

    it->second.is_deleted = true;

    _SaveChanges();
  }

  // Return active posts only
  static stack<stPost> getAllPosts() {

    stack<stPost> postsStack;

    for (const auto &item : _posts) {

      if (!item.second.is_deleted) {
        postsStack.push(item.second);
      }
    }

    return postsStack;
  }

  // Return active posts of a specific user only
  static stack<stPost> getPostsByUserID(int UserID) {

    stack<stPost> postsStack;

    for (const auto &item : _posts) {

      if (item.second.UserID == UserID && !item.second.is_deleted) {

        postsStack.push(item.second);
      }
    }

    return postsStack;
  }
};
