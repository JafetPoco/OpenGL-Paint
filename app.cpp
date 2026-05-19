#include "app.h"
#include <GL/freeglut.h>


void drawScene(){
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();
  //Draw Here!!!
  glutSwapBuffers();
}

void initGlut(int argc, char** argv){
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowSize(appConfig.width, appConfig.height);
  glutCreateWindow("Paint");
  glutDisplayFunc(drawScene);
  // glutReshapeFunc(reshape);
  // glutMouseFunc(mouseButton);
  // glutMotionFunc(mouseMotion);
  // glutPassiveMotionFunc(passiveMotion);
  // glutKeyboardFunc(keyboardDown);
  // glutKeyboardUpFunc(keyboardUp);

  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  }

int runPaintApplication(int argc, char** argv){
  initGlut(argc, argv);
  glutMainLoop();
  return 0;
}
