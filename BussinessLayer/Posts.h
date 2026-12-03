#pragma once

#include <stack>
#include <string>
using namespace std;

class Posts {
private:
  int _ID;
  string _postDetails;
  int _likes, _UserID;

public:
  static stack<Posts> getAllPosts() {}

  void AddLike() {}
};
