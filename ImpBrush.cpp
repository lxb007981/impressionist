//
// ImpBrush.cpp
//
// The implementation of virtual brush. All the other brushes inherit from it.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "ImpBrush.h"


// Static class member initializations
int			ImpBrush::c_nBrushCount	= 0;
ImpBrush**	ImpBrush::c_pBrushes	= NULL;

ImpBrush::ImpBrush(ImpressionistDoc*	pDoc, 
				   char*				name) :
					m_pDoc(pDoc), 
					m_pBrushName(name),
					m_nStrokeDirectionType(STROKE_SLIDER_RIGHT_MOUSE),
					m_bUserGradient(false),
					m_bEdgeClipping(false)
{
	rightStart = Point(0, 0);
}

//---------------------------------------------------
// Return m_pDoc, which connects the UI and brushes
//---------------------------------------------------
ImpressionistDoc* ImpBrush::GetDocument(void)
{
	return m_pDoc;
}

//---------------------------------------------------
// Return the name of the current brush
//---------------------------------------------------
char* ImpBrush::BrushName(void)
{
	return m_pBrushName;
}

void ImpBrush::RightMouseBegin(const Point source, const Point target)
{
	rightStart = target;
}
void ImpBrush::RightMouseMove(const Point source, const Point target)
{
	glBegin(GL_LINES);
	glColor3ub(255, 0, 0);
	glVertex2d(rightStart.x, rightStart.y);
	glVertex2d(target.x, target.y);
	glEnd();
}
void ImpBrush::RightMouseEnd(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	ImpressionistUI* dlg = pDoc->m_pUI; 
	if (m_pDoc->m_pCurrentBrush == ImpBrush::c_pBrushes[BRUSH_LINES] ||
		m_pDoc->m_pCurrentBrush == ImpBrush::c_pBrushes[BRUSH_SCATTERED_LINES])
	{
		double rad = (atan2(target.y - rightStart.y, target.x - rightStart.x));
		int angle = (rad > 0 ? rad : (2 * PI + rad)) * 360 / (2 * PI);
		dlg->setLineAngle(angle);
	}
}

//----------------------------------------------------
// Set the color to paint with to the color at source,
// which is the coord at the original window to sample 
// the color from
//----------------------------------------------------
void ImpBrush::SetColor (const Point source)
{
	ImpressionistDoc* pDoc = GetDocument();
	ImpressionistUI* pUI = pDoc->m_pUI;
	GLubyte color[4];
	double alphaPct = pDoc->getAlpha();
	GLubyte alpha = alphaPct * 255;

	memcpy(color, pDoc->GetOriginalPixel(source), 3);
	color[0] = pUI->getBrushR() * color[0];
	color[1] = pUI->getBrushG() * color[1];
	color[2] = pUI->getBrushB() * color[2];
	memcpy(color+3, &alpha, 1);
	glColor4ubv( color );
}

void ImpBrush::SetStrokeDirection(int type)
{
	m_nStrokeDirectionType = type;
}

void ImpBrush::SetUserGradient(bool flag)
{
	m_bUserGradient = flag;
}

void ImpBrush::SetEdgeClipping(bool flag)
{
	m_bEdgeClipping = flag;
}
