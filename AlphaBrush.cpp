//
// PointBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "AlphaBrush.h"


AlphaBrush::AlphaBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void AlphaBrush::BrushBegin(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	glPointSize((float)size);
	BrushMove(source, target);
}

void AlphaBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	if (pDoc == NULL) {
		printf("AlphaBrush::BrushMove  document is NULL\n");
		return;
	}
	if (pDoc->m_ucAlphaImg == nullptr) {
		fl_alert("You have not uploaded alpha image!");
		return;
	}
	glBegin(GL_POINTS);
	glPointSize(1);
	int baseX = target.x - pDoc->m_nAlphaWidth / 2;
	int baseY = target.y - pDoc->m_nAlphaHeight / 2;
	for (int i = 0; i < pDoc->m_nAlphaWidth; ++i)
	{
		for (int j = 0; j < pDoc->m_nAlphaHeight; ++j)
		{
			GLubyte* p = pDoc->GetAlphaPixel(i, j);
			double alpha = ((double)p[0] + (double)p[1] + (double)p[2]) / 765.0f;
			pDoc->m_pUI->setAlpha(alpha);
			SetColor(source);
			glVertex2d(baseX + i, baseY + j);
		}
	}
	glEnd();
}

void AlphaBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

