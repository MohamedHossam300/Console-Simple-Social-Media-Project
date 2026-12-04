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
  /*
   * construct the setter and getter for all properties
   * Note: _ID and _likes and _UserID is read only
   */

  static Posts PublishPost(int _UserID);

  void save(); // save the updated Post object

  static Posts *Find(int ID);

  static stack<Posts> getAllPosts();

  void AddLike(); // increament the likes by one
};
