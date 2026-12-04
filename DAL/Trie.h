#pragma once

#include <string>
#include <vector>
using namespace std;

class Trie {
  struct Node {
    char c;
    vector<Node *> children;
    vector<int> IDs;
  };

  Node *root;

public:
  void insert(string s, int ID);

  vector<pair<int, string>> BeginsWith(string s);
  // returns a vector of pairs of {Id, Name}

  void clear();

  // ~Trie() { clear(); }
};
