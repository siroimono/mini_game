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

class Item
{
private:
  vector<string> item_list;

public:
  Item();
  ~Item();
};
/*
좀 있다가
*/

class Ch
{
private:
public:
  Ch();
  ~Ch();

  virtual void set_pw() = 0;
  virtual void set_pw_num() = 0;
  virtual void set_sp() = 0;

  virtual void set_yx();
  virtual void over() = 0;

  virtual void check_item() = 0;
};

class Ch_Dao : public Ch
{
private:
  int pw;
  int pw_num;
  int sp;

  int y;
  int x;

  Item item;

public:
  Ch_Dao();
  ~Ch_Dao();
};

class Ch_Baejji : public Ch
{
private:
  int pw;
  int pw_num;
  int sp;

  int y;
  int x;

  Item item;

public:
  Ch_Baejji();
  ~Ch_Baejji();
};

class Ch_Lodumani : public Ch
{
private:
  int pw;
  int pw_num;
  int sp;

  int y;
  int x;

  Item item;

public:
  Ch_Lodumani();
  ~Ch_Lodumani();
};

/*
1. 이동
-> 방향키(1p, 2p 기준 다름)으로 캐릭터가 이동
-> 속도 아이템에 영향을 받음
-> 기본 속도 1칸당 0.5초 소모
-> 속도 아이템 1개당 최대치 기준 10% 속도업 -> 최대 5개 중첩 가능
-> 최종 1칸당 0.25초

1-1 느린 거북이 획득 후 이동

1-2 해적 거북이 획득 후 이동

1-3 우주선 획득 후 이동

2 물풍선
-> 기본 물풍선은 가운대 + 상하좌우
-> 아이템 먹을시 상하좌우 1칸씩 증가 최대 ~중첩

-> 물풍선 최대 놓을 수 있는 것 1개 ~ 개

2-1 신발 아이템 획득 후 물풍선 넘기기

3 피격시
-> 피격시 물풍선에 갇히고 ~초 기다린 후 사망

3-1 바늘 아이템 쓰면 물풍선 빠져나오기 구현


*/