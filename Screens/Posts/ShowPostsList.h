#pragma once

#include "../../BussinessLayer/Posts.h"
#include "../Screen.h"

class ShowPostsList : protected Screen {

public:
  static void Show(stack<Posts> posts);
};
