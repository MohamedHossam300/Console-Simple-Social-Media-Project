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
    long long squaredMagnitude;
  };

  vector<stDocument> _Documents;

  void _tokenizePosts() {
    stack<PostsDAL::stPost> posts = PostsDAL::getAllPosts();

    while (!posts.empty()) {
      PostsDAL::stPost currentPost = posts.top();
      posts.pop();

      stDocument currentDocument{};
      currentDocument.documentID = currentPost.ID;
      currentDocument.squaredMagnitude = 0;

      vector<string> token = StringLib::split(currentPost.postDetails, " ");
      if (token.size()) {
        for (int i = 0; i < token.size(); i++) {
          currentDocument.wordsFreq[token[i]]++;
        }

        for (auto &c : currentDocument.wordsFreq) {
          currentDocument.squaredMagnitude += c.second * c.second;
        }
        _Documents.push_back(currentDocument);
      }
    }
  }

public:
  void SearchEngineInit() {
    _Documents.clear();
    _tokenizePosts();
  }

  vector<int> search(string s) {
    vector<string> stringTokenized = StringLib::split(s, " ");
    if (stringTokenized.size()) {
      unordered_map<string, int> wordsFreq;
      long long squaredMagnitude = 0;

      for (int i = 0; i < stringTokenized.size(); i++) {
        wordsFreq[stringTokenized[i]]++;
      }

      for (auto &c : wordsFreq) {
        squaredMagnitude += c.second * c.second;
      }

      vector<pair<double, int>> searchedPostsIDs;

      for (int i = 0; i < _Documents.size(); i++) {
        stDocument &doc = _Documents[i];

        long long dotProduct = 0;
        for (auto &c : wordsFreq) {
          dotProduct += doc.wordsFreq[c.first] * c.second;
        }

        double squaredCosine = dotProduct / (double)squaredMagnitude *
                               dotProduct / doc.squaredMagnitude;
        if (squaredCosine)
          searchedPostsIDs.push_back({squaredCosine, doc.documentID});
      }

      sort(searchedPostsIDs.begin(), searchedPostsIDs.end(), greater<>());

      vector<int> result;
      for (int i = 0; i < searchedPostsIDs.size(); i++) {
        result.push_back(searchedPostsIDs[i].second);
      }

      return result;
    }

    return vector<int>();
  }
};
