#include "./DAL/UsersDAL.h"
#include "SearchEngine.h"
#include <string>

using namespace std;

int main() {
  UsersDAL::DatabaseInit();
  SearchEngine s;

  s.SearchEngineInit();

  vector<int> v = s.search("backend  c#");

  for (int i = 0; i < v.size(); i++)
    cout << v[i] << ' ';
}
