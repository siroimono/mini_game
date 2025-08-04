#pragma once
//==========================================
#include "Character.h"

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <map>
#include <stack>
#include <string>
#include <vector>
//====================C++===================

#include <ctype.h>
#include <fcntl.h> // open()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h> // mode_t
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h> // write(), close()
//=====================C=====================

using namespace std;

class Sv
{
private:
  vector<vector<char>> village;
  struct shm_arr *shm_p;
  Ch &ch;

  pair<int, int> prev_yx_1;
  pair<int, int> prev_yx_2;

public:
  Sv(Ch &ch);
  ~Sv();

  void open_s();

  void set_map();

  void stream_map();

  void update_map(int flag);

  void set_cmd_1_Sv(int cmd);
  void set_cmd_2_Sv(int cmd);

  void set_boom_1_Sv(int cmd);
  void set_boom_2_Sv(int cmd);

  struct shm_arr *get_shm_p();
};