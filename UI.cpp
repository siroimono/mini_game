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

  Sig_Guard sg;

  sg.sig_lock();
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  while (1)
  {
    int flag = 0;
    int ch = getch();
    printw("%d", ch);
    if (ch == 119 || ch == 97 || ch == 115 || ch == 100)
    {
      flag = 1;
      this->sv.set_cmd_1_Sv(ch, flag);
    }
    else if (ch == 259 || ch == 260 || ch == 258 || ch == 261)
    {
      flag = 2;
      this->sv.set_cmd_2_Sv(ch, flag);
    }
    else if (ch == 103)
    {
      flag = 3;
      this->sv.set_boom_1_Sv(ch);
    }
    else if (ch == 39)
    {
      flag = 4;
      this->sv.set_boom_2_Sv(ch);
    }

    this->sv.update_map(flag, ch);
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


  방향키 입력 -> 캐릭터 추적(캐릭터에 좌표 값 갖도록함)
  -> 이동 가능한지 검사 -> 이동

  이동속도는 구현이 어려울 듯?
  프레임당 맵을 업뎃하는대..
  지금 CLI니까 무조건 1칸 이동임...
  이걸 쪼개면.. 할 순 있겠지; 근대 너무 복잡할 듯

  물풍선을 큐에 담아서 각각 순차적으로 터지도록
  물풍선 좌표가 캐릭터랑 동일할 경우(캐릭터가 물풍선 놓고 아직 이동 안한 상태)

  백터에 물풍선 정보 담아서 갖고있음
  좌표 / 범위 / 시간초
  멀티 쓰레드 돌려서 시간초 1초씩 -- 하고 3초대면 터트림
  터트리면 시그널 날려서 맵에 업데이트 하게함
  + 당연히 물풍선 놓으면 바로 업뎃하게함

  물풍선 터질 떄 <==> 캐릭터 움직임 / 물풍선 놓기
  여기는 둘다 쓰기이기 때문에
  세마포어로 동기화 필요함

  -> 맵 업데이트 ... 이걸 입력 받으면 하는게 아니라


  물풍선은 곧바로 인식 해야댐
  -> 이미 물풍선 있는 곳은 물풍선 못 놓게

  */
  return;
}

void UI::set_character()
{

  return;
}
