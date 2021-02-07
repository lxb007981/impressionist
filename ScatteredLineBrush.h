//
// ScatteredLineBrush.h
//
// The header file for Scattered Line Brush. 
//

#ifndef SCATTEREDLINEBRUSH_H
#define SCATTEREDLINEBRUSH_H

#include "ImpBrush.h"
#include "ConvolutionUtils.h"

class ScatteredLineBrush : public ImpBrush
{
public:
	ScatteredLineBrush(ImpressionistDoc* pDoc = NULL, char* name = NULL);

	void BrushBegin(const Point source, const Point target);
	void BrushMove(const Point source, const Point target);
	void BrushEnd(const Point source, const Point target);
	char* BrushName(void);
private:
	Point lastCursor;
	double computeGradAngle(const Point source, bool useUserGradient);
	Point ScatteredLineBrush::edgeClip(const Point& target, GLdouble len, GLdouble angle);
};

#endif
