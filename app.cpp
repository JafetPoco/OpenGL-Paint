#include "app.h"
#include "algorithm.h"
#include "shapes.h"
#include "draw.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <GL/freeglut_ext.h>
#include <GL/freeglut_std.h>
#include <GL/gl.h>
#include <cstddef>
#include <cstdlib>
#include <iostream>


int pickShape(Point &p);

void saveDrawing(){
  if(appConfig.hasPrevie){
    Shape shape = appConfig.preview;
    appConfig.shapes.push_back(shape);
    appConfig.hasPrevie = false;
  }

}

void mouseButton(int button, int state, int x, int y){
  if (button != GLUT_LEFT_BUTTON){
    return;
  }
  
  const Point pos(x, y);
  appConfig.mousePos = pos;
  
  if(state == GLUT_DOWN){
    appConfig.startPos = pos;
    appConfig.mouseDown = true;

    if(appConfig.mode == Mode::Select){
      appConfig.selectedIndex = pickShape(appConfig.mousePos);
      if(appConfig.selectedIndex != -1){
        appConfig.subMode = SubMode::Traslate;
      }
    }

    if(appConfig.mode != Mode::View && appConfig.mode != Mode::Select){
      appConfig.drawing = true;
      appConfig.hasPrevie = false;
    }

    if(appConfig.mode == Mode::FreePoly){
      appConfig.freePoly.push_back(pos);
    }

    if(appConfig.mode == Mode::Polygon){
      appConfig.mouseWheel = true;
      appConfig.mouseWheelValue = 3;
    }

  } else if (state == GLUT_UP){
    appConfig.mouseDown = false;
    if(appConfig.mode != Mode::FreePoly){
      saveDrawing();
    }

    if(appConfig.mode == Mode::Select && appConfig.subMode == SubMode::Traslate){
      appConfig.subMode = SubMode::None;
    }
    appConfig.drawing = false;
    appConfig.mouseWheel = false;
  }

  glutPostRedisplay();

}

void mouseMotion(int x, int y){
  if(!appConfig.mouseDown){
    return;
  }

  Point pos(x, y);
  appConfig.mousePos = pos;

  if(appConfig.drawing){
    appConfig.hasPrevie = true;
    if(appConfig.mode == Mode::Line){
      appConfig.preview = makeLine(appConfig.startPos, appConfig.mousePos);
    }

    if(appConfig.mode == Mode::Circle){
      Point rest = appConfig.startPos - pos;
      int radius = static_cast<int>(length(rest));
      appConfig.preview = makeCircle(appConfig.startPos, radius);
    }

    if(appConfig.mode == Mode::Rect){
      appConfig.preview = makeRectangle(appConfig.startPos, appConfig.mousePos);
    }

    if(appConfig.mode == Mode::Polygon){
      Point rest = appConfig.startPos - pos;
      int radius = static_cast<int>(length(rest));
      appConfig.preview = makePoligon(appConfig.startPos, appConfig.mousePos, radius, appConfig.mouseWheelValue);
    }
  }

  if(appConfig.mode == Mode::Select && appConfig.subMode == SubMode::Traslate){
    Point rest = pos - appConfig.startPos;
    Shape *s = &appConfig.shapes[static_cast<size_t>(appConfig.selectedIndex)];
    s->transform.position = rest;
    updatePoints(*s);
    appConfig.startPos = pos;
  }

  glutPostRedisplay();
  return;
}

