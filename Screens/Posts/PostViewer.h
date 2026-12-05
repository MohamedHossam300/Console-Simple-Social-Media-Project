#pragma once

#include "../../BussinessLayer/Posts.h"
#include "../Screen.h"

class PostViewer : protected Screen {
public:
  static void show(Posts post);
};
