#include "UI.h"

using namespace std;

int main()
{
  Ch ch;
  Sv sv(ch);
  sv.open_s();
  UI ui(sv);
  ui.run();
  return 0;
}