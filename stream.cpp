#include <chrono>
#include <sys/mman.h>
#include <thread>

//==========================================

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <map>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>
//====================C++===================

#include <ctype.h>
#include <fcntl.h> // open()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/stat.h> // mode_t
#include <sys/types.h>
#include <unistd.h> // write(), close()
//=====================C=====================

using namespace std;

class Exception
{
private:
  string err_type;
  string err_name;
  int err_no;

public:
  Exception(const string &err_type, string &err_name, int err_no)
  {
    this->err_type = err_type;
    this->err_name = err_name;
    this->err_no = err_no;
  }

  ~Exception()
  {
  }

  const string &get_err_type() const
  {
    return this->err_type;
  }
  const string &get_err_name() const
  {
    return this->err_name;
  }
  const int &get_err_no() const
  {
    return this->err_no;
  }
};

class check_err
{
private:
public:
  check_err()
  {
  }

  ~check_err()
  {
  }

  template <typename T> static int check(const char *name, T ret, T f_value)
  {
    if (ret == f_value)
    {
      string s_name = name;
      string err_name = strerror(errno);
      Exception err(s_name, err_name, errno);
      throw err;
    }
    printf("success %s\n", name);
    return 0;
  }

  template <typename T>
  static int check_ENOENT(const char *name, T ret, T f_value)
  {
    if (ret == f_value && errno != ENOENT)
    {
      string s_name = name;
      string err_name = strerror(errno);
      Exception err(s_name, err_name, errno);
      throw err;
    }
    printf("success %s\n", name);
    return 0;
  }

  template <typename T> static int check(const string name, T ret, T f_value)
  {
    if (ret == f_value)
    {
      string s_name = name;
      string err_name = strerror(errno);
      Exception err(s_name, err_name, errno);
      throw err;
    }
    printf("success %s\n", name.c_str());
    return 0;
  }
};

struct shm_arr
{
  char arr[13][15];
};

void col_compare(string &col, const char &tmp_c)
{
  string red = "\033[31m";  // 1 물풍선 겹침
  string blue = "\033[34m"; // 2 ''

  string green = "\033[32m";  // @ 수풀
  string pupple = "\033[35m"; // 못부시는 물체

  string sky = "\033[36m"; // 부실 수 있는 물체

  string reset = "\033[0m"; // 부실 수 있는 물체

  if (tmp_c == '3')
  {
    col = red;
  }
  else if (tmp_c == '4')
  {
    col = blue;
  }
  else if (tmp_c == '^' || tmp_c == '&')
  {
    col = pupple;
  }
  else if (tmp_c == '@')
  {
    col = green;
  }
  else if (tmp_c == '#' || tmp_c == '%')
  {
    col = sky;
  }
  return;
}

