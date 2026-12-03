#pragma once

#include <string>
#include <vector>
using namespace std;

class Trie {
  struct Node {
    char c;
    vector<Node> children;
  };

public:
  vector<int> BeginsWith(string s) {}
};
