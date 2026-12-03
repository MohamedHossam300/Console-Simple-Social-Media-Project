#pragma once

#include <stack>
#include <string>
using namespace std;
class PostsDAL {
public:
  struct stPost {
    int ID;
    string postDetails;
    int likes, UserID;
  };

public:
  static void AddPost(stPost post) {}

  static stack<stPost> getAllPosts() {}
};
