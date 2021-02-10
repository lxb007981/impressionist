// 
// impressionistDoc.h
//
// header file for Doc 
//

#ifndef ImpressionistDoc_h
#define ImpressionistDoc_h

#include "impressionist.h"
#include "bitmap.h"
#include <algorithm>

class ImpressionistUI;

class ImpressionistDoc 
{
public:
	ImpressionistDoc();

	void	setUI(ImpressionistUI* ui);		// Assign the UI to use

	int		loadImage(char *iname);			// called by the UI to load image
	int		loadDissolveImage(char* iname);
	int		loadEdgeImage(char* iname);
	int		loadMuralImage(char* iname);
	int		loadGradientImage(char* iname);
	int		loadAlphaImg(char* iname);
	int		saveImage(char *iname);			// called by the UI to save image


	int     clearCanvas();                  // called by the UI to clear the drawing canvas
	void	updatePrev();
	int		undo();
	void	setBrushType(int type);			// called by the UI to set the brushType
	void	setStrokeDirectionType(int type);			// called by the UI to set the brushType
	void	SetUserGradient(bool flag);
	void	SetEdgeClipping(bool flag);
	void	detectEdge(int threshold);
	int		getSize();						// get the UI size
	int		getLineWidth();					// get the brush line width
	int		getLineAngle();					// get the brush line angle
	double	getAlpha();
	void	updatePaintingCopy();
	void	setSize(int size);	// set the UI size
	char*	getImageName();					// get the current image name
	unsigned char* getDissolveImage();
	int		getDissolveWidth();
	int		getDissolveHeight();
	void    swap();                          //swap 
	
// Attributes
public:
	// Dimensions of original window.
	int				m_nWidth, 
					m_nHeight;
	// Dimensions of the paint window.
	int				m_nPaintWidth,
					m_nPaintHeight,
					m_nDissolveWidth,
					m_nDissolveHeight,
					m_nAlphaWidth,
					m_nAlphaHeight;

	// Bitmaps for original image and painting.
	unsigned char*	m_ucDisplayMap;
	unsigned char*	m_ucBitmap;
	unsigned char*	m_ucPainting;
	unsigned char*	m_ucPaintingPrev;
	unsigned char*	m_ucDissolvedImg;
	unsigned char*	m_ucGradientImg;
	unsigned char*	m_ucEdgeImg;
	unsigned char*	m_ucAlphaImg;
	unsigned char*  m_ucAlphaAlpha;
	unsigned char*	m_ucPaintingCopy;
	unsigned char*	m_ucMuralImg;

	// The current active brush.
	ImpBrush*			m_pCurrentBrush;	
	// Size of the brush.
	int m_nSize;							

	ImpressionistUI*	m_pUI;


// Operations
public:
	// Get the color of the original picture at the specified coord
	GLubyte* GetOriginalPixel( int x, int y );   
	// Get the color of the original picture at the specified point	
	GLubyte* GetPaintingPixel(int x, int y);
	void SetPaintingPixel(int x, int y, GLubyte* color);
	GLubyte* GetOriginalPixel( const Point p );  
	GLubyte* GetDissolveImgPixel(int x, int y);
	GLubyte* GetGradientImgPixel(int x, int y);
	GLubyte* GetAlphaPixel(int x, int y);
	GLubyte  GetAlphaImgAlpha(int x, int y);
	GLubyte* GetEdgePixel(int x, int y);
	GLubyte* GetPaintingCopyPixel(int x, int y);

private:
	char			m_imageName[256];

};

extern void MessageBox(char *message);

#endif
