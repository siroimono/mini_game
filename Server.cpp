#include "Server.h"
#include "Support.h"
#include <csignal>

Sv::Sv(Ch &ch) : ch(ch)
{
  this->prev_yx_1 = this->ch.get_yx_1();
  this->prev_yx_2 = this->ch.get_yx_2();
}

Sv::~Sv()
{
}

void Sv::open_s()
{
  int shm_fd = shm_open("/shm_map", O_RDWR | O_CREAT, (mode_t)0755);
  RAII_fd a_shm_fd(shm_fd, "UI::control() -> shm_open()");

  ftruncate(shm_fd, 4096);

  struct shm_arr *shm_p = (struct shm_arr *)mmap(
      NULL, (size_t)4096, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
  check_err::check<void *>("UI::control() -> mmap()", (void *)shm_p,
                           (void *)-1);

  this->shm_p = shm_p;
  this->ch.set_shm_p(shm_p);

  this->village.assign(13, vector<char>(15));
  this->set_map();

  pid_t pid = fork();
  check_err::check("Sv::open_s() -> fork()", pid, (pid_t)-1);

  if (pid == 0)
  {
    sleep(1);
    this->stream_map();
  }

  this->boom_check_map();

  int stat;
  waitpid(pid, &stat, 0);
}

void Sv::stream_map()
{
  char *argv[] = {
      (char *)"gnome-terminal",      (char *)"--", (char *)"bash", (char *)"-c",
      (char *)"./stream; exec bash", (char *)NULL};
  int ret_execvp = execvp("gnome-terminal", argv);
  check_err::check("UI::stream_map() -> execvp()", ret_execvp, -1);
  return;
}

void Sv::update_mv_box(const int &flag, const int &cmd,
                       const pair<int, int> &yx)
{
  int y = yx.first;
  int x = yx.second;

  if (flag == 1)
  {
    if (cmd == 119)
    {
      this->shm_p->arr[y - 1][x] = '%';
    }
    else if (cmd == 97)
    {
      this->shm_p->arr[y][x - 1] = '%';
    }
    else if (cmd == 115)
    {
      this->shm_p->arr[y + 1][x] = '%';
    }
    else if (cmd == 100)
    {
      this->shm_p->arr[y][x + 1] = '%';
    }
  }
  else if (flag == 2)
  {
    if (cmd == 259)
    {
      this->shm_p->arr[y - 1][x] = '%';
    }
    else if (cmd == 260)
    {
      this->shm_p->arr[y][x - 1] = '%';
    }
    else if (cmd == 258)
    {
      this->shm_p->arr[y + 1][x] = '%';
    }
    else if (cmd == 261)
    {
      this->shm_p->arr[y][x + 1] = '%';
    }
  }
  return;
}

void Sv::update_map(const int &flag, const int &cmd)
{
  if (flag == 1)
  {
    pair<int, int> yx_1 = this->ch.get_yx_1();

    char tmp_c =
        this->shm_p->arr[this->prev_yx_1.first][this->prev_yx_1.second];

    if (tmp_c != 'X')
    {
      if (yx_1 != this->prev_yx_1)
      {
        char *p_c = &this->shm_p->arr[yx_1.first][yx_1.second];
        if (*p_c == '@')
        {
          *p_c = '@';
        }
        else if (*p_c == '%')
        {
          *p_c = '1';
          this->update_mv_box(flag, cmd, yx_1);
        }
        else
        {
          *p_c = '1';
        }

        /*
        char tmp_c =
            this->shm_p->arr[this->prev_yx_1.first][this->prev_yx_1.second];
            */

        if (tmp_c == '3')
        {
          this->shm_p->arr[this->prev_yx_1.first][this->prev_yx_1.second] = '*';
        }
        else if (tmp_c == '1')
        {
          this->shm_p->arr[this->prev_yx_1.first][this->prev_yx_1.second] = ' ';
        }

        this->prev_yx_1 = yx_1;
      }
    }
  }
  else if (flag == 2)
  {
    pair<int, int> yx_2 = this->ch.get_yx_2();

    char tmp_c =
        this->shm_p->arr[this->prev_yx_2.first][this->prev_yx_2.second];

    if (tmp_c != 'X')
    {
      if (yx_2 != this->prev_yx_2)
      {
        char *p_c = &this->shm_p->arr[yx_2.first][yx_2.second];
        if (*p_c == '@')
        {
          *p_c = '@';
        }
        else if (*p_c == '%')
        {
          *p_c = '2';
          this->update_mv_box(flag, cmd, yx_2);
        }
        else
        {
          *p_c = '2';
        }

        /*
        char tmp_c =
            this->shm_p->arr[this->prev_yx_2.first][this->prev_yx_2.second];
        */

        if (tmp_c == '4')
        {
          this->shm_p->arr[this->prev_yx_2.first][this->prev_yx_2.second] = '*';
        }
        else if (tmp_c == '2')
        {
          this->shm_p->arr[this->prev_yx_2.first][this->prev_yx_2.second] = ' ';
        }

        this->prev_yx_2 = yx_2;
      }
    }
  }
  else if (flag == 3)
  {
    pair<int, int> yx_1 = this->ch.get_yx_1();
    this->shm_p->arr[yx_1.first][yx_1.second] = '3';
  }
  else if (flag == 4)
  {
    pair<int, int> yx_2 = this->ch.get_yx_2();
    this->shm_p->arr[yx_2.first][yx_2.second] = '4';
  }

  return;
}

void Sv::boom_check_map()
{
  pthread_t tid;
  int ret_th = pthread_create(&tid, NULL, th_func, (void *)this);
  check_err::check("Sv::boom_check_map() -> pthread_create()", ret_th, -1);

  /*
  struct sigaction st_sigaction = {};
  st_sigaction.sa_flags = SA_SIGINFO;
  st_sigaction.sa_sigaction = sig_al_func;

  int ret_sigaction = sigaction(15, &st_sigaction, NULL);
  check_err::check("Sv::th_func() -> sigaction()", ret_sigaction, -1);
  */

  return;
}
// 프로세스의 메인 쓰레드는 컨트롤에서 루프 돌고있고 시그널 막혀있음
// 그러므로 여기서 멀티 쓰레드 돌리면
// 멀티 쓰레드에서 시그널 처리함.

void *Sv::th_func(void *vp)
{
  sleep(3);

  Sv *this_p = (Sv *)vp;

  sigset_t st_sigset = {};
  sigemptyset(&st_sigset);
  sigaddset(&st_sigset, SIGALRM);
  int ret_p = pthread_sigmask(SIG_BLOCK, &st_sigset, NULL);
  check_err::check("Sv::th_func() -> pthread_sigmask()", ret_p, -1);

  struct itimerval st_itimerval = {};

  struct timeval st_timeval = {};
  st_timeval.tv_sec = 1;

  st_itimerval.it_interval = st_timeval;
  st_itimerval.it_value = st_timeval;

  int ret_setitimer = setitimer(ITIMER_REAL, &st_itimerval, NULL);
  check_err::check("Sv::th_func() -> setitimer()", ret_setitimer, -1);

  while (1)
  {
    int sig_num = 0;
    int ret_sigwait = sigwait(&st_sigset, &sig_num);

    if (ret_sigwait != 0)
    {
      ret_sigwait = -1;
    }
    // check_err::check("Sv::th_func() -> sigwait()", ret_sigwait, -1);

    this_p->update_boom_map();
  }

  return NULL;
}

void Sv::update_boom_map()
{
  cout << "Sv::update_boom_map()" << endl;

  for (int i = 0; i < 13; i++)
  {
    for (int j = 0; j < 15; j++)
    {
      if (this->shm_p->arr[i][j] == 'W')
      {
        this->shm_p->arr[i][j] = ' ';
      }
    }
  }

  vector<struct st_boom> &boom_all = this->ch.get_boom();
  if (boom_all.empty())
  {
    cout << "if (boom_all.empty())" << endl;
    return;
  }
  else
  {
    for (auto &v : boom_all)
    {
      v.t--;
      cout << v.t << endl;
      cout << v.ox << endl;
      if (v.t <= 0 && v.ox == true)
      {
        // 풍선 시간 0 이하이고
        // 현재 살아있는 풍선이면 상태 사망으로 변경
        v.ox = false;
        boom_boom(v);
        // 풍선 터지는거 구현
        // 풍선 터진거 지우면..
        // 시간 복잡도 더 안좋아 질 듯
        // 어자피 한 겜에 풍선 몇 천개 터르릴것 도 아니고 걍 검사하자
      }
    }
    if (this->ch.get_flag_ch_1() == false)
    {
      pair<int, int> yx = this->ch.get_yx_1();
      this->shm_p->arr[yx.first][yx.second] = 'X';
    }

    if (this->ch.get_flag_ch_2() == false)
    {
      pair<int, int> yx = this->ch.get_yx_2();
      this->shm_p->arr[yx.first][yx.second] = 'X';
    }
  }
  return;
}

bool Sv::boom_over(const int &y, const int &x)
{
  if (y < 0 || y >= 13 || x < 0 || x >= 15)
  {
    return true;
  }
  return false;
}

void Sv::boom_boom(struct st_boom &boom)
{
  cout << "Sv::boom_boom()" << endl;
  this->visitor.assign(13, vector<int>(15, -1));
  queue<struct st_boom> q;
  q.push(boom);
  visitor[q.front().yx.first][q.front().yx.second] = 1;
  this->shm_p->arr[q.front().yx.first][q.front().yx.second] = 'W';

  while (!q.empty())
  {
    unordered_map<int, bool> un_mp = {
        {8, false}, {6, false}, {2, false}, {4, false}};
    int cy = q.front().yx.first;
    int cx = q.front().yx.second;
    int c_pw = q.front().pw;
    q.pop();

    for (int i = 0; i < c_pw; i++)
    {
      int ny = cy + dy[i];
      int nx = cx + dx[i];

      if (dy[i] < 0 && un_mp[8] == true)
      {
        continue;
      }
      else if (dx[i] >= 1 && un_mp[6] == true)
      {
        continue;
      }
      else if (dy[i] >= 1 && un_mp[2] == true)
      {
        continue;
      }
      else if (dx[i] < 0 && un_mp[4] == true)
      {
        continue;
      }

      if (this->boom_over(ny, nx) || this->shm_p->arr[ny][nx] == '^' ||
          this->shm_p->arr[ny][nx] == '&')
      {
        if (dy[i] < 0 && dx[i] == 0)
        {
          un_mp[8] = true;
        }
        else if (dy[i] == 0 && dx[i] >= 1)
        {
          un_mp[6] = true;
        }
        else if (dy[i] >= 1 && dx[i] == 0)
        {
          un_mp[2] = true;
        }
        else if (dy[i] == 0 && dx[i] < 0)
        {
          un_mp[4] = true;
        }
      }
      else if (this->shm_p->arr[ny][nx] == 'W')
      {
        continue;
      }
      else if (this->shm_p->arr[ny][nx] == '*')
      {
        pair<int, int> yx;
        yx.first = ny;
        yx.second = nx;

        struct st_boom &boom_p = boom_join(yx);
        boom_p.ox = false;
        q.push(boom_p);

        visitor[ny][nx] = 1;
        this->shm_p->arr[ny][nx] = 'W';
      }
      else if (this->shm_p->arr[ny][nx] == ' ' ||
               this->shm_p->arr[ny][nx] == '#' ||
               this->shm_p->arr[ny][nx] == '%' ||
               this->shm_p->arr[ny][nx] == '@')
      {
        visitor[ny][nx] = 1;
        this->shm_p->arr[ny][nx] = 'W';
      }
      else if (this->shm_p->arr[ny][nx] == '1' ||
               this->shm_p->arr[ny][nx] == '3')
      {
        this->ch.set_flag_ch_1(false);
        visitor[ny][nx] = 1;
        this->shm_p->arr[ny][nx] = 'W';
      }
      else if (this->shm_p->arr[ny][nx] == '2' ||
               this->shm_p->arr[ny][nx] == '4')
      {
        this->ch.set_flag_ch_2(false);
        visitor[ny][nx] = 1;
        this->shm_p->arr[ny][nx] = 'W';
      }
    }
  }
}

struct st_boom &Sv::boom_join(pair<int, int> &yx)
{
  vector<struct st_boom> &boom_all = this->ch.get_boom();
  auto it = find_if(boom_all.begin(), boom_all.end(),
                    [&](struct st_boom bbb)
                    {
                      if (bbb.yx == yx)
                      {
                        return true;
                      }
                      return false;
                    });
  return *it;
}

/*
빈 공간 : 그냥 비워둠
집(못부심) : ^
레고블럭 : #
밀리는 상자 : %
나무(못부심) : &
수풀 : @
*/

/*
t 0 된 얘 있으면
근대 폭탄 터지면서 그 물줄기가 좀 보여야 대는거 아님?
물줄기 생성했다가 다시 삭제 시켜야대는대
...
다음 알람 오기 전까지 물줄기 맵에 유지시키고
다음 알람 오면 그 떄 전에 물줄기 삭제 시키고
이런식으로?

폭탄 터지고 다른 물풍선에 닿으면 그 물풍선도 터져야댐
이거 어떻게?
-> 터지면 해당 좌표 기준 4방향 pw 검사 해서 닿는 물풍선 있으면 터트리기

물풍선 대기시간 5초
물줄기 보이는 시간 1초

상대 물풍선 터진 것도 내 물풍선이랑 상호작용 해야댐

void Sv::sig_al_func(int sig, siginfo_t *info, void *vp)
{
}
*/

void Sv::set_cmd_1_Sv(const int &cmd, const int &flag)
{
  this->ch.set_cmd_1(cmd, flag);
  return;
}

void Sv::set_cmd_2_Sv(const int &cmd, const int &flag)
{
  this->ch.set_cmd_2(cmd, flag);
  return;
}

void Sv::set_boom_1_Sv(const int &cmd)
{
  this->ch.set_boom_1(cmd);
  return;
}

void Sv::set_boom_2_Sv(const int &cmd)
{
  this->ch.set_boom_2(cmd);
  return;
}

struct shm_arr *Sv::get_shm_p()
{
  return this->shm_p;
}

const bool &Sv::get_flag_ch_1_Sv()
{
  return this->ch.get_flag_ch_1();
}

const bool &Sv::get_flag_ch_2_Sv()
{
  return this->ch.get_flag_ch_2();
}

void Sv::set_map()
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
  village[0][0] = '1';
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
  // village[1][0] = ' ';
  village[1][0] = '@';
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
  // village[11][14] = ' ';
  village[11][14] = '%';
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
  village[12][14] = '2';
  //========================================
  //========================================
  for (int i = 0; i < 13; i++)
  {
    for (int j = 0; j < 15; j++)
    {
      this->shm_p->arr[i][j] = this->village[i][j];
    }
  }
  return;
}
