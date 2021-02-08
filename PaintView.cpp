//
// paintview.cpp
//
// The code maintaining the painting view of the input images
//

#include "impressionist.h"
#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "paintview.h"
#include "ImpBrush.h"
#include "ConvolutionUtils.h"


#define LEFT_MOUSE_DOWN		1
#define LEFT_MOUSE_DRAG		2
#define LEFT_MOUSE_UP		3
#define RIGHT_MOUSE_DOWN	4
#define RIGHT_MOUSE_DRAG	5
#define RIGHT_MOUSE_UP		6
#define AUTO_PAINT			7
#define DISSOLVE			8
#define RGBSET				9
#define CONV				10


#ifndef WIN32
#define min(a, b)	( ( (a)<(b) ) ? (a) : (b) )
#define max(a, b)	( ( (a)>(b) ) ? (a) : (b) )
#endif

static int		eventToDo;
static int		isAnEvent=0;
static Point	coord;

PaintView::PaintView(int			x, 
					 int			y, 
					 int			w, 
					 int			h, 
					 const char*	l)
						: Fl_Gl_Window(x,y,w,h,l)
{
	m_nWindowWidth	= w;
	m_nWindowHeight	= h;

}


void PaintView::draw()
{/*
 * If double-buffering is enabled in the window, the back and front buffers
 * are swapped after this function is completed.
 */
	#ifndef MESA
	// To avoid flicker on some machines.
	glDrawBuffer(GL_FRONT_AND_BACK);
	#endif // !MESA

	if(!valid())
	{

		glClearColor(0.7f, 0.7f, 0.7f, 1.0);

		// We're only using 2-D, so turn off depth 
		glDisable( GL_DEPTH_TEST );

		ortho();

		glClear( GL_COLOR_BUFFER_BIT );

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}

	Point scrollpos;// = GetScrollPosition();
	scrollpos.x = 0;
	scrollpos.y	= 0;

	m_nWindowWidth	= w();
	m_nWindowHeight	= h();

	int drawWidth, drawHeight;
	drawWidth = min( m_nWindowWidth, m_pDoc->m_nPaintWidth );
	drawHeight = min( m_nWindowHeight, m_pDoc->m_nPaintHeight );

	int startrow = m_pDoc->m_nPaintHeight - (scrollpos.y + drawHeight);
	if ( startrow < 0 ) startrow = 0;

	m_pPaintBitstart = m_pDoc->m_ucPainting + 
		3 * ((m_pDoc->m_nPaintWidth * startrow) + scrollpos.x);

	m_nDrawWidth	= drawWidth;
	m_nDrawHeight	= drawHeight;

	m_nStartRow		= startrow;
	m_nEndRow		= startrow + drawHeight;
	m_nStartCol		= scrollpos.x;
	m_nEndCol		= m_nStartCol + drawWidth;

	if ( m_pDoc->m_ucPainting && !isAnEvent) 
	{
		RestoreContent();

	}

	if ( m_pDoc->m_ucPainting && isAnEvent) 
	{

		// Clear it after processing.
		isAnEvent	= 0;	

		Point source( coord.x + m_nStartCol, m_nEndRow - coord.y );
		Point target( coord.x, m_nWindowHeight - coord.y );
		
		// This is the event handler
		switch (eventToDo) 
		{
		case LEFT_MOUSE_DOWN:
			m_pDoc->updatePrev();
			m_pDoc->m_pCurrentBrush->BrushBegin( source, target );
			break;
		case LEFT_MOUSE_DRAG:
			m_pDoc->m_pCurrentBrush->BrushMove( source, target );
			break;
		case LEFT_MOUSE_UP:
			m_pDoc->m_pCurrentBrush->BrushEnd( source, target );

			SaveCurrentContent();
			RestoreContent();
			break;
		case RIGHT_MOUSE_DOWN:
			m_pDoc->m_pCurrentBrush->RightMouseBegin(source, target);
			
			break;
		case RIGHT_MOUSE_DRAG:
			RestoreContent();
			m_pDoc->m_pCurrentBrush->RightMouseMove(source, target);
			break;
		case RIGHT_MOUSE_UP:
			RestoreContent();
			m_pDoc->m_pCurrentBrush->RightMouseEnd(source, target);
			break;
		case AUTO_PAINT:
			m_pDoc->updatePrev();
			autoPaint(m_pDoc->m_pUI->getRandAutoSize(), m_pDoc->m_pUI->getAutoPaintSpace());
			SaveCurrentContent();
			RestoreContent();
			break;
		case DISSOLVE:
			m_pDoc->updatePrev();
			dissolve(m_pDoc->m_pUI->getDissolveRatio(), m_pDoc->getDissolveImage(), m_pDoc->getDissolveWidth(), m_pDoc->getDissolveHeight());
			SaveCurrentContent();
			RestoreContent();
			break;
		case RGBSET:
			m_pDoc->updatePrev();
			adjustPaintingRGB(m_pDoc->m_pUI->getRed(), m_pDoc->m_pUI->getGreen(), m_pDoc->m_pUI->getBlue());
			SaveCurrentContent();
			RestoreContent();
			break;
		case CONV:
			m_pDoc->updatePrev();
			applyKernel(m_pDoc->m_pUI->getEnableNormalizedKernel(), m_pDoc->m_pUI->getUserKernelMat());
			SaveCurrentContent();
			RestoreContent();
			break;
		default:
			printf("Unknown event!!\n");		
			break;
		}
	}

	glFlush();

	#ifndef MESA
	// To avoid flicker on some machines.
	glDrawBuffer(GL_BACK);
	#endif // !MESA

}


