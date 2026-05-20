#pragma once

#include "utils.h"

struct App{
  Mode mode = 

  int width = 1200;
  int height = 1200;

  Point mousePos = {0, 0};
  Point startPos = {0, 0};

  bool drawing = false;
  bool mouseDown = false;

};

static App appConfig;

int runPaintApplication(int argc, char** argv);
