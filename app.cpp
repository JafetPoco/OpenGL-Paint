#include "app.h"
#include "shapes.h"
#include "algorithm.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <GL/freeglut_ext.h>
#include <GL/freeglut_std.h>
#include <GL/gl.h>
#include <cstddef>
#include <cstdlib>

void DrawLine(Shape lineShape){
  line(lineShape.localPoints[0], lineShape.localPoints[1]);
}

void DrawCircle(Shape circleShape){
  circle(circleShape.localPoints[0], circleShape.radius);
}

void DrawRect(Shape rectShape){
  Point p1 = rectShape.localPoints[0];
  Point p3 = rectShape.localPoints[1];
  Point p2(p3.x, p1.y);
  Point p4(p1.x, p3.y);
  line(p1, p2);
  line(p2, p3);
  line(p3, p4);
  line(p4, p1);
}

void DrawPoly(Shape polyShape){
  int i;
  for(i=0; i<polyShape.numEdges-1; i++){
    line(polyShape.localPoints[i], polyShape.localPoints[i+1]);
  }
  line(polyShape.localPoints[i], polyShape.localPoints[0]);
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

    if(appConfig.mode != Mode::View && appConfig.mode != Mode::Select){
      appConfig.drawing = true;
      appConfig.hasPrevie = false;
    }

    if(appConfig.mode == Mode::Polygon){
      appConfig.mouseWheel = true;
      appConfig.mouseWheelValue = 3;
    }

  } else if (state == GLUT_UP){
    appConfig.mouseDown = false;
    saveDrawing();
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
      setMode(Mode::Select);
      break;
    case 'v':
    case 'V':
      setMode(Mode::View);
      break;
  }
}

void drawShapeOutline(const Shape &s){
  switch (s.type) {
    case ShapeType::Line:
      DrawLine(s);
      break;
    case ShapeType::Circle:
      DrawCircle(s);
      break;
    case ShapeType::Rect:
      DrawRect(s);
      break;
    case ShapeType::Polygon:
      DrawPoly(s);
    default:
      break;
  }
}

void drawHighlight(const Shape &s, const Color &c){
  glColor3f(c.r, c.g, c.b);
  drawShapeOutline(s);
}

void drawScene(){
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();

  for(Shape &s : appConfig.shapes){
    glColor3f(s.color.r, s.color.g, s.color.b);
    drawShapeOutline(s);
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

void mouseWheel(int wheel, int direction, int x, int y){
  if(appConfig.mode != Mode::Polygon){
    return;
  }
  
  if(appConfig.mouseWheel){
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
