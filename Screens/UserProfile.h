#pragma once

#include "../BussinessLayer/User.h"
#include "./Screen.h"

class UserProfile : protected Screen {
public:
  static void show(User user);
};
