#include "MyGLWindow.h"
#define LEFT_MOUSE_DOWN 1
#define RIGHT_MOUSE_DOWN 2
#ifndef WIN32
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
MyGLWindow::MyGLWindow(int X, int Y, int W, int H, const char* L)
    : Fl_Gl_Window(X, Y, W, H, L)
{
    windowWidth = drawWidth = W;
    windowHeight = drawHeight = H;
    buf = new unsigned char[W * H * 3];
    memset(buf, 0, W * H * 3);
    curColor = 0;
}
static GLubyte drawColor[3][3] = { {255, 0, 0}, {0, 255, 0}, {0, 0, 255} };
void MyGLWindow::draw()
{
    if (!valid())
    {
        glClearColor(0.7f, 0.7f, 0.7f, 1.0);
        glDisable(GL_DEPTH_TEST);
        ortho();
        glClear(GL_COLOR_BUFFER_BIT); // clear the window
        windowWidth = w();
        windowHeight = h();

        int startrow = drawHeight - min(drawHeight, windowHeight);
        if (startrow < 0)
        {
            startrow = 0;
        }

        bitstart = buf + 3 * ((drawWidth * startrow));
        RestoreContent();
    }
    if (!isAnEvent)
    {
        RestoreContent();
    }
    else
    {
        isAnEvent = 0; // clear it after processing
        switch (eventToDo)
        {
        case LEFT_MOUSE_DOWN:
            glColor3ubv(drawColor[curColor]);
            glBegin(GL_QUADS);
            glVertex2d(mx, (windowHeight-my));
            glVertex2d(mx, (windowHeight-my)-20);
            glVertex2d(mx + 20, (windowHeight-my)-20);
            glVertex2d(mx + 20, (windowHeight-my));
            glEnd();
            SaveCurrentContent();
            break;
        case RIGHT_MOUSE_DOWN:
            curColor = (curColor + 1) % 3;
            break;
        }
    }
}
int MyGLWindow::handle(int event)
{
    switch (event)
    {
    case FL_PUSH:
        mx = Fl::event_x();
        my = Fl::event_y();
        if (Fl::event_button() > 1)
            eventToDo = RIGHT_MOUSE_DOWN;
        else
            eventToDo = LEFT_MOUSE_DOWN;
        isAnEvent = 1;
        redraw();
        return 1;
    default: // tell FLTK that I don't understand other events return 0;

        return 0;
    }
    return 0;
}
void MyGLWindow::SaveCurrentContent()
{
    glReadBuffer(GL_BACK);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ROW_LENGTH, drawWidth);
    glReadPixels(0, windowHeight - min(drawHeight, windowHeight),
        min(drawWidth, windowWidth), min(drawHeight, windowHeight),
        GL_RGB, GL_UNSIGNED_BYTE, bitstart);
}
void MyGLWindow::RestoreContent()
{
    glDrawBuffer(GL_BACK);
    glRasterPos2i(0, windowHeight - min(drawHeight, windowHeight));
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, drawWidth);
    glDrawPixels(min(drawWidth, windowWidth), min(drawHeight, windowHeight),
        GL_RGB, GL_UNSIGNED_BYTE, bitstart);
}
