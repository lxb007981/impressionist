//
// ScatteredLineBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "ScatteredLineBrush.h"
#include <time.h>
#include <math.h>

ScatteredLineBrush::ScatteredLineBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void ScatteredLineBrush::BrushBegin(const Point source, const Point target)
{
	BrushMove(source, target);
}

void ScatteredLineBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	GLdouble lineLength = (GLdouble)size;
	int lineWidth = pDoc->getLineWidth();
	GLdouble lineAngle = pDoc->getLineAngle();
	glLineWidth(lineWidth);
	if (pDoc == NULL) {
		printf("PointBrush::BrushMove  document is NULL\n");
		return;
	}
	srand((unsigned)time(NULL));
	int numLines = rand() % 4 + 1;
	for (int i = 0; i < numLines; ++i) {
		int pointOffsetX = -size / 2 + rand() % size;
		int pointOffsetY = -size / 2 + rand() % size;
		Point newSource(source.x + pointOffsetX, source.y + pointOffsetY);
		glBegin(GL_LINES);
		SetColor(newSource);
		int newBaseX = target.x + pointOffsetX, newBaseY = target.y + pointOffsetY;
		GLdouble lineOffsetX = lineLength / 2 * cos(2 * PI / 360 * lineAngle);
		GLdouble lineOffsetY = lineLength / 2 * sin(2 * PI / 360 * lineAngle);
		glVertex2d(newBaseX + lineOffsetX, newBaseY + lineOffsetY);
		glVertex2d(newBaseX - lineOffsetX, newBaseY - lineOffsetY);
		glEnd();
	}
}

void ScatteredLineBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