int PaintView::handle(int event)
{
	switch(event)
	{
	case FL_ENTER:
	    redraw();
		break;
	case FL_PUSH:
		coord.x = Fl::event_x();
		coord.y = Fl::event_y();
		if (Fl::event_button()>1)
			eventToDo=RIGHT_MOUSE_DOWN;
		else
			eventToDo=LEFT_MOUSE_DOWN;
		isAnEvent=1;
		redraw();
		break;
	case FL_DRAG:
		coord.x = Fl::event_x();
		coord.y = Fl::event_y();
		if (Fl::event_button()>1)
			eventToDo=RIGHT_MOUSE_DRAG;
		else
			eventToDo=LEFT_MOUSE_DRAG;
		isAnEvent=1;
		m_pDoc->m_pUI->m_origView->setCursor(coord);
		redraw();
		break;
	case FL_RELEASE:
		coord.x = Fl::event_x();
		coord.y = Fl::event_y();
		if (Fl::event_button()>1)
			eventToDo=RIGHT_MOUSE_UP;
		else
			eventToDo=LEFT_MOUSE_UP;
		isAnEvent=1;
		redraw();
		break;
	case FL_MOVE:
		coord.x = Fl::event_x();
		coord.y = Fl::event_y();
		m_pDoc->m_pUI->m_origView->setCursor(coord);
		break;
	default:
		return 0;
		break;

	}



	return 1;
}

void PaintView::refresh()
{
	redraw();
}