void reshape(int w, int h) {
  appConfig.width = std::max(1, w);
  appConfig.height = std::max(1, h);

  glViewport(0, 0, appConfig.width, appConfig.height);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0.0, static_cast<double>(appConfig.width), static_cast<double>(appConfig.height), 0.0, -1.0, 1.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

void setMode(Mode mode){
  appConfig.mode = mode;
  appConfig.drawing = false;
  if(mode == Mode::FreePoly){
    appConfig.startFreePoly = true;
  }
}

void setSubmode(SubMode submode){
  appConfig.subMode = submode;
}

void closeFreeShape(){
  Shape s;
  s.type = ShapeType::FreePoly;
  s.localPoints = appConfig.freePoly;
  s.localPoints.push_back(appConfig.freePoly[0]);
  s.color.White();

  appConfig.shapes.push_back(s);

  appConfig.startFreePoly = false;
  appConfig.freePoly.clear();
}

void keyboardDown(unsigned char key, int, int){
  switch (key) {
    case 27:
      std::exit(0);
    case '1':
      setMode(Mode::Line);
      break;
    case '2':
      setMode(Mode::Circle);
      break;
    case '3':
      setMode(Mode::Rect);
      break;
    case '4':
      setMode(Mode::Polygon);
      break;
    case '5':
      setMode(Mode::FreePoly);
      break;
    case 32:
      setMode(Mode::View);
      closeFreeShape();
      break;
    case '6':
      setMode(Mode::Select);
      break;
    case 'r':
    case 'R':
      setSubmode(SubMode::ColorR);
      break;
    case 'g':
    case 'G':
      setSubmode(SubMode::ColorG);
      break;
    case 'b':
    case 'B':
      setSubmode(SubMode::ColorB);
      break;
    case 'v':
    case 'V':
      setMode(Mode::View);
      break;
  }
}

void drawScene(){
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();

  for(Shape &s : appConfig.shapes){
    glColor3f(s.color.r, s.color.g, s.color.b);
    drawShapeOutline(s);
    drawFillShape(s);
  }

  if(appConfig.startFreePoly){
    int numPoints = appConfig.freePoly.size();
    if(numPoints >= 1){
      for(size_t i = 0; i < static_cast<size_t>(numPoints-1); i++){
        line(appConfig.freePoly[i], appConfig.freePoly[i+1]);
      }
      line(appConfig.freePoly[numPoints-1], appConfig.mousePos);
    }
  }

  if(appConfig.hasPrevie){
    Shape shape = appConfig.preview;
    switch (shape.type) {
      case ShapeType::Line:
        DrawLine(shape);
        break;
      case ShapeType::Circle:
        DrawCircle(shape);
        break;
      case ShapeType::Rect:
        DrawRect(shape);
        break;
      case ShapeType::Polygon:
        DrawPoly(shape);
        break;
      default:
        break;
    }
  }

  if (appConfig.hoverIndex >= 0 && appConfig.hoverIndex != appConfig.selectedIndex) {
    Color blue(0.0f, 0.5, 1.0f);
    drawHighlight(appConfig.shapes[appConfig.hoverIndex], blue);
  }

  if (appConfig.selectedIndex >= 0) {
    Color red(1.0f, 0.2f, 0.2f);
    drawHighlight(appConfig.shapes[appConfig.selectedIndex], red);
  }

  glutSwapBuffers();
}

void incrementRGB(int direction){
  Shape *selectShape = &appConfig.shapes[appConfig.selectedIndex];
  float increment = (direction > 0) ? 0.05f : -0.05f;
  std::cout<<"origin: "<<direction<<"\ncalculate: "<<increment<<"\n";
  switch (appConfig.subMode) {
    case SubMode::ColorR:
      selectShape->color.r += increment;
      break;
    case SubMode::ColorG:
      selectShape->color.g += increment;
      break;
    case SubMode::ColorB:
      selectShape->color.b += increment;
      break;
    default:
      return;
  }
}

void mouseWheel(int wheel, int direction, int x, int y){
  if(appConfig.mode == Mode::Select){
    if(appConfig.subMode == SubMode::None){
      return;
    }

    incrementRGB(direction);
  } else if (appConfig.mode == Mode::Polygon){
    appConfig.mouseWheelValue += direction;
    if(appConfig.mouseWheelValue < 3){
      appConfig.mouseWheelValue = 3;
    }

  }

}

int pickShape(Point &p){
  for(int i = appConfig.shapes.size()-1; i>=0; i--){
    if(hitShape(appConfig.shapes[static_cast<size_t>(i)], p, 6.0f)){
      return i;
    }
  }
  return -1;
}

void updateHover(Point &p){
  if(appConfig.mode != Mode::Select){
    appConfig.hoverIndex = -1;
    return;
  }

  appConfig.hoverIndex = pickShape(p);
}

void passiveMotion(int x, int y){
  const Point pos(x, y);
  appConfig.mousePos = pos;
  updateHover(appConfig.mousePos);
  glutPostRedisplay();
}

void initGlut(int argc, char** argv){
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowSize(appConfig.width, appConfig.height);
  glutCreateWindow("Paint");
  glutDisplayFunc(drawScene);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouseButton);
  glutMotionFunc(mouseMotion);
  glutMouseWheelFunc(mouseWheel);
  glutPassiveMotionFunc(passiveMotion);
  glutKeyboardFunc(keyboardDown);
  // glutKeyboardUpFunc(keyboardUp);

  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  //glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  }

int runPaintApplication(int argc, char** argv){
  initGlut(argc, argv);
  glutMainLoop();
  return 0;
}
