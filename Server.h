#pragma once
//==========================================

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
#include <sys/stat.h> // mode_t
#include <sys/types.h>
#include <unistd.h> // write(), close()
//=====================C=====================

using namespace std;

class monitor
{
private:
public:
  monitor();
  ~monitor();

  void stream_map();
};
/*
fork로 터미널 하나 생성해서
해당 프로세스는 @초마다 clear + 공유공간 출력(map)

*/