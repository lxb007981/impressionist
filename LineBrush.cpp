//
// LineBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "LineBrush.h"


LineBrush::LineBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
	lastCursor = Point(0, 0);
}

void LineBrush::BrushBegin(const Point source, const Point target)
{
	lastCursor = source;
	BrushMove(source, target);
}

void LineBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	if (pDoc == NULL) {
		printf("PointBrush::BrushMove document is NULL\n");
		return;
	}
	GLdouble lineLength = pDoc->getSize();
	int lineWidth = pDoc->getLineWidth();
	GLdouble lineAngle = pDoc->getLineAngle(); 
	double rad;
	Point grad;
	switch (m_nStrokeDirectionType)
	{
	case STROKE_SLIDER_RIGHT_MOUSE:
		break;
	case STROKE_GRADIENT:
		lineAngle = static_cast<int>(computeGradAngle(source, m_bUserGradient) + 90) % 360;
		break;
	case STROKE_BRUSH_DIRECTION:
		rad = (atan2(source.y - lastCursor.y, source.x - lastCursor.x));
		lineAngle = (rad > 0 ? rad : (2 * PI + rad)) * 360 / (2 * PI);
		break;
	default:
		break;
	}

	glLineWidth(lineWidth);
	glBegin(GL_LINES);
	SetColor(source);
	GLdouble offsetX = lineLength / 2 * cos(2 * PI / 360 * lineAngle);
	GLdouble offsetY = lineLength / 2 * sin(2 * PI / 360 * lineAngle);
	glVertex2d(target.x + offsetX, target.y + offsetY);
	glVertex2d(target.x - offsetX, target.y - offsetY);
	glEnd();
}

void LineBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

double LineBrush::computeGradAngle(const Point source, bool useUserGradient)
{
	std::vector<std::vector<double>>sourceMat(5, std::vector<double>(5, 0));
	GLubyte* p;
	for (int i = -2; i <= 2; i++)
	{
		for (int j = -2; j <= 2; j++)
		{
			
			if (useUserGradient) {
				p = GetDocument()->GetGradientImgPixel(source.x + i, source.y + j);
			}
			else {
				p = GetDocument()->GetOriginalPixel(source.x + i, source.y + j); 
			}
			sourceMat[i+2][j+2] = 0.299 * p[0] + 0.587 * p[1] + 0.144 * p[2];
		}
	}
	std::vector<std::vector<double>>gaussian = ConvolutionUtils::getGaussian(5);
	auto blurredMat = ConvolutionUtils::applyKernel(sourceMat, gaussian);
	std::vector<std::vector<double>>xDerivativeFilter{ {1,0,-1},{2,0,-2},{1,0,-1} };
	std::vector<std::vector<double>>yDerivativeFilter{ {1,2,1},{0,0,0},{-1,-2,-1} };
	auto xGrad = ConvolutionUtils::applyKernel(sourceMat, xDerivativeFilter);
	auto yGrad = ConvolutionUtils::applyKernel(sourceMat, yDerivativeFilter);
	double rad = atan2(xGrad[2][2], yGrad[2][2]);
	return (rad > 0 ? rad : (2 * PI + rad)) * 360 / (2 * PI);
}

