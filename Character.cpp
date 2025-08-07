#include "Character.h"

using namespace std;

Item::Item()
{
}

Item::~Item()
{
}

Ch::Ch()
{
  this->y_1 = 0;
  this->x_1 = 0;
  this->y_2 = 12;
  this->x_2 = 14;
}
Ch::~Ch()
{
}

/*
  vector<pair<string, bool>> command = {
      {"up", false}, {"left", false}, {"down", false}, {"right", false}};

*/
/*
void Ch::set_yx()
{
  auto it = find_if(this->command.begin(), this->command.end(),
                    [](pair<string, bool> pa)
                    {
                      if (pa.second == true)
                      {
                        return true;
                      }
                      return false;
                    });

  if (this->over(it->first))
  {
    return;
  }
}
  */

void Ch::set_flag_ch_1(bool set_set)
{
  this->flag_ch_1 = set_set;
}

void Ch::set_flag_ch_2(bool set_set)
{
  this->flag_ch_2 = set_set;
}

bool Ch::check_map(const int &y, const int &x, const int &cmd, const int &flag)
{
  char mv_box = '%';
  char emp = ' ';
  char forest = '@';
  if (this->shm_p->arr[y][x] == mv_box && flag == 1)
  {
    if (cmd == 119)
    {
      if ((y - 1) < 13 && (y - 1) >= 0 && this->shm_p->arr[y - 1][x] == emp)
      {
        return false;
      }
    }
    else if (cmd == 97)
    {
      if ((x - 1) < 15 && (x - 1) >= 0 && this->shm_p->arr[y][x - 1] == emp)
      {
        return false;
      }
    }
    else if (cmd == 115)
    {
      if ((y + 1) < 13 && (y + 1) >= 0 && this->shm_p->arr[y + 1][x] == emp)
      {
        return false;
      }
    }
    else if (cmd == 100)
    {
      if ((x + 1) < 15 && (x + 1) >= 0 && this->shm_p->arr[y][x + 1] == emp)
      {
        return false;
      }
    }
  }
  else if (this->shm_p->arr[y][x] == mv_box && flag == 2)
  {
    if (cmd == 259)
    {
      if ((y - 1) < 13 && (y - 1) >= 0 && this->shm_p->arr[y - 1][x] == emp)
      {
        return false;
      }
    }
    else if (cmd == 260)
    {
      if ((x - 1) < 15 && (x - 1) >= 0 && this->shm_p->arr[y][x - 1] == emp)
      {
        return false;
      }
    }
    else if (cmd == 258)
    {
      if ((y + 1) < 13 && (y + 1) >= 0 && this->shm_p->arr[y + 1][x] == emp)
      {
        return false;
      }
    }
    else if (cmd == 261)
    {
      if ((x + 1) < 15 && (x + 1) >= 0 && this->shm_p->arr[y][x + 1] == emp)
      {
        return false;
      }
    }
  }

  if (this->shm_p->arr[y][x] == emp || this->shm_p->arr[y][x] == forest)
  {
    return false;
  }

  return true;
}

void Ch::set_cmd_1(const int &cmd, const int &flag)
{
  if (over_1(cmd, flag))
  {
    cout << "don't move" << endl;
    return;
  }

  if (this->cmd_1.empty())
  {
    this->cmd_1[cmd] = true;
  }
  else
  {
    this->cmd_1.clear();
    this->cmd_1[cmd] = true;
  }
  return;
}

void Ch::set_cmd_2(const int &cmd, const int &flag)
{
  if (over_2(cmd, flag))
  {
    cout << "don't move" << endl;
    return;
  }

  if (this->cmd_2.empty())
  {
    this->cmd_2[cmd] = true;
  }
  else
  {
    this->cmd_2.clear();
    this->cmd_2[cmd] = true;
  }
  return;
}

