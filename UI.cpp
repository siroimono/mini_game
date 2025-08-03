#include "UI.h"
#include "Server.h"
#include "Support.h"
#include <ncurses.h>

using namespace std;

UI::UI(Sv &sv) : sv(sv)
{
}

UI::~UI()
{
}

void UI::run()
{
  printf("=============== mini game manual ===============\n");
  printf("                1p                              2p\n"
         "move         w s a d                          ↑ ↓ ← →\n"
         "attack          [g]                             [']\n\n");

  printf("Start ? [Y]\n");

  string buf;
  getline(cin, buf);

  if (buf == "y" || buf == "Y" || buf.empty())
  {
    this->sv.set_map();
    // p_map();

    this->control();
  }
  else
  {
    printf("unavailable value\n");
  }
  return;
}

void UI::control()
{

  Sig_Guard sg;

  sg.sig_lock();
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  while (1)
  {
    int ch = getch();
    printw("%d", ch);
    if (ch == 119 || ch == 97 || ch == 115 || ch == 100)
    {
      this->sv.set_cmd_1_Sv(ch);
    }
    else if (ch == 259 || ch == 260 || ch == 258 || ch == 261)
    {
      this->sv.set_cmd_2_Sv(ch);
    }
    this->sv.update_map();
  }
  sg.sig_unlock();

  /*
  w = 119
  a = 97
  s = 115
  d = 100

  up = 259
  left = 260
  down = 258
  right = 261

  캐릭터 상태창에 바로 반영함
  -> 프레임 단위로 캐릭터 좌표 확인해서 맵에 업글함


  */
  /* auto it = find_if(buf_command.begin(), buf_command.end(),
                    [](char x)
                    {
                      if (x == 'w' || x == 'a' || x == 's' || x == 'd')
                      {
                        return true;
                      }
                      else
                      {
                        return false;
                      }
                    });*/

  /*
  방향키 입력 -> 캐릭터 추적(캐릭터에 좌표 값 갖도록함)
  -> 이동 가능한지 검사 -> 이동

  이동속도를 구현 해야함
  -> 캐릭터 이속에 따라 0.5 ~ 0.25초 마다 방향키 인식

  -> bool 값으로 저장해두고 0.5 ~ 0.25초 마다 검사함
  -> pare로 눌린 시간 같이 저장해서 가장 빠르게 눌린 얘 실행

  물풍선은 곧바로 인식 해야댐
  -> 이미 물풍선 있는 곳은 물풍선 못 놓게

  */
  return;
}

void UI::set_character()
{

  return;
}
