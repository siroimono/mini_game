#include <bits/stdc++.h>

using namespace std;

vector<vector<int>> visitor;
vector<vector<int>> vmap;
map<pair<int, int>, pair<int, int>> mp;
vector<pair<int, int>> ret;

pair<int, int> target;

vector<int> dy{-1, 0, 1, 0};
vector<int> dx{0, 1, 0, -1};

bool over(int y, int x)
{
  if (y < 0 || y >= 13 || x < 0 || x >= 15)
  {
    return true;
  }
  return false;
}

void gost(int sy, int sx)
{
  queue<pair<int, int>> q;
  q.push({sy, sx});
  visitor[sy][sx] = 1;

  while (!q.empty())
  {
    int cy = q.front().first;
    int cx = q.front().second;
    q.pop();

    for (int i = 0; i < 4; i++)
    {
      int ny = cy + dy[i];
      int nx = cx + dx[i];

      if (over(ny, nx) || visitor[ny][nx] != -1)
      {
        continue;
      }
      else
      {
        visitor[ny][nx] = 1;
        q.push({ny, nx});
        mp[{ny, nx}] = {cy, cx};
        if (target == pair<int, int>({ny, nx}))
        {
          return;
        }
      }
    }
  }
  return;
}

void print(pair<int, int> pa)
{
  if (mp.find(pa) != mp.end())
  {
    // cout << "y : " << pa.first << "   x : " << pa.second << endl;
    ret.push_back(pa);
    print(mp[pa]);
  }
}

int main()
{
  vmap.assign(13, vector<int>(15, 0));
  visitor.assign(13, vector<int>(15, -1));

  for (int i = 0; i < 13; i++)
  {
    for (int j = 0; j < 15; j++)
    {
      string buf_wait;
      getline(cin, buf_wait);
      target.first = i;
      target.second = j;

      for (int z = 0; z < 13; z++)
      {
        for (int v = 0; v < 15; v++)
        {
          if (pair<int, int>({z, v}) != target)
          {
            visitor.assign(13, vector<int>(15, -1));
            ret.clear();
            gost(z, v);
            print(target);
            if (ret.size() >= 2)
            {
              cout << "===================" << endl;
              cout << "Gost ";
              cout << "y : " << target.first << "   x : " << target.second
                   << endl;

              cout << "y : " << (ret[1].first) << "   x : " << (ret[1].second)
                   << endl;
              cout << "Char ";
              cout << "y : " << z << "   x : " << v << endl;
              cout << "===================" << endl;
            }
          }
          mp.clear();
        }
      }
    }
  }
  // 고스트 -> 캐릭터
  // 맵 전체 경우의 수 최단거리 출력 완료
  // 해당 좌표 등록해서 계산없이 바로 진행할 수 있도록
  // game에 업뎃 필요.
  return 0;
}