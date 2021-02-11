// 
// impressionistDoc.cpp
//
// It basically maintain the bitmap for answering the color query from the brush.
// It also acts as the bridge between brushes and UI (including views)
//

#include <FL/fl_ask.H>

#include "impressionistDoc.h"
#include "impressionistUI.h"

#include "ImpBrush.h"

// Include individual brush headers here.
#include "PointBrush.h"
#include "CircleBrush.h"
#include "ScatteredPointBrush.h"
#include "ScatteredCircleBrush.h"
#include "ScatteredLineBrush.h"
#include "LineBrush.h"
#include "BlurBrush.h"
#include "SharpenBrush.h"
#include "AlphaBrush.h"
#include "WarpBrush.h"
#include "TriangleBrush.h"

#define DESTROY(p)	{  if ((p)!=NULL) {delete [] p; p=NULL; } }

ImpressionistDoc::ImpressionistDoc() 
{
	// Set NULL image name as init. 
	m_imageName[0]		= '\0';	

	m_nWidth			= -1;
	m_ucBitmap			= NULL;
	m_ucPainting		= NULL;
	m_ucPaintingPrev	= NULL;
	m_ucDissolvedImg	= nullptr;
	m_ucGradientImg		= nullptr;
	m_ucEdgeImg			= nullptr;
	m_ucAlphaImg		= nullptr;
	m_ucAlphaAlpha		= nullptr;
	m_ucDisplayMap		= nullptr;
	m_ucPaintingCopy	= nullptr;	//for rgb adjustment
	m_ucMuralImg		= nullptr;

	// create one instance of each brush
	ImpBrush::c_nBrushCount	= NUM_BRUSH_TYPE;
	ImpBrush::c_pBrushes	= new ImpBrush* [ImpBrush::c_nBrushCount];

	ImpBrush::c_pBrushes[BRUSH_POINTS]	= new PointBrush( this, "Points" );

	// Note: You should implement these 5 brushes.  They are set the same (PointBrush) for now
	ImpBrush::c_pBrushes[BRUSH_LINES]				
		= new LineBrush( this, "Lines" );
	ImpBrush::c_pBrushes[BRUSH_CIRCLES]				
		= new CircleBrush( this, "Circles" );
	ImpBrush::c_pBrushes[BRUSH_TRIANGLE]
		= new TriangleBrush(this, "Triangle");
	ImpBrush::c_pBrushes[BRUSH_SCATTERED_POINTS]	
		= new ScatteredPointBrush( this, "Scattered Points" );
	ImpBrush::c_pBrushes[BRUSH_SCATTERED_LINES]		
		= new ScatteredLineBrush( this, "Scattered Lines" );
	ImpBrush::c_pBrushes[BRUSH_SCATTERED_CIRCLES]	
		= new ScatteredCircleBrush( this, "Scattered Circles" );
	ImpBrush::c_pBrushes[BRUSH_BLUR]
		= new BlurBrush(this, "Blur");
	ImpBrush::c_pBrushes[BRUSH_SHARPEN]
		= new SharpenBrush(this, "Sharpen");
	ImpBrush::c_pBrushes[BRUSH_ALPHA]
		= new AlphaBrush(this, "Alpha");
	ImpBrush::c_pBrushes[BRUSH_WARP]
		= new WarpBrush(this, "Warp");

	// make one of the brushes current
	m_pCurrentBrush	= ImpBrush::c_pBrushes[0];

}


//---------------------------------------------------------
// Set the current UI 
//---------------------------------------------------------
void ImpressionistDoc::setUI(ImpressionistUI* ui) 
{
	m_pUI	= ui;
}

//---------------------------------------------------------
// Returns the active picture/painting name
//---------------------------------------------------------
char* ImpressionistDoc::getImageName() 
{
	return m_imageName;
}

unsigned char* ImpressionistDoc::getDissolveImage()
{
	return m_ucDissolvedImg;
}

int ImpressionistDoc::getDissolveWidth()
{
	return m_nDissolveWidth;
}

int ImpressionistDoc::getDissolveHeight()
{
	return m_nDissolveHeight;
}


//---------------------------------------------------------
// Called by the UI when the user changes the brush type.
// type: one of the defined brush types.
//---------------------------------------------------------
void ImpressionistDoc::setBrushType(int type)
{
	m_pCurrentBrush	= ImpBrush::c_pBrushes[type];
}

void ImpressionistDoc::setStrokeDirectionType(int type)
{
	m_pCurrentBrush->SetStrokeDirection(type);
}

void ImpressionistDoc::SetUserGradient(bool flag)
{
	m_pCurrentBrush->SetUserGradient(flag);
}

void ImpressionistDoc::SetEdgeClipping(bool flag)
{
	m_pCurrentBrush->SetEdgeClipping(flag);
}

void ImpressionistDoc::detectEdge(int threshold)
{
	if (!m_ucEdgeImg) {
		m_ucEdgeImg = new GLubyte[3 * m_nHeight * m_nWidth];
	}
	std::vector<std::vector<double>>&& gaussian = ConvolutionUtils::getGaussian(5);
	std::vector<std::vector<double>>sobelX{ {-1,0,1},{-2,0,2},{-1,0,1} };
	std::vector<std::vector<double>>sobelY{ {1,2,1},{0,0,0},{-1,-2,-1} };
	std::vector<std::vector<double>>sourceMat(m_nWidth, std::vector<double>(m_nHeight, 0));
	GLubyte* p;
	for (size_t i = 0; i < m_nWidth; i++)
	{
		for (size_t j = 0; j < m_nHeight; j++)
		{
			
			p = (GLubyte*)(m_ucBitmap + 3 * (j * m_nWidth + i));
			sourceMat[i][j] = 0.2989 * p[0] + 0.5870 * p[1] + 0.1140 * p[2];
		}
	}
	std::vector<std::vector<double>>&& smoothedSource = ConvolutionUtils::applyKernelNonSquare(sourceMat, gaussian);
	auto&& yGrad = ConvolutionUtils::applyKernelNonSquare(smoothedSource, sobelY);
	auto&& xGrad = ConvolutionUtils::applyKernelNonSquare(smoothedSource, sobelX);
	double edge;
	for (size_t i = 0; i < m_nWidth; i++)
	{
		for (size_t j = 0; j < m_nHeight; j++)
		{
			p = (GLubyte*)(m_ucEdgeImg + 3 * (j * m_nWidth + i));
			memset(p, 0, 3);
			edge = sqrt(xGrad[i][j] * xGrad[i][j] + yGrad[i][j] * yGrad[i][j]);
			if (edge > threshold) {
				p[0] = 255;
				p[1] = 255;
				p[2] = 255;
			}
		}
	}
	m_pUI->m_origView->refresh();
}


//---------------------------------------------------------
// Returns the size of the brush.
//---------------------------------------------------------
int ImpressionistDoc::getSize()
{
	return m_pUI->getSize();
}

int ImpressionistDoc::getLineWidth()
{
	return m_pUI->getLineWidth();
}

int ImpressionistDoc::getLineAngle()
{
	return m_pUI->getLineAngle();
}

double ImpressionistDoc::getAlpha()
{
	return m_pUI->getAlpha();
}

//---------------------------------------------------------
// Load the specified image
// This is called by the UI when the load image button is 
// pressed.
//---------------------------------------------------------
int ImpressionistDoc::loadImage(char *iname) 
{
	// try to open the image to read
	unsigned char*	data;
	int				width, 
					height;

	if ((data = readBMP(iname, width, height)) == NULL)
	{
		fl_alert("Can't load bitmap file");
		return 0;
	}

	// reflect the fact of loading the new image
	m_nWidth		= width;
	m_nPaintWidth	= width;
	m_nHeight		= height;
	m_nPaintHeight	= height;

	// release old storage
	DESTROY(m_ucBitmap);
	DESTROY(m_ucPainting);
	DESTROY(m_ucPaintingPrev);
	DESTROY(m_ucDissolvedImg);
	DESTROY(m_ucGradientImg);
	DESTROY(m_ucEdgeImg);
	DESTROY(m_ucMuralImg);
	DESTROY(m_ucAlphaImg);
	DESTROY(m_ucAlphaAlpha);
	DESTROY(m_ucPaintingCopy);

	m_ucBitmap		= data;
	m_ucDisplayMap	= m_ucBitmap;
	// allocate space for draw view
	m_ucPainting	 = new unsigned char[width * height * 3];
	m_ucPaintingPrev = new unsigned char[width * height * 3];
	m_ucPaintingCopy = new unsigned char[width * height * 3];

	memset(m_ucPainting, 0, width * height * 3);
	memset(m_ucPaintingPrev, 0, width * height * 3);
	memset(m_ucPaintingCopy, 0, width * height * 3);

	m_pUI->m_mainWindow->resize(m_pUI->m_mainWindow->x(),
								m_pUI->m_mainWindow->y(), 
								width*2, 
								height+25);

	// display it on origView
	m_pUI->m_origView->resizeWindow(width, height);	
	m_pUI->m_origView->refresh();

	// refresh paint view as well
	m_pUI->m_paintView->resizeWindow(width, height);	
	m_pUI->m_paintView->refresh();

	detectEdge(100);
	return 1;
}
int ImpressionistDoc::loadMuralImage(char* iname)
{	
	int MuralWidth, MuralHeight;
	unsigned char* data;
	if((data= readBMP(iname,MuralWidth, MuralHeight)) == NULL)
	{
		fl_alert("Can't load bitmap file");
		return 0;
	}
	if (MuralWidth != m_nPaintWidth || MuralHeight != m_nPaintHeight)
	{
		fl_alert("Dimension not match !");
		return 0;
	}
	DESTROY(m_ucBitmap);
	DESTROY(m_ucMuralImg);
	m_ucBitmap = data;
	m_ucDisplayMap = data;
	m_ucMuralImg = data;
	m_pUI->m_origView->refresh();
	return 1;
}
int ImpressionistDoc::loadDissolveImage(char* iname)
{
	DESTROY(m_ucDissolvedImg);
	if ((m_ucDissolvedImg = readBMP(iname, m_nDissolveWidth, m_nDissolveHeight)) == NULL)
	{
		fl_alert("Can't load bitmap file");
		return 0;
	}
}
void ImpressionistDoc::updatePaintingCopy()
{
	memcpy(m_ucPaintingCopy, m_ucPainting,3 * m_nWidth* m_nHeight);
}

