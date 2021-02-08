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

ScatteredLineBrush::ScatteredLineBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
	lastCursor = Point(0, 0);
}

void ScatteredLineBrush::BrushBegin(const Point source, const Point target)
{
	lastCursor = source;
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
		printf("PointBrush::BrushMove document is NULL\n");
		return;
	}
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

		Point leftEnd, rightEnd;
		leftEnd = Point(newBaseX + lineOffsetX, newBaseY + lineOffsetY);
		rightEnd = Point(newBaseX - lineOffsetX, newBaseY - lineOffsetY);
		if (m_bEdgeClipping) {
			leftEnd = edgeClip(Point(newBaseX, newBaseY), lineLength / 2, lineAngle);
			rightEnd = edgeClip(Point(newBaseX, newBaseY), lineLength / 2, lineAngle + 180);
		}
		glVertex2d(leftEnd.x, leftEnd.y);
		glVertex2d(rightEnd.x, rightEnd.y);
		glEnd();
	}
}

void ScatteredLineBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

Point ScatteredLineBrush::edgeClip(const Point& target, GLdouble len, GLdouble angle)
{
	ImpressionistDoc* pDoc = GetDocument();
	GLdouble rad = 2 * PI / 360 * angle;
	int x, y;
	int width = pDoc->m_nWidth, height = pDoc->m_nHeight;
	for (size_t i = 0; i < len; i++)
	{
		x = target.x + i * cos(rad);
		y = target.y + i * sin(rad);
		if (x <= 0 || y <= 0 || x >= width || y >= height) {
			return Point(x, y);
		}
		GLubyte* p = pDoc->GetEdgePixel(x, y);
		if (p[0] == 255) {
			return Point(x, y);
		}
	}
	x = target.x + len * cos(rad);
	y = target.y + len * sin(rad);
	return Point(x, y);
}

double ScatteredLineBrush::computeGradAngle(const Point source, bool useUserGradient)
{
	std::vector<std::vector<double>>sourceMat(5, std::vector<double>(5, 0));
	GLubyte* p;
	ImpressionistDoc* pDoc = GetDocument();
	for (int i = -2; i <= 2; i++)
	{
		for (int j = -2; j <= 2; j++)
		{
			if (useUserGradient) {
				p = pDoc->GetGradientImgPixel(source.x + i, source.y + j);
			}
			else {
				p = pDoc->GetOriginalPixel(source.x + i, source.y + j);
			}
			sourceMat[i + 2][j + 2] = 0.299 * p[0] + 0.587 * p[1] + 0.144 * p[2];
		}
	}
	std::vector<std::vector<double>>gaussian = ConvolutionUtils::getGaussian(5);
	auto blurredMat = ConvolutionUtils::applyKernel(gaussian, sourceMat);
	std::vector<std::vector<double>>xDerivativeFilter{ {1,0,-1},{2,0,-2},{1,0,-1} };
	std::vector<std::vector<double>>yDerivativeFilter{ {1,2,1},{0,0,0},{-1,-2,-1} };
	auto xGrad = ConvolutionUtils::applyKernel(xDerivativeFilter, sourceMat);
	auto yGrad = ConvolutionUtils::applyKernel(yDerivativeFilter, sourceMat);
	double rad = atan2(xGrad[2][2], yGrad[2][2]);
	return (rad > 0 ? rad : (2 * PI + rad)) * 360 / (2 * PI);
}