int main()
{
  try
  {
    const char *red = "\033[31m";  // 1 물풍선 겹침
    const char *blue = "\033[34m"; // 2 ''

    const char *green = "\033[32m";  // @ 수풀
    const char *pupple = "\033[35m"; // 못부시는 물체

    const char *sky = "\033[36m"; // 부실 수 있는 물체

    const char *bk_red = "\033[41m";

    const char *white = "\033[37m"; // 부실 수 있는 물체

    const char *reset = "\033[0m"; // 부실 수 있는 물체
    int shm_fd = shm_open("/shm_map", O_RDONLY, 0);
    check_err::check("shm_open()", shm_fd, -1);

    struct shm_arr *shm_p =
        (struct shm_arr *)mmap(NULL, 4096, PROT_READ, MAP_SHARED, shm_fd, 0);
    check_err::check("mmap()", (void *)shm_p, (void *)-1);

    int fps = 30;
    int fps_ms = 1000 / fps;
    int win_who = 0;

    int fifo_fd = open("fifo_game", O_RDWR);
    check_err::check("open()", fifo_fd, -1);

    int fd_epoll = epoll_create1(0);
    check_err::check("epoll_create1()", fd_epoll, -1);

    struct epoll_event st_epoll_event = {};
    st_epoll_event.events = EPOLLIN;
    st_epoll_event.data.fd = fd_epoll;

    int ret_epoll_ctl =
        epoll_ctl(fd_epoll, EPOLL_CTL_ADD, fifo_fd, &st_epoll_event);
    check_err::check("epoll_ctl()", ret_epoll_ctl, -1);

    struct epoll_event st_ep_evn_wait = {};

    while (1)
    {
      int ret_ep_wait = epoll_wait(fd_epoll, &st_ep_evn_wait, 1, 0);

      if (ret_ep_wait >= 1)
      {
        char buf[64];
        memset(buf, 0, 64);

        int ret_read = read(fifo_fd, &buf, 64);
        check_err::check("read()", ret_read, -1);

        if (strcmp(buf, "1") == 0)
        {
          win_who = 1;
        }
        else if (strcmp(buf, "2") == 0)
        {
          win_who = 2;
        }
        else if (strcmp(buf, "3") == 0)
        {
          win_who = 3;
        }

        for (int i = 0; i < 13; i++)
        {
          for (int j = 0; j < 15; j++)
          {
            char tmp_c = (*shm_p).arr[i][j];
            // col_compare(col, tmp_c);

            if (tmp_c == '3')
            {
              printf("%s%c%s", red, tmp_c, reset);
            }
            else if (tmp_c == '4')
            {
              printf("%s%c%s", blue, tmp_c, reset);
            }
            else if (tmp_c == '^' || tmp_c == '&')
            {
              printf("%s%c%s", pupple, tmp_c, reset);
            }
            else if (tmp_c == '@')
            {
              printf("%s%c%s", green, tmp_c, reset);
            }
            else if (tmp_c == '#' || tmp_c == '%')
            {
              printf("%s%c%s", sky, tmp_c, reset);
            }
            else if (tmp_c == 'G')
            {
              printf("%s%s%c%s", bk_red, white, tmp_c, reset);
            }
            else
            {
              printf("%c", tmp_c);
            }
          }
          printf("\n");
        }

        sleep(3);
        break;
      }
      else if (ret_ep_wait == -1)
      {
        check_err::check("epoll_ctl()", ret_epoll_ctl, -1);
      }

      auto t_start = chrono::steady_clock::now();

      for (int i = 0; i < 13; i++)
      {
        for (int j = 0; j < 15; j++)
        {
          char tmp_c = (*shm_p).arr[i][j];
          // col_compare(col, tmp_c);

          if (tmp_c == '3')
          {
            printf("%s%c%s", red, tmp_c, reset);
          }
          else if (tmp_c == '4')
          {
            printf("%s%c%s", blue, tmp_c, reset);
          }
          else if (tmp_c == '^' || tmp_c == '&')
          {
            printf("%s%c%s", pupple, tmp_c, reset);
          }
          else if (tmp_c == '@')
          {
            printf("%s%c%s", green, tmp_c, reset);
          }
          else if (tmp_c == '#' || tmp_c == '%')
          {
            printf("%s%c%s", sky, tmp_c, reset);
          }
          else if (tmp_c == 'G')
          {
            printf("%s%s%c%s", bk_red, white, tmp_c, reset);
          }
          else
          {
            printf("%c", tmp_c);
          }
        }
        printf("\n");
      }

      auto t_end = chrono::steady_clock::now();
      auto off =
          chrono::duration_cast<chrono::milliseconds>(t_end - t_start).count();

      int i_sleep = fps_ms - off;
      // int i_sleep = 1000;

      if (i_sleep > 0)
      {
        this_thread::sleep_for(chrono::milliseconds(i_sleep));
      }
      cout << "\033[2J\033[H";
    }

    cout << "\033[2J\033[H";
    const char *game_over = "Game Over ...\n";
    const char *win_p;

    if (win_who == 1)
    {
      win_p = "Win Player :: 1\n";
    }
    else if (win_who == 2)
    {
      win_p = "Win Player :: 2\n";
    }
    else if (win_who == 3)
    {
      win_p = "Draw Game \n";
    }

    for (int i = 0; i < 10; i++)
    {
      cout << game_over << endl;
      this_thread::sleep_for(chrono::milliseconds(300));
      cout << win_p << endl;
      this_thread::sleep_for(chrono::milliseconds(300));
    }
    cout << "\033[2J\033[H";

    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << "Game End ..." << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << endl;

    string buf_end = "end";
    int ret_write = write(fifo_fd, buf_end.c_str(), buf_end.size());
    check_err::check("write()", ret_write, -1);

    int ret_close_fifo = close(fifo_fd);
    check_err::check("close()", ret_close_fifo, -1);

    int ret_munmap = munmap(shm_p, 4096);
    check_err::check("munmap()", ret_munmap, -1);

    int ret_close = close(shm_fd);
    check_err::check("close()", ret_close, -1);
  }
  catch (Exception err)
  {
    printf("err type == %s\n"
           "err name == %s\n"
           "err no ==%d\n",
           err.get_err_type().c_str(), err.get_err_name().c_str(),
           err.get_err_no());
    return 0;
  }
  return 0;
}
