#pragma once
#include <math.h>

struct State {
  bool pump = false;
  bool fan  = false;
  bool lamp = false;
  bool valid = false;
};

inline State decide(float t, float h, float soil, float light, State prev) {
  State next;
  if (!isfinite(t) || !isfinite(h) || !isfinite(soil) || !isfinite(light) ||
      t < 0 || t > 50 || h < 0 || h > 100 ||
      soil < 0 || soil > 100 || light < 0 || light > 100) {
    return next;
  }
  next.valid = true;
  next.pump  = prev.pump ? (soil < 45) : (soil <= 30);
  next.fan   = prev.fan  ? (t > 27 || h > 70) : (t >= 30 || h >= 80);
  next.lamp  = prev.lamp ? (light < 40) : (light <= 25);
  return next;
}
