#pragma once

#include "shapes.h"
#include "utils.h"
#include <vector>

struct App{
  Mode mode = Mode::View;
  SubMode subMode = SubMode::None;

  int hoverIndex = -1;
  int selectedIndex = -1;

  int width = 1200;
  int height = 1200;

  Point mousePos = {0, 0};
  Point startPos = {0, 0};

  bool drawing = false;
  bool mouseDown = false;

  bool hasPrevie = false;
  Shape preview;
  std::vector<Shape> shapes;

  bool mouseWheel = false;
  int mouseWheelValue = 0;

  std::vector<Point> freePoly;
  bool startFreePoly = false;
};

static App appConfig;

int runPaintApplication(int argc, char** argv);
