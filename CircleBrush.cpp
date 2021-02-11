//
// CircleBrush.cpp
//
// The implementation of Circle Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "CircleBrush.h"

const int CIRCLE_POINTS = 100;
static GLdouble theta = 0;

CircleBrush::CircleBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
	radius = 0;
}

void CircleBrush::BrushBegin(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	radius = (GLdouble)(size) / 2;
	glPointSize((float)size);
	BrushMove(source, target);
}

void CircleBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	if (pDoc == NULL) {
		printf("CircleBrush::BrushMove  document is NULL\n");
		return;
	}
	if (size > 1)
	{
		glBegin(GL_POLYGON);
		SetColor(source);

		for (int i = 0; i < CIRCLE_POINTS; i++)
		{
			theta = 2 * PI / CIRCLE_POINTS * i;
			glVertex2d(target.x + radius * cos(theta), target.y + radius * sin(theta));
		}
		glEnd();
	}
	else {
		glBegin(GL_POINTS);
		SetColor(source);
		glVertex2d(target.x, target.y);
		glEnd();
	}
}

void CircleBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}
