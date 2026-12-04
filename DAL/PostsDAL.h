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
    bool is_deleted = false;
  };

private:
  static void
  _SaveChanges(); // save changes in database like delete and Update Posts

public:
  static void AddPost(stPost post);

  static void UpdatePost(stPost post); // the function get the new post info
                                       // like new post content or likes updates

  static bool Find(int ID, stPost &post);

  static void DeletePost(int ID);

  static stack<stPost> getAllPosts();
};
