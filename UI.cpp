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
  Sig_Guard sg;

  sg.sig_lock();

  this->set_sem_p();

  printf("=============== mini game manual ===============\n");
  printf("                1p                              2p\n"
         "move         w s a d                          ↑ ↓ ← →\n"
         "attack          [g]                             [']\n"
         "niddle          [q]                             [/]\n\n");

  printf("Start ? [Y]\n");

  string buf;
  getline(cin, buf);

  if (buf == "y" || buf == "Y" || buf.empty())
  {
    // this->sv.set_map();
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
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  while (1)
  {
    int flag = 0;
    int ch = getch();
    sem_wait(this->sem_h);

    if (ch == 119 || ch == 97 || ch == 115 || ch == 100)
    {
      printw("?_1\n");
      if (this->sv.get_lock_1() != true)
      {
        printw("?_2\n");
        flag = 1;
        this->sv.set_cmd_1_Sv(ch, flag);
      }
    }
    else if (ch == 259 || ch == 260 || ch == 258 || ch == 261)
    {
      if (this->sv.get_lock_2() != true)
      {
        flag = 2;
        this->sv.set_cmd_2_Sv(ch, flag);
      }
    }
    else if (ch == 103 && this->sv.get_flag_ch_1_Sv() == true)
    {
      if (this->sv.get_lock_1() != true)
      {
        flag = 3;
        this->sv.set_boom_1_Sv(ch);
      }
    }
    else if (ch == 39 && this->sv.get_flag_ch_2_Sv() == true)
    {
      if (this->sv.get_lock_2() != true)
      {
        flag = 4;
        this->sv.set_boom_2_Sv(ch);
      }
    }
    else if (ch == 113 && this->sv.get_flag_ch_1_Sv() == false &&
             this->sv.get_item_niddle_1_Sv() == true)
    {
      if (this->sv.get_lock_1() != true)
      {
        flag = 5;
        this->sv.use_item_niddle(5);
      }
    }
    else if (ch == 47 && this->sv.get_flag_ch_2_Sv() == false &&
             this->sv.get_item_niddle_2_Sv() == true)
    {
      if (this->sv.get_lock_2() != true)
      {
        flag = 6;
        this->sv.use_item_niddle(6);
      }
    }

    this->sv.update_map(flag, ch);
    sem_post(this->sem_h);
  }

  /*
  w = 119
  a = 97
  s = 115
  d = 100

  up = 259
  left = 260
  down = 258
  right = 261

빈 공간 : 그냥 비워둠
집(못부심) : ^
레고블럭 : #
밀리는 상자 : %
나무(못부심) : &
수풀 : @
  */
  return;
}

void UI::set_character()
{

  return;
}

void UI::set_sem_p()
{
  this->sem_h = this->sv.get_sem_p();
  return;
}