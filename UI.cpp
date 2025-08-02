#include "UI.h"
#include "Support.h"
#include <ncurses.h>

using namespace std;

UI::UI()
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
    this->set_map();
    p_map();

    pid_t pid = fork();
    check_err::check("UI::run() -> fork()", pid, (pid_t)-1);

    if (pid == 0)
    {
      sleep(3);
      // this->stream_map();
    }
    else
    {
      this->control();
    }

    int stat;
    waitpid(pid, &stat, 0);
  }
  else
  {
    printf("unavailable value\n");
  }
  return;
}

void UI::p_map()
{
  cout << "============================================" << endl;
  for (auto &v : this->village)
  {
    cout << "               ";
    for (auto &vv : v)
    {
      cout << vv;
    }
    cout << endl;
  }
  cout << "============================================" << endl;
  return;
}

void UI::stream_map()
{
  char *argv[] = {
      (char *)"gnome-terminal",      (char *)"--", (char *)"bash", (char *)"-c",
      (char *)"./stream; exec bash", (char *)NULL};
  int ret_execvp = execvp("gnome-terminal", argv);
  check_err::check("UI::stream_map() -> execvp()", ret_execvp, -1);
  return;
}

void UI::control()
{
  int shm_fd = shm_open("/shm_map", O_RDWR | O_CREAT, (mode_t)0755);
  RAII_fd a_shm_fd(shm_fd, "UI::control() -> shm_open()");

  ftruncate(shm_fd, 4096);

  char *shm_p = (char *)mmap(NULL, (size_t)4096, PROT_READ | PROT_WRITE,
                             MAP_SHARED, shm_fd, 0);
  check_err::check<void *>("UI::control() -> mmap()", (void *)shm_p,
                           (void *)-1);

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
  }
  sg.sig_unlock();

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

void UI::set_map()
{

  /*
  빈 공간 : 그냥 비워둠
  집(못부심) : ^
  레고블럭 : #
  밀리는 상자 : %
  나무(못부심) : &
  수풀 : @
  */
  this->village.assign(13, vector<char>(15));
  //========================================
  village[0][0] = ' ';
  village[0][1] = '#';
  village[0][2] = '#';
  village[0][3] = '#';
  village[0][4] = '#';
  village[0][5] = '@';
  village[0][6] = ' ';
  village[0][7] = ' ';
  village[0][8] = '%';
  village[0][9] = '@';
  village[0][10] = '^';
  village[0][11] = '#';
  village[0][12] = '^';
  village[0][13] = ' ';
  village[0][14] = '^';
  //========================================
  village[1][0] = ' ';
  village[1][1] = '^';
  village[1][2] = '%';
  village[1][3] = '^';
  village[1][4] = '%';
  village[1][5] = '&';
  village[1][6] = '%';
  village[1][7] = ' ';
  village[1][8] = ' ';
  village[1][9] = '&';
  village[1][10] = '#';
  village[1][11] = '#';
  village[1][12] = ' ';
  village[1][13] = ' ';
  village[1][14] = ' ';
  //========================================
  village[2][0] = ' ';
  village[2][1] = ' ';
  village[2][2] = '#';
  village[2][3] = '#';
  village[2][4] = '#';
  village[2][5] = '@';
  village[2][6] = ' ';
  village[2][7] = '%';
  village[2][8] = '%';
  village[2][9] = '@';
  village[2][10] = '^';
  village[2][11] = '%';
  village[2][12] = '^';
  village[2][13] = '%';
  village[2][14] = '^';
  //========================================
  //========================================
  village[3][0] = '%';
  village[3][1] = '^';
  village[3][2] = '%';
  village[3][3] = '^';
  village[3][4] = '%';
  village[3][5] = '&';
  village[3][6] = '%';
  village[3][7] = ' ';
  village[3][8] = ' ';
  village[3][9] = '&';
  village[3][10] = '#';
  village[3][11] = '#';
  village[3][12] = '#';
  village[3][13] = '#';
  village[3][14] = '#';
  //========================================
  //========================================
  village[4][0] = '#';
  village[4][1] = '#';
  village[4][2] = '#';
  village[4][3] = '#';
  village[4][4] = '#';
  village[4][5] = '@';
  village[4][6] = ' ';
  village[4][7] = ' ';
  village[4][8] = '%';
  village[4][9] = '@';
  village[4][10] = '^';
  village[4][11] = '%';
  village[4][12] = '^';
  village[4][13] = '%';
  village[4][14] = '^';
  //========================================
  //========================================
  village[5][0] = '#';
  village[5][1] = '^';
  village[5][2] = '#';
  village[5][3] = '^';
  village[5][4] = '#';
  village[5][5] = '&';
  village[5][6] = '%';
  village[5][7] = '%';
  village[5][8] = ' ';
  village[5][9] = ' ';
  village[5][10] = '#';
  village[5][11] = '#';
  village[5][12] = '#';
  village[5][13] = '#';
  village[5][14] = '#';
  //========================================
  //========================================
  village[6][0] = '&';
  village[6][1] = '@';
  village[6][2] = '&';
  village[6][3] = '@';
  village[6][4] = '&';
  village[6][5] = '@';
  village[6][6] = ' ';
  village[6][7] = ' ';
  village[6][8] = '%';
  village[6][9] = '@';
  village[6][10] = '&';
  village[6][11] = '@';
  village[6][12] = '&';
  village[6][13] = '@';
  village[6][14] = '&';
  //========================================
  //========================================
  village[7][0] = '#';
  village[7][1] = '#';
  village[7][2] = '#';
  village[7][3] = '#';
  village[7][4] = '#';
  village[7][5] = ' ';
  village[7][6] = '%';
  village[7][7] = ' ';
  village[7][8] = ' ';
  village[7][9] = '&';
  village[7][10] = '#';
  village[7][11] = '^';
  village[7][12] = '#';
  village[7][13] = '^';
  village[7][14] = '#';
  //========================================
  //========================================
  village[8][0] = '^';
  village[8][1] = '%';
  village[8][2] = '^';
  village[8][3] = '%';
  village[8][4] = '^';
  village[8][5] = '@';
  village[8][6] = ' ';
  village[8][7] = '%';
  village[8][8] = '%';
  village[8][9] = '@';
  village[8][10] = '#';
  village[8][11] = '#';
  village[8][12] = '#';
  village[8][13] = '#';
  village[8][14] = '#';
  //========================================
  //========================================
  village[9][0] = '#';
  village[9][1] = '#';
  village[9][2] = '#';
  village[9][3] = '#';
  village[9][4] = '#';
  village[9][5] = '&';
  village[9][6] = '%';
  village[9][7] = ' ';
  village[9][8] = ' ';
  village[9][9] = '&';
  village[9][10] = '%';
  village[9][11] = '^';
  village[9][12] = '%';
  village[9][13] = '^';
  village[9][14] = '%';
  //========================================
  //========================================
  village[10][0] = '^';
  village[10][1] = ' ';
  village[10][2] = '^';
  village[10][3] = '%';
  village[10][4] = '^';
  village[10][5] = '@';
  village[10][6] = ' ';
  village[10][7] = ' ';
  village[10][8] = '%';
  village[10][9] = '@';
  village[10][10] = '#';
  village[10][11] = '#';
  village[10][12] = '#';
  village[10][13] = '#';
  village[10][14] = ' ';
  //========================================
  //========================================
  village[11][0] = ' ';
  village[11][1] = ' ';
  village[11][2] = '#';
  village[11][3] = '#';
  village[11][4] = '#';
  village[11][5] = '&';
  village[11][6] = '%';
  village[11][7] = '%';
  village[11][8] = ' ';
  village[11][9] = '&';
  village[11][10] = '%';
  village[11][11] = '^';
  village[11][12] = '%';
  village[11][13] = '^';
  village[11][14] = ' ';
  //========================================
  //========================================
  village[12][0] = '^';
  village[12][1] = ' ';
  village[12][2] = '^';
  village[12][3] = '#';
  village[12][4] = '^';
  village[12][5] = '@';
  village[12][6] = ' ';
  village[12][7] = ' ';
  village[12][8] = '%';
  village[12][9] = '@';
  village[12][10] = '#';
  village[12][11] = '#';
  village[12][12] = '#';
  village[12][13] = ' ';
  village[12][14] = ' ';
  //========================================
  //========================================

  return;
}