void PaintView::resizeWindow(int width, int height)
{
	resize(x(), y(), width, height);
}
void PaintView::adjustPaintingRGB(double red, double green, double blue)
{
	int size = 1;
	glPointSize(size);
	
	for (int i = 0; i < m_nWindowWidth; i+=size)
	{
		for (int j = 0; j < m_nWindowHeight; j+=size)
		{
			GLubyte color[3];
			memcpy(color, m_pDoc->GetPaintingCopyPixel(i,j), 3);

			GLubyte red1, blue1, green1;
			if ((red + color[0]) >= 0 && (red + color[0]) <= 255)
				red1 = red + color[0];
			else if ((red + color[0]) < 0)
				red1 = 0;
			else
				red1 = 255;

			if ((green + color[1]) >= 0 && (green + color[1]) <= 255)
				green1 = green + color[1];
			else if ((green + color[1]) < 0)
				green1 = 0;
			else
				green1 = 255;

			if ((blue + color[2]) >= 0 && (blue + color[2]) <= 255)
				blue1 = blue + color[2];
			else if ((blue + color[2]) < 0)
				blue1 = 0;
			else
				blue1 = 255;

			glBegin(GL_POINTS);
			glColor3ub(red1, green1, blue1);
			glVertex2d(i, j);
			glEnd();
		}
	}


}
void PaintView::autoPaint(bool rand, int spacing)
{
	ImpBrush* brush = m_pDoc->m_pCurrentBrush;
	int size = m_pDoc->getSize();
	int lineWidth = m_pDoc->getLineWidth();
	int lineAngle = m_pDoc->getLineAngle();
	if (!strcmp(brush->BrushName(), "Lines") || !strcmp(brush->BrushName(), "Scattered Lines"))
	{
		size = lineWidth;
	}
	if (size > 5 && !strcmp(brush->BrushName(), "Blur") || !strcmp(brush->BrushName(), "Sharpen"))
	{
		size -= 5;
	}
	if (!rand)
	{
		for (int i = 0; i < m_nWindowWidth; i += spacing)
		{
			for (int j = 0; j < m_nWindowHeight; j += spacing)
			{
				Point p(i, j);
				brush->BrushBegin(p, p);
			}
		}
		for (int i = 0; i < m_nWindowWidth; i += spacing)
		{
			Point p(i, m_nWindowHeight - 1);
			brush->BrushBegin(p, p);
		}
		for (int i = 0; i < m_nWindowHeight; i += spacing)
		{
			Point p(m_nWindowWidth - 1, i);
			brush->BrushBegin(p, p);
		}
	}
	else {
		std::vector<Point>paintList;
		paintList.reserve((m_nWindowWidth + 1) * (m_nWindowHeight + 1) / size / size);
		srand(time(NULL));
		int x, y;
		for (int i = 0; i < m_nWindowWidth; i += spacing)
		{
			for (int j = 0; j < m_nWindowHeight; j += spacing)
			{
				x = i + std::rand() % 30 - 15;
				y = j + std::rand() % 30 - 15;
				x = x % m_nWindowWidth;
				y = y % m_nWindowHeight;
				paintList.emplace_back(x, y);
			}
		}
		for (int i = 0; i < m_nWindowWidth; i += spacing)
		{
			paintList.emplace_back(i, m_nWindowHeight - 1);
		}
		for (int i = 0; i < m_nWindowHeight; i += spacing)
		{
			paintList.emplace_back(m_nWindowWidth - 1, i);
		}
		const int SIZE = size;
		const int LINEWIDTH = lineWidth;
		std::random_shuffle(paintList.begin(), paintList.end());
		for (auto &point : paintList) {
			if (std::rand() % 2) {
				if (size > SIZE)
				{
					size -= 1;
				}
				else {
					size += 1;
				}
			}
			if (std::rand() % 2) {
				if (lineWidth > LINEWIDTH)
				{
					lineWidth -= 1;
				}
				else {
					lineWidth += 1;
				}
			}
			lineAngle += std::rand() % (45) - (22);
			lineAngle = (lineAngle + 360) % 360;
			m_pDoc->m_pUI->setSize(size);
			m_pDoc->m_pUI->setLineAngle(lineAngle);
			m_pDoc->m_pUI->setLineWidth(lineWidth);
			brush->BrushBegin(point, point);
		}
	}
}

void PaintView::dissolve(double dissolveRatio, unsigned char* dissolvedImg, int dissolveWidth, int dissolgeHeight)
{
	int paintWidth = dissolveWidth < m_nWindowWidth ? dissolveWidth : m_nWindowWidth;
	int paintHeight = dissolgeHeight < m_nWindowHeight ? dissolgeHeight : m_nWindowHeight;
	int size = 1;
	glPointSize(size);
	for (int i = 0; i < m_nWindowWidth; i += size)
	{
		for (int j = 0; j < m_nWindowHeight; j += size)
		{
			glBegin(GL_POINTS);
			GLubyte color[4];
			GLubyte alpha = 255;
			memcpy(color, m_pDoc->GetOriginalPixel(i, j), 3);
			memcpy(color + 3, &alpha, 1);
			glColor4ubv(color);
			glVertex2d(i, j);
			glEnd();
		}
	}
	for (int i = 0; i < paintWidth; i += size)
	{
		for (int j = 0; j < paintHeight; j += size)
		{
			glBegin(GL_POINTS);
			GLubyte color[4];
			GLubyte alpha = dissolveRatio * 255;
			memcpy(color, m_pDoc->GetDissolveImgPixel(i,j), 3);
			memcpy(color + 3, &alpha, 1);
			glColor4ubv(color);
			glVertex2d(i, j);
			glEnd();
		}
	}
}

void PaintView::applyKernel(bool normalizedKernel, const std::vector<std::vector<double>>& kernel)
{
	std::vector<std::vector<double>> kern = kernel;
	if (normalizedKernel) {
		double sum = 0.0;
		for (const auto& vec : kern)
		{
			for (const auto& num : vec)
			{
				sum += num;
			}
		}
		for (auto& vec : kern)
		{
			for (auto& num : vec)
			{
				num /= sum;
			}
		}
	}
	int height = m_pDoc->m_nHeight, width = m_pDoc->m_nWidth;
	std::vector<std::vector<double>>sourceMatR(width, std::vector<double>(height, 0));
	std::vector<std::vector<double>>sourceMatG(width, std::vector<double>(height, 0));
	std::vector<std::vector<double>>sourceMatB(width, std::vector<double>(height, 0));
	GLubyte*p;
	for (size_t i = 0; i < width; i++)
	{
		for (size_t j = 0; j < height; j++)
		{
			p = (GLubyte*)(m_pDoc->m_ucBitmap + 3 * (j * width + i));
			sourceMatR[i][j] = p[0];
			sourceMatG[i][j] = p[1];
			sourceMatB[i][j] = p[2];
		}
	}
	auto&& convMatR = ConvolutionUtils::applyKernelNonSquare(sourceMatR, kern);
	auto&& convMatG = ConvolutionUtils::applyKernelNonSquare(sourceMatG, kern);
	auto&& convMatB = ConvolutionUtils::applyKernelNonSquare(sourceMatB, kern);
	pixelFilter(convMatR);
	pixelFilter(convMatG);
	pixelFilter(convMatB);
	for (size_t i = 0; i < width; i++)
	{
		for (size_t j = 0; j < height; j++)
		{
			glBegin(GL_POINTS);
			glPointSize(1);
			glColor3ub(convMatR[i][j], convMatG[i][j], convMatB[i][j]);
			glVertex2d(i, j);
			glEnd();
		}
	}
}


void PaintView::SaveCurrentContent()
{
	// Tell openGL to read from the front buffer when capturing
	// out paint strokes
	glReadBuffer(GL_FRONT);

	glPixelStorei( GL_PACK_ALIGNMENT, 1 );
	glPixelStorei( GL_PACK_ROW_LENGTH, m_pDoc->m_nPaintWidth );
	
	glReadPixels( 0, 
				  m_nWindowHeight - m_nDrawHeight, 
				  m_nDrawWidth, 
				  m_nDrawHeight, 
				  GL_RGB, 
				  GL_UNSIGNED_BYTE, 
				  m_pPaintBitstart );//read GL_FRONT buffer to m_pPaintBitstart
}


void PaintView::RestoreContent()
{
	glDrawBuffer(GL_BACK);

	glClear( GL_COLOR_BUFFER_BIT );

	glRasterPos2i( 0, m_nWindowHeight - m_nDrawHeight );
	glPixelStorei( GL_UNPACK_ALIGNMENT, 1 );
	glPixelStorei( GL_UNPACK_ROW_LENGTH, m_pDoc->m_nPaintWidth );
	glDrawPixels( m_nDrawWidth, 
				  m_nDrawHeight, 
				  GL_RGB, 
				  GL_UNSIGNED_BYTE, 
				  m_pPaintBitstart);//write m_pPaintBitstart to GL_BACK buffer

//	glDrawBuffer(GL_FRONT);
}

void PaintView::sendAutoPaintEvent()
{
	isAnEvent = 1;
	eventToDo = AUTO_PAINT;
	redraw();
}

void PaintView::sendDissolveEvent()
{
	isAnEvent = 1;
	eventToDo = DISSOLVE;
	redraw();
}
void PaintView::sendConvEvent()
{
	isAnEvent = 1;
	eventToDo = CONV;
	redraw();
}
void PaintView::pixelFilter(std::vector<std::vector<double>>& mat)
{
	size_t width = mat.size();
	size_t height = mat[0].size();
	for (size_t i = 0; i < width; i++)
	{
		for (size_t j = 0; j < height; j++)
		{
			if (mat[i][j] > 255) {
				mat[i][j] = 255;
			}
			if (mat[i][j] < 0) {
				mat[i][j] = 0;
			}
		}
	}
}
void PaintView::send_RGB_SettingEvent()

{
	isAnEvent = 1;
	eventToDo = RGBSET;
	redraw();
}