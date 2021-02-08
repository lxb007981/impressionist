//
// paintview.h
//
// The header file for painting view of the input images
//

#ifndef PAINTVIEW_H
#define PAINTVIEW_H

#include <FL/Fl.H>
#include <FL/Fl_Gl_Window.H>
#include <FL/gl.h>
#include <GL/glu.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>
#include <time.h>
#include <numeric>
class ImpressionistDoc;

class PaintView : public Fl_Gl_Window
{
public:
	PaintView(int x, int y, int w, int h, const char* l);
	void draw();
	int handle(int event);

	void refresh();
	
	void resizeWindow(int width, int height);
	void autoPaint(bool rand, int spacing);
	void dissolve(double dissolveRatio, unsigned char* dissolvedImg, int dissolveWidth, int dissolgeHeight);
	void applyKernel(bool normalizedKernel, const std::vector<std::vector<double>>&kernel);
	void pixelFilter(std::vector<std::vector<double>>& mat);
	void SaveCurrentContent();

	void RestoreContent();
	void sendAutoPaintEvent();
	void sendDissolveEvent();
	void send_RGB_SettingEvent();
	void adjustPaintingRGB(double red, double green, double blue);
	void sendConvEvent();
	ImpressionistDoc *m_pDoc;

private:
	GLvoid* m_pPaintBitstart;
	int		m_nDrawWidth,
			m_nDrawHeight,
			m_nStartRow, 
			m_nEndRow,
			m_nStartCol, 
			m_nEndCol,
			m_nWindowWidth, 
			m_nWindowHeight;

};

#endif