#pragma once

#include "../DAL/PostsDAL.h"
#include "../SearchEngine.h"
#include <stack>
#include <string>
#include <vector>
using namespace std;

class Posts {
private:
  enum enMode { AddNewMode = 0, UpdateMode = 1 };

  enMode _Mode;
  int _ID;
  string _postDetails;
  int _likes, _UserID;
  bool is_deleted;

  PostsDAL::stPost _toStPost() const {
    PostsDAL::stPost st;
    st.ID = _ID;
    st.postDetails = _postDetails;
    st.likes = _likes;
    st.UserID = _UserID;
    st.is_deleted = is_deleted;
    return st;
  }

  explicit Posts(PostsDAL::stPost post) {
    _Mode = UpdateMode;
    _ID = post.ID;
    _postDetails = post.postDetails;
    _likes = post.likes;
    _UserID = post.UserID;
    is_deleted = post.is_deleted;
  }

  Posts(enMode Mode, int ID, int UserID, string postDetails, int likes,
        bool deleted) {
    _Mode = Mode;
    _ID = ID;
    _UserID = UserID;
    _postDetails = postDetails;
    _likes = likes;
    is_deleted = deleted;
  }

  static stack<Posts> _convertDalStack(stack<PostsDAL::stPost> &dalPosts) {
    vector<PostsDAL::stPost> temp;
    while (!dalPosts.empty()) {
      if (!dalPosts.top().is_deleted) {
        temp.push_back(dalPosts.top());
      }
      dalPosts.pop();
    }

    stack<Posts> activePosts;
    for (int i = (int)temp.size() - 1; i >= 0; i--) {
      activePosts.push(Posts(temp[i]));
    }
    return activePosts;
  }

public:
  Posts() {
    _Mode = AddNewMode;
    _ID = 0;
    _UserID = 0;
    _postDetails = "";
    _likes = 0;
    is_deleted = false;
  }

  // Getters & Setters (_ID, _likes, _UserID are Read-Only)
  int getID() const { return _ID; }
  int getLikes() const { return _likes; }
  int getUserID() const { return _UserID; }

  string getPostDetails() const { return _postDetails; }
  void setPostDetails(string postDetails) { _postDetails = postDetails; }

  bool getIsDeleted() const { return is_deleted; }

  static Posts PublishPost(int _UserID, string postContent) {
    if (postContent.empty()) {
      return Posts();
    }
    Posts newPost(AddNewMode, 0, _UserID, postContent, 0, false);
    newPost.save();
    return newPost;
  }

  bool EditPost(string newPostContent) {
    if (is_deleted || newPostContent.empty()) {
      return false;
    }
    _postDetails = newPostContent;
    save();
    return true;
  }

  void save() {
    if (_Mode == AddNewMode) {
      _ID = PostsDAL::AddPost(_toStPost());
      _Mode = UpdateMode;
    } else {
      PostsDAL::UpdatePost(_toStPost());
    }
  }

  void deletePost() {
    if (_Mode == AddNewMode || is_deleted)
      return;

    is_deleted = true;
    PostsDAL::DeletePost(_ID);
  }

  void AddLike() {
    if (!is_deleted) {
      _likes++;
      save();
    }
  }

  static Posts *Find(int ID) {
    PostsDAL::stPost currentPost;
    if (PostsDAL::Find(ID, currentPost) && !currentPost.is_deleted) {
      return new Posts(currentPost);
    }
    return nullptr;
  }

  static stack<Posts> getAllPosts() {
    stack<PostsDAL::stPost> dalPosts = PostsDAL::getAllPosts();
    return _convertDalStack(dalPosts);
  }

  static stack<Posts> getPostsByUserID(int UserID) {
    stack<PostsDAL::stPost> dalPosts = PostsDAL::getPostsByUserID(UserID);
    return _convertDalStack(dalPosts);
  }

  static stack<Posts> search(string s) {
    SearchEngine engine;
    engine.SearchEngineInit();
    vector<int> matchedIDs = engine.search(s);

    stack<Posts> result;
    for (int i = (int)matchedIDs.size() - 1; i >= 0; i--) {
      Posts *foundPost = Find(matchedIDs[i]);
      if (foundPost != nullptr) {
        result.push(*foundPost);
        delete foundPost;
      }
    }
    return result;
  }
};