int ImpressionistDoc::loadEdgeImage(char* iname)
{
	DESTROY(m_ucEdgeImg);
	int width, height;
	if ((m_ucEdgeImg = readBMP(iname, width, height)) == NULL)
	{
		fl_alert("Can't load bitmap file");
		return 0;
	}
	if (width != m_nWidth || height != m_nHeight) {
		fl_alert("The size of the edge image must match that of the original image!");
		return 0;
	}

}

int ImpressionistDoc::loadGradientImage(char* iname)
{
	DESTROY(m_ucGradientImg);
	int width, height;
	if ((m_ucGradientImg = readBMP(iname, width, height)) == NULL)
	{
		fl_alert("Can't load bitmap file");
		return 0;
	}
	if (width != m_nWidth || height != m_nHeight) {
		fl_alert("The size of the gradient image must match that of the original image!");
		return 0;
	}
}

int ImpressionistDoc::loadAlphaImg(char* iname)
{
	if ((m_ucAlphaImg = readBMP(iname, m_nAlphaWidth, m_nAlphaHeight)) == NULL)
	{
		fl_alert("Can't load bitmap file");
		return 0;
	}
	DESTROY(m_ucAlphaAlpha);
	m_ucAlphaAlpha = new unsigned char[m_nAlphaWidth * m_nAlphaHeight];
	for (int i = 0; i < m_nAlphaWidth; ++i)
	{
		for (int j = 0; j < m_nAlphaHeight; ++j)
		{
			GLubyte* p = GetAlphaPixel(i, j);
			double alpha = (p[0] + p[1] + p[2]) / 50;
			unsigned char alphaChar = (unsigned char)alpha;
			m_ucAlphaAlpha[j * m_nAlphaWidth + i] = alphaChar;
		}

	}
	DESTROY(m_ucAlphaImg);
}


//----------------------------------------------------------------
// Save the specified image
// This is called by the UI when the save image menu button is 
// pressed.
//----------------------------------------------------------------
int ImpressionistDoc::saveImage(char *iname) 
{

	writeBMP(iname, m_nPaintWidth, m_nPaintHeight, m_ucPainting);

	return 1;
}

//----------------------------------------------------------------
// Clear the drawing canvas
// This is called by the UI when the clear canvas menu item is 
// chosen
//-----------------------------------------------------------------
int ImpressionistDoc::clearCanvas() 
{

	// Release old storage
	if ( m_ucPainting ) 
	{
		delete [] m_ucPainting;

		// allocate space for draw view
		m_ucPainting	= new unsigned char [m_nPaintWidth*m_nPaintHeight*3];
		memset(m_ucPainting, 0, m_nPaintWidth*m_nPaintHeight*3);

		// refresh paint view as well	
		m_pUI->m_paintView->refresh();
	}
	
	return 0;
}
void ImpressionistDoc::swap()
{
	unsigned char* m_tmp = m_ucPainting;
	m_ucPainting = m_ucBitmap;
	m_ucBitmap = m_tmp;
	m_ucDisplayMap = m_ucBitmap;
	m_pUI->m_paintView->refresh();
	m_pUI->m_origView->refresh();
}


void ImpressionistDoc::updatePrev() {
	memcpy(m_ucPaintingPrev, m_ucPainting, m_nPaintWidth * m_nPaintHeight * 3);
}
int ImpressionistDoc::undo() {
	unsigned char* m_tmp = m_ucPainting;
	m_ucPainting = m_ucPaintingPrev;
	m_ucPaintingPrev = m_tmp;
	m_pUI->m_paintView->refresh();
	return 0;
}
//------------------------------------------------------------------
// Get the color of the pixel in the original image at coord x and y
//------------------------------------------------------------------
GLubyte* ImpressionistDoc::GetOriginalPixel( int x, int y )
{
	if ( x < 0 ) 
		x = 0;
	else if ( x >= m_nWidth ) 
		x = m_nWidth-1;

	if ( y < 0 ) 
		y = 0;
	else if ( y >= m_nHeight ) 
		y = m_nHeight-1;

	return (GLubyte*)(m_ucBitmap + 3 * (y*m_nWidth + x));
}
GLubyte* ImpressionistDoc::GetPaintingPixel(int x, int y)
{
	if (x < 0)
		x = 0;
	else if (x >= m_nPaintWidth)
		x = m_nPaintWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nPaintHeight)
		y = m_nPaintHeight - 1;

	return (GLubyte*)(m_ucPainting + 3 * (y * m_nPaintWidth + x));
}
GLubyte* ImpressionistDoc::GetPaintingCopyPixel(int x, int y) 
{
	if (x < 0)
		x = 0;
	else if (x >= m_nPaintWidth)
		x = m_nPaintWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nPaintHeight)
		y = m_nPaintHeight - 1;
	return (GLubyte*)(m_ucPaintingCopy + 3 * (y * m_nPaintWidth + x));
}

void ImpressionistDoc::SetPaintingPixel(int x, int y, GLubyte* color)
{
	memcpy(m_ucPainting + 3 * (y * m_nWidth + x), color, 3);
}
//----------------------------------------------------------------
// Get the color of the pixel in the original image at point p
//----------------------------------------------------------------
GLubyte* ImpressionistDoc::GetOriginalPixel( const Point p )
{
	return GetOriginalPixel( p.x, p.y );
}

GLubyte* ImpressionistDoc::GetDissolveImgPixel(int x, int y)
{
	if (x < 0)
		x = 0;
	else if (x >= m_nDissolveWidth)
		x = m_nDissolveWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nDissolveHeight)
		y = m_nDissolveHeight - 1;

	return (GLubyte*)(m_ucDissolvedImg + 3 * (y * m_nDissolveWidth + x));
}
GLubyte* ImpressionistDoc::GetGradientImgPixel(int x, int y)
{
	if (x < 0)
		x = 0;
	else if (x >= m_nWidth)
		x = m_nWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nHeight)
		y = m_nHeight - 1;

	return (GLubyte*)(m_ucGradientImg + 3 * (y * m_nWidth + x));
}
GLubyte* ImpressionistDoc::GetAlphaPixel(int x, int y)
{
	if (x < 0)
		x = 0;
	else if (x >=m_nAlphaWidth)
		x = m_nAlphaWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nAlphaHeight)
		y = m_nAlphaHeight - 1;

	return (GLubyte*)(m_ucAlphaImg + 3 * (y * m_nAlphaWidth + x));
}

GLubyte ImpressionistDoc::GetAlphaImgAlpha(int x, int y)
{
	if (x < 0)
		x = 0;
	else if (x >= m_nAlphaWidth)
		x = m_nAlphaWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nAlphaHeight)
		y = m_nAlphaHeight - 1;
	return m_ucAlphaAlpha[y * m_nAlphaWidth + x];
}

GLubyte* ImpressionistDoc::GetEdgePixel(int x, int y)
{
	if (x < 0)
		x = 0;
	else if (x >= m_nWidth)
		x = m_nWidth - 1;

	if (y < 0)
		y = 0;
	else if (y >= m_nHeight)
		y = m_nHeight - 1;

	return (GLubyte*)(m_ucEdgeImg + 3 * (y * m_nWidth + x));
}
