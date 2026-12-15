#include "./DAL/PostsDAL.h"
#include "./DAL/UsersDAL.h"

using namespace std;

int main() {
  UsersDAL::DatabaseInit();
  PostsDAL::DatabaseInit();
}
