//
// TriangleBrush.cpp
//
// The implementation of Triangle Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "TriangleBrush.h"

static GLdouble sqrt3 = 1.7320508075688772;

TriangleBrush::TriangleBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void TriangleBrush::BrushBegin(const Point source, const Point target)
{
	BrushMove(source, target);
}

void TriangleBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	if (pDoc == NULL) {
		printf("TriangleBrush::BrushMove  document is NULL\n");
		return;
	}
	if (size > 1)
	{
		glBegin(GL_POLYGON);
		SetColor(source);
		glVertex2d(target.x, target.y + size / sqrt3);
		glVertex2d(target.x - size / 2.0, target.y - size / 2.0 /sqrt3);
		glVertex2d(target.x + size / 2.0, target.y - size / 2.0 / sqrt3);
		glEnd();
	}
	else {
		glBegin(GL_POINTS);
		SetColor(source);
		glVertex2d(target.x, target.y);
		glEnd();
	}
}

void TriangleBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}
