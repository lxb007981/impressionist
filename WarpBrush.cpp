//
// WarpBrush.cpp
//
// The implementation of Warp Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
// Inspired by https://geekofficedog.blogspot.com/2015/01/liquify-effect-hello-swirl-2.html
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "WarpBrush.h"

extern float frand();

WarpBrush::WarpBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name), lastPoint(Point(0,0))
{
}

void WarpBrush::BrushBegin(const Point source, const Point target)
{
	lastPoint = target;
	BrushMove(source, target);
}

void WarpBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	if (pDoc == NULL) {
		printf("WarpBrush::BrushMove  document is NULL\n");
		return;
	}
	int size = pDoc->getSize();
	int radius = size / 2;
	int radiusSquare = radius * radius;
	int devianceSqaure;
	if (target.x == lastPoint.x && target.y == lastPoint.y) {
		return;
	}
	GLubyte* newCanvas = new GLubyte[(2 * radius) * (2 * radius) * 3];
	memset(newCanvas, 0, (2 * radius) * (2 * radius) * 3);
	GLubyte* srcP, *dstP;
	Point movementVector(target.x - lastPoint.x, target.y - lastPoint.y);
	for (int i = -radius; i < radius; i++)
	{
		for (int j = -radius; j < radius; j++) 
		{
			devianceSqaure = i * i + j * j;
			dstP = newCanvas + 3 * ((i + radius) * (radius * 2) + (j + radius));
			if (devianceSqaure <= radiusSquare) {
				double ratio = (double)devianceSqaure / (double)radiusSquare;
				int newSourceX = lastPoint.x + ratio * movementVector.x + i;
				int newSourceY = lastPoint.y + ratio * movementVector.y + j;
				srcP = pDoc->GetPaintingPixel(newSourceX, newSourceY);
			}
			else {
				srcP = pDoc->GetPaintingPixel(target.x + i, target.y + j);
			}
			memcpy(dstP, srcP, 3);
		}
	}

	for (int i = -radius; i < radius; i++)
	{
		for (int j = -radius; j < radius; j++)
		{
			srcP = pDoc->GetPaintingPixel(target.x + i, target.y + j);
			dstP = newCanvas + 3 * ((i + radius) * (radius * 2) + (j + radius));
			memcpy(srcP,dstP, 3);
		}
	}
	pDoc->m_pUI->m_paintView->RestoreContent();
	delete[] newCanvas;
	lastPoint = target;
}

void WarpBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}
