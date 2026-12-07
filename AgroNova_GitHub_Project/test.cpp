#include <cassert>
#include <cmath>
#include <iostream>
#include "Greenhouse/control.h"

int main() {
  struct Step { float t, h, soil, light; int p, f, l, v; };
  const float N = NAN;
  Step seq[17] = {
    {25, 60, 55, 70, 0, 0, 0, 1},
    {25, 60, 30, 70, 1, 0, 0, 1},
    {25, 60, 38, 70, 1, 0, 0, 1},
    {25, 60, 45, 70, 0, 0, 0, 1},
    {25, 60, 38, 70, 0, 0, 0, 1},
    {30, 60, 55, 70, 0, 1, 0, 1},
    {27, 71, 55, 70, 0, 1, 0, 1},
    {27, 70, 55, 70, 0, 0, 0, 1},
    {25, 80, 55, 70, 0, 1, 0, 1},
    {28, 65, 55, 70, 0, 1, 0, 1},
    {25, 60, 55, 25, 0, 0, 1, 1},
    {25, 60, 55, 39, 0, 0, 1, 1},
    {25, 60, 55, 40, 0, 0, 0, 1},
    {34, 86, 25, 15, 1, 1, 1, 1},
    {N,  N,  25, 15, 0, 0, 0, 0},
    {25, 60, 55, 70, 0, 0, 0, 1},
    {25, 102,55, 70, 0, 0, 0, 0}
  };
  State st;
  std::cout << "step,pump,fan,lamp,valid\n";
  for (int i = 0; i < 17; ++i) {
    st = decide(seq[i].t, seq[i].h, seq[i].soil, seq[i].light, st);
    assert((int)st.pump == seq[i].p && (int)st.fan == seq[i].f &&
           (int)st.lamp == seq[i].l && (int)st.valid == seq[i].v);
    std::cout << (i + 1) << "," << st.pump << "," << st.fan << ","
              << st.lamp << "," << st.valid << "\n";
  }
  return 0;
}
