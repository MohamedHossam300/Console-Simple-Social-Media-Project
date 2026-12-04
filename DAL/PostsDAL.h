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
  static void AddPost(stPost post);

  static void UpdatePost(stPost post); // the function get the new post info
                                       // like new post content or likes updates

  static bool Find(int ID, stPost &post);

  static stack<stPost> getAllPosts();
};
