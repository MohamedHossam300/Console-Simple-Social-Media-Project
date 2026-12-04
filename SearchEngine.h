#pragma once

#include "./DAL/PostsDAL.h"
#include "./utils/StringLib.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <functional>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
class SearchEngine {
  struct stDocument {
    int documentID;
    unordered_map<string, int> wordsFreq;
    int squaredMagnitude;
  };

  vector<stDocument> _Documents;

  void _postsTokenizer() {
    stack<PostsDAL::stPost> posts = PostsDAL::getAllPosts();

    stDocument currentDocument;
    while (!posts.empty()) {
      PostsDAL::stPost currentPost = posts.top();
      posts.pop();

      currentDocument = {currentPost.ID};
      currentDocument.squaredMagnitude = 0;

      vector<string> token = StringLib::split(currentPost.postDetails, " ");
      for (int i = 0; i < token.size(); i++) {
        currentDocument.wordsFreq[token[i]]++;
      }

      for (auto &c : currentDocument.wordsFreq) {
        currentDocument.squaredMagnitude += c.second * c.second;
      }
      _Documents.push_back(currentDocument);
    }
  }

public:
  void SearchEngineInit() { _postsTokenizer(); }

  vector<int> search(string s) {
    vector<string> stringTokenized = StringLib::split(s, " ");
    unordered_map<string, int> wordsFreq;
    int squaredMagnitude = 0;

    for (int i = 0; i < stringTokenized.size(); i++) {
      wordsFreq[stringTokenized[i]]++;
    }

    for (auto &c : wordsFreq) {
      squaredMagnitude += c.second * c.second;
    }

    vector<pair<double, int>> searchedPostsIDs;

    for (int i = 0; i < _Documents.size(); i++) {
      stDocument doc = _Documents[i];

      int dotPoduct = 0;
      for (auto &c : wordsFreq) {
        dotPoduct += doc.wordsFreq[c.first] * c.second;
      }

      double squaredCosine = dotPoduct / (double)squaredMagnitude * dotPoduct /
                             doc.squaredMagnitude;
      searchedPostsIDs.push_back({squaredCosine, doc.documentID});
    }

    sort(searchedPostsIDs.begin(), searchedPostsIDs.end(), greater<>());

    vector<int> result;
    for (int i = 0; i < searchedPostsIDs.size(); i++) {
      if (searchedPostsIDs[i].first)
        result.push_back(searchedPostsIDs[i].second);
    }
    return result;
  }
};
