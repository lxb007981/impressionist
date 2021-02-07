//
// LineBrush.h
//
// The header file for Line Brush. 
//

#ifndef LINEBRUSH_H
#define LINEBRUSH_H

#include "ImpBrush.h"
#include "ConvolutionUtils.h"

class LineBrush : public ImpBrush
{
public:
	LineBrush(ImpressionistDoc* pDoc = NULL, char* name = NULL);

	void BrushBegin(const Point source, const Point target);
	void BrushMove(const Point source, const Point target);
	void BrushEnd(const Point source, const Point target);

	char* BrushName(void);
	Point edgeClip(const Point& target, GLdouble len, GLdouble angle);
private:
	Point lastCursor;
	double computeGradAngle(const Point source, bool useUserGradient);
};

#endif