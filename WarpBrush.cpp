
#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "WarpBrush.h"



WarpBrush::WarpBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void WarpBrush::BrushBegin(const Point source, const Point target)
{

}

void WarpBrush::BrushMove(const Point source, const Point target)
{

}

void WarpBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}