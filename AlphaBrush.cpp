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
		printf("PointBrush::BrushMove  document is NULL\n");
		return;
	}

	if (pDoc->m_ucAlphaAlpha == nullptr) {
		fl_alert("You have not uploaded alpha image!");
		return;
	}
	GLubyte color[4];
	memcpy(color, pDoc->GetOriginalPixel(source), 3);
	double chosen_R = pDoc->m_pUI->getBrushR();
	double chosen_G = pDoc->m_pUI->getBrushG();
	double chosen_B = pDoc->m_pUI->getBrushB();
	color[0] = (int)(color[0] * chosen_R);
	color[1] = (int)(color[1] * chosen_G);
	color[2] = (int)(color[2] * chosen_B);
	int alphaWidth = pDoc->m_nAlphaWidth;
	int alphaHeight = pDoc->m_nAlphaHeight;
	unsigned char alpha;
	int baseX = target.x - alphaWidth / 2;
	int baseY = target.y - alphaHeight / 2;
	double OriginAlpha = pDoc->m_pUI->getAlpha();
	for (int i = 0; i < alphaWidth; ++i)
	{
		for (int j = 0; j < alphaHeight; ++j)
		{
			alpha = pDoc->GetAlphaImgAlpha(i, j);
			color[3] = (int)alpha;
			glBegin(GL_POINTS);
			glPointSize(1);
			glColor4ubv(color);
			glVertex2d(baseX + i, baseY + j);
			glEnd();
		}
	}
	pDoc->m_pUI->setAlpha(OriginAlpha);
}

void AlphaBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

