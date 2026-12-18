#pragma once

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Trie {
  struct Node {
    char c;
    vector<Node *> children;
    vector<int> IDs;
  };

  Node *root;

  static vector<Node *>::iterator _lowerBound(Node *node, char ch) {
    return lower_bound(node->children.begin(), node->children.end(), ch,
                       [](const Node *child, char value) {
                         return (unsigned char)child->c < (unsigned char)value;
                       });
  }

  static Node *_findChild(Node *node, char ch) {
    auto it = _lowerBound(node, ch);

    if (it != node->children.end() && (*it)->c == ch)
      return *it;

    return nullptr;
  }

  static void _destroy(Node *node) {
    for (Node *child : node->children)
      _destroy(child);

    delete node;
  }

  static void _collect(const Node *node, string &path,
                       vector<pair<int, string>> &result) {
    for (int ID : node->IDs)
      result.push_back({ID, path});

    for (const Node *child : node->children) {
      path.push_back(child->c);
      _collect(child, path, result);
      path.pop_back();
    }
  }

public:
  Trie() : root(new Node{'\0', {}, {}}) {}

  Trie(const Trie &) = delete;
  Trie &operator=(const Trie &) = delete;

  ~Trie() { _destroy(root); }

  void insert(string s, int ID) {
    if (s.empty())
      return;

    Node *cur = root;

    for (char ch : s) {
      auto it = _lowerBound(cur, ch);

      if (it == cur->children.end() || (*it)->c != ch)
        it = cur->children.insert(it, new Node{ch, {}, {}});

      cur = *it;
    }

    if (find(cur->IDs.begin(), cur->IDs.end(), ID) == cur->IDs.end())
      cur->IDs.push_back(ID);
  }

  vector<pair<int, string>> BeginsWith(string s) {
    vector<pair<int, string>> result;

    Node *cur = root;

    for (char ch : s) {
      cur = _findChild(cur, ch);

      if (cur == nullptr)
        return result;
    }

    string path = s;
    _collect(cur, path, result);

    return result;
  }

  void clear() {
    for (Node *child : root->children)
      _destroy(child);

    root->children.clear();
    root->IDs.clear();
  }
};
