#ifndef _MY_GL_WINDOW_H_
#define _MY_GL_WINDOW_H_
#include <FL/Fl.H>
#include <FL/Fl_Gl_Window.H>
#include <FL/gl.h>
class MyGLWindow : public Fl_Gl_Window
{
    void draw();
    int handle(int);

public:
    MyGLWindow(int X, int Y, int W, int H, const char* L);
    void SaveCurrentContent();
    void RestoreContent();
    int windowWidth, windowHeight;
    int drawWidth, drawHeight;
    int mx, my;
    int isAnEvent;
    int eventToDo;
    int curColor;
    unsigned char* buf, * bitstart;
};
#endif
