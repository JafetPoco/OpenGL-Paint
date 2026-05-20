#include "app.h"
#include "shapes.h"
#include "algorithm.h"
#include <GL/freeglut.h>
#include <GL/freeglut_std.h>
#include <GL/gl.h>
#include <cstdlib>

void DrawLine(Shape lineShape){
  line(lineShape.localPoints[0], lineShape.localPoints[1]);
}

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

    if(appConfig.mode == Mode::Line){
      appConfig.drawing = true;
      appConfig.hasPrevie = false;
    }

  } else if (state == GLUT_UP){

    appConfig.mouseDown = false;
    saveDrawing();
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

  if(appConfig.mode == Mode::Line){
    appConfig.hasPrevie = true;
    appConfig.preview = makeLine(appConfig.startPos, appConfig.mousePos);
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
}

void keyboardDown(unsigned char key, int, int){
  switch (key) {
    case 27:
      std::exit(0);
    case '1':
      setMode(Mode::Line);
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
    DrawLine(s);
  }

  if(appConfig.hasPrevie){
    DrawLine(appConfig.preview);
  }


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
