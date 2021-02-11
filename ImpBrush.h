#ifndef IMPBRUSH_H
#define IMPBRUSH_H

//
// ImpBrush.h
//
// The header file of virtual brush. All the other brushes inherit from it.
//

#include <stdlib.h>
#include <math.h>
// Each brush type has an associated constant.
enum
{
	BRUSH_POINTS = 0,
	BRUSH_LINES,
	BRUSH_CIRCLES,
	BRUSH_TRIANGLE,
	BRUSH_SCATTERED_POINTS,
	BRUSH_SCATTERED_LINES,
	BRUSH_SCATTERED_CIRCLES,
	BRUSH_BLUR,
	BRUSH_SHARPEN,
	BRUSH_ALPHA,
	BRUSH_WARP,
	NUM_BRUSH_TYPE // Make sure this stays at the end!
};
enum
{
	DISPLAY_ORIGINAL = 0,
	DISPLAY_EDGE,
	DISPLAY_ANOTHER,
	NUM_DISPLAY_TYPE // Make sure this stays at the end!
};

enum
{
	STROKE_SLIDER_RIGHT_MOUSE = 0,
	STROKE_GRADIENT,
	STROKE_BRUSH_DIRECTION,
	NUM_STROKE_DIRECTION // Make sure this stays at the end!
};

const GLdouble PI = 3.14126535897931626;

class ImpressionistDoc; // Pre-declaring class

class Point 
{
public:
	Point() {};
	Point(int xx, int yy) { x = xx; y = yy; };

	int x, y;
};

class ImpBrush 
{
protected:
	ImpBrush::ImpBrush( ImpressionistDoc* pDoc = NULL, char* name = NULL );
	int m_nStrokeDirectionType;
	bool m_bUserGradient;
	bool m_bEdgeClipping;
public:
	// The implementation of your brush should realize these virtual functions
	virtual void BrushBegin( const Point source, const Point target ) = 0;
	virtual void BrushMove( const Point source, const Point target ) = 0;
	virtual void BrushEnd( const Point source, const Point target ) = 0;
	void RightMouseBegin(const Point source, const Point target);
	void RightMouseMove(const Point source, const Point target);
	void RightMouseEnd(const Point source, const Point target);

	// according to the source image and the position, determine the draw color
	void SetColor(const Point source);
	void SetStrokeDirection(int type);
	void SetUserGradient(bool flag);
	void SetEdgeClipping(bool flag);
	
	// get Doc to communicate with it
	ImpressionistDoc* GetDocument( void );

	// Return the name of the brush (not used in this version).
	char* BrushName( void );
	
	static int			c_nBrushCount;	// How many brushes we have,
	static ImpBrush**	c_pBrushes;		// and what they are.

private:
	ImpressionistDoc*	m_pDoc;

	// Brush's name (not used in this version).
	char*				m_pBrushName;
	Point				rightStart;
};

#endif