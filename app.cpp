#include "app.h"
#include "shapes.h"
#include <GL/freeglut.h>
#include <GL/freeglut_std.h>
#include <GL/gl.h>
#include <iostream>

void DrawLine(Point start, Point end){
  //Shape s = makeLine(start, end);
  
  glColor3f(0.0f, 1.0f, 0.0f);

  int x0 = start.x, y0 = start.y;
  int x1 = end.x, y1 = end.y;

  int dx = x1 - x0;
  int dy = y1 - y0;

  int stepX = (dx >= 0) ? 1 : -1;
  int stepY = (dy >= 0) ? 1 : -1;

  dx = abs(dx);
  dy = abs(dy);

  glBegin(GL_POINTS);

  if (dx >= dy) {  // Pendiente <= 1
    int p = 2 * dy - dx;
    int y = y0;

    for (int x = x0; x != x1; x += stepX) {
      glVertex2i(x, y);
      if (p <= 0) {
        p += 2 * dy;
      } else {
        p += 2 * (dy - dx);
        y += stepY;
      }
    }
  } else {  // Pendiente > 1
    int p = 2 * dx - dy;
    int x = x0;

    for (int y = y0; y != y1; y += stepY) {
      glVertex2i(x, y);
      if (p <= 0) {
        p += 2 * dx;
      } else {
        p += 2 * (dx - dy);
        x += stepX;
      }
    }
  }

  glVertex2i(x1, y1);
  glEnd();
}

void mouseButton(int button, int state, int x, int y){
  if (button != GLUT_LEFT_BUTTON){
    std::cerr<<"Boton mouse incorrecto\n";
    return;
  }
  
  const Point pos(x, y);
  appConfig.mousePos = pos;
  
  if(state == GLUT_DOWN){
    appConfig.startPos = pos;
    appConfig.mouseDown = true;
    appConfig.drawing = true;
  } else if (state == GLUT_UP){
    appConfig.mouseDown = false;
    appConfig.drawing = false;
  }

  glutPostRedisplay();

}

void mouseMotion(int x, int y){
  if(!appConfig.mouseDown){
    return;
  }

  Point pos(x, y);
  appConfig.mousePos = pos;
  
  std::cout<<"d: "<<appConfig.startPos.x<<", "<<appConfig.startPos.y<<"  f: "<<pos.x<<", "<<pos.y<<"\n";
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

void drawScene(){
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();

  if(appConfig.mouseDown){
    DrawLine(appConfig.startPos, appConfig.mousePos);
  }
  
  // DrawLine({0, 0}, {600, 600});
  // glBegin(GL_LINE_LOOP);
  // glVertex2i(100, 100);
  // glVertex2i(100, 400);
  // glEnd();

  glutSwapBuffers();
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
  // glutPassiveMotionFunc(passiveMotion);
  // glutKeyboardFunc(keyboardDown);
  // glutKeyboardUpFunc(keyboardUp);

  glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
  //glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  }

int runPaintApplication(int argc, char** argv){
  initGlut(argc, argv);
  glutMainLoop();
  return 0;
}
