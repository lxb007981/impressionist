//
// ScatteredPointBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "ScatteredPointBrush.h"
#include <time.h>


ScatteredPointBrush::ScatteredPointBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void ScatteredPointBrush::BrushBegin(const Point source, const Point target)
{
	BrushMove(source, target);
}

void ScatteredPointBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	ImpressionistUI* dlg = pDoc->m_pUI;
	int size = pDoc->getSize();
	if (pDoc == NULL) {
		printf("PointBrush::BrushMove  document is NULL\n");
		return;
	}
	srand((unsigned)time(NULL));
	glPointSize(1);
	for (int i = 0; i < 6 * size; ++i) {
		int offsetX = -size / 2 + rand() % size;
		int offsetY = -size / 2 + rand() % size;
		Point newSource(source.x + offsetX, source.y + offsetY);
		glBegin(GL_POINTS);
		SetColor(newSource);
		int newX = target.x + offsetX, newY = target.y + offsetY;
		glVertex2d(newX, newY);
		glEnd();
	}
}

void ScatteredPointBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