bool Ch::over_1(const int &cmd, const int &flag)
{
  if (cmd == 119) // up
  {
    int ny = this->y_1 - 1;
    if (ny >= 13 || ny < 0 || this->check_map(ny, this->x_1, cmd, flag))
    {
      return true;
    }
    else
    {
      this->y_1 = ny;
    }
  }
  else if (cmd == 97) // left
  {
    int nx = this->x_1 - 1;
    if (nx >= 15 || nx < 0 || this->check_map(this->y_1, nx, cmd, flag))
    {
      return true;
    }
    else
    {
      this->x_1 = nx;
    }
  }
  else if (cmd == 115) // down
  {
    int ny = this->y_1 + 1;
    if (ny >= 13 || ny < 0 || this->check_map(ny, this->x_1, cmd, flag))
    {
      return true;
    }
    else
    {
      this->y_1 = ny;
    }
  }
  else if (cmd == 100) // right
  {
    int nx = this->x_1 + 1;
    if (nx >= 15 || nx < 0 || this->check_map(this->y_1, nx, cmd, flag))
    {
      return true;
    }
    else
    {
      this->x_1 = nx;
    }
  }
  return false;
}

bool Ch::over_2(const int &cmd, const int &flag)
{
  if (cmd == 259) // up
  {
    int ny = this->y_2 - 1;
    if (ny >= 13 || ny < 0 || this->check_map(ny, this->x_2, cmd, flag))
    {
      return true;
    }
    else
    {
      this->y_2 = ny;
    }
  }
  else if (cmd == 260) // left
  {
    int nx = this->x_2 - 1;
    if (nx >= 15 || nx < 0 || this->check_map(this->y_2, nx, cmd, flag))
    {
      return true;
    }
    else
    {
      this->x_2 = nx;
    }
  }
  else if (cmd == 258) // down
  {
    int ny = this->y_2 + 1;
    if (ny >= 13 || ny < 0 || this->check_map(ny, this->x_2, cmd, flag))
    {
      return true;
    }
    else
    {
      this->y_2 = ny;
    }
  }
  else if (cmd == 261) // right
  {
    int nx = this->x_2 + 1;
    if (nx >= 15 || nx < 0 || this->check_map(this->y_2, nx, cmd, flag))
    {
      return true;
    }
    else
    {
      this->x_2 = nx;
    }
  }
  return false;
}

void Ch::set_boom_1(const int &cmd)
{
  cout << "yes boom" << endl;
  struct st_boom st_boom1;
  st_boom1.pw = this->pw_1;
  st_boom1.yx.first = this->y_1;
  st_boom1.yx.second = this->x_1;
  st_boom1.ox = true;

  this->boom_all.push_back(st_boom1);
  return;
}

void Ch::set_boom_2(const int &cmd)
{
  struct st_boom st_boom2;
  st_boom2.pw = this->pw_2;
  st_boom2.yx.first = this->y_2;
  st_boom2.yx.second = this->x_2;
  st_boom2.ox = true;

  this->boom_all.push_back(st_boom2);
  return;
}

vector<struct st_boom> *Ch::get_boom()
{
  if (!this->boom_all.empty())
  {
    return &this->boom_all;
  }

  static vector<struct st_boom> void_v;
  return &void_v;
}

const int &Ch::get_pw_1()
{
  return this->pw_1;
}

const int &Ch::get_pw_2()
{
  return this->pw_2;
}

const bool &Ch::get_flag_ch_1()
{
  return this->flag_ch_1;
}

const bool &Ch::get_flag_ch_2()
{
  return this->flag_ch_2;
}

void Ch::set_shm_p(struct shm_arr *shm_p)
{
  this->shm_p = shm_p;
}

const pair<int, int> Ch::get_yx_1()
{
  pair<int, int> yx_1;
  yx_1.first = this->y_1;
  yx_1.second = this->x_1;

  return yx_1;
}

const pair<int, int> Ch::get_yx_2()
{
  pair<int, int> yx_2;
  yx_2.first = this->y_2;
  yx_2.second = this->x_2;

  return yx_2;
}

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