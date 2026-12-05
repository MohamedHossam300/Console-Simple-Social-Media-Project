#pragma once

#include <stack>
#include <string>
using namespace std;

class Posts {
private:
  int _ID;
  string _postDetails;
  int _likes, _UserID;
  bool is_deleted;

public:
  /*
   * construct the setter and getter for all properties
   * Note: _ID and _likes and _UserID is read only
   */

  static Posts PublishPost(int _UserID, string postContent);

  bool EditPost(string newPostContent);

  void save(); // save the updated Post object

  void deletePost();

  void AddLike(); // increament the likes by one

  static Posts *Find(int ID);

  static stack<Posts> getAllPosts();

  static stack<Posts> getPostsByUserID(int UserID);

  static stack<Posts>
  search(string s); // use the search engine to return a stack of result posts
};
