//
// ScatteredCircleBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "ScatteredCircleBrush.h"
#include <time.h>

const int CIRCLE_POINTS = 100;
static GLdouble theta = 0;


ScatteredCircleBrush::ScatteredCircleBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
	radius = 0;
}

void ScatteredCircleBrush::BrushBegin(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	radius = (GLdouble)(size) / 2;
	glPointSize((float)size);
	BrushMove(source, target);
}

void ScatteredCircleBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	if (pDoc == NULL) {
		printf("ScatteredCircleBrush::BrushMove  document is NULL\n");
		return;
	}
	srand((unsigned)time(NULL));
	int numCircles = rand() % 3 + 2;
	for (int i = 0; i < numCircles; ++i) {
		int offsetX = -size / 2 + rand() % size;
		int offsetY = -size / 2 + rand() % size;
		Point newSource(source.x + offsetX, source.y + offsetY); 
		int newBaseX = target.x + offsetX, newBaseY = target.y + offsetY;
		if (size > 1)
		{
			glBegin(GL_POLYGON);
			SetColor(newSource);
			for (int j = 0; j < CIRCLE_POINTS; j++)
			{
				theta = 2 * PI / CIRCLE_POINTS * j;
				glVertex2d(newBaseX + radius * cos(theta), newBaseY + radius * sin(theta));
			}
			glEnd();
		}
		else {
			glBegin(GL_POINTS);
			SetColor(newSource);
			glVertex2d(newBaseX, newBaseY);
			glEnd();
		}
	}
}

void ScatteredCircleBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

