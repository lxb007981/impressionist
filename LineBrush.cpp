//
// LineBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "LineBrush.h"
#include <math.h>


LineBrush::LineBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void LineBrush::BrushBegin(const Point source, const Point target)
{
	BrushMove(source, target);
}

void LineBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	if (pDoc == NULL) {
		printf("PointBrush::BrushMove  document is NULL\n");
		return;
	}
	GLdouble lineLength = pDoc->getSize();
	int lineWidth = pDoc->getLineWidth();
	GLdouble lineAngle = pDoc->getLineAngle();
	glLineWidth(lineWidth);
	glBegin(GL_LINES);
	SetColor(source);
	GLdouble offsetX = lineLength / 2 * cos(2 * PI / 360 * lineAngle);
	GLdouble offsetY = lineLength / 2 * sin(2 * PI / 360 * lineAngle);
	glVertex2d(target.x + offsetX, target.y + offsetY);
	glVertex2d(target.x - offsetX, target.y - offsetY);
	glEnd();
}

void LineBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

