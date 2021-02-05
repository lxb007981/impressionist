//
// BlurBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "BlurBrush.h"
#include "ConvolutionUtils.h"
//TODO: bug: after normal paint, kernel based brush will behave incorrectly

BlurBrush::BlurBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void BlurBrush::BrushBegin(const Point source, const Point target)
{
	BrushMove(source, target);
}

void BlurBrush::BrushMove(const Point source, const Point target)
{
	ImpressionistDoc* pDoc = GetDocument();
	int size = pDoc->getSize();
	size = size % 2 ? size : size - 1;
	std::vector<std::vector<double>>sourceMatR(size, std::vector<double>(size, 0));
	std::vector<std::vector<double>>sourceMatG(size, std::vector<double>(size, 0));
	std::vector<std::vector<double>>sourceMatB(size, std::vector<double>(size, 0));

	int halfSize = size / 2;
	for (int i = -halfSize; i <= halfSize; i++)
	{
		for (int j = -halfSize; j <= halfSize; j++)
		{
			GLubyte* p = GetDocument()->GetOriginalPixel(source.x + i, source.y + j);
			sourceMatR[i + halfSize][j + halfSize] = p[0];
			sourceMatG[i + halfSize][j + halfSize] = p[1];
			sourceMatB[i + halfSize][j + halfSize] = p[2];
		}
	}
	std::vector<std::vector<double>>gaussian = ConvolutionUtils::getGaussian(5);
	auto blurredMatR = ConvolutionUtils::applyKernel(sourceMatR,gaussian );
	auto blurredMatG = ConvolutionUtils::applyKernel(sourceMatG,gaussian);
	auto blurredMatB = ConvolutionUtils::applyKernel(sourceMatB,gaussian);
	int paintSize = halfSize;
	if (size > 4) {
		paintSize = halfSize - 2;
	}
	for (int i = -paintSize; i <= paintSize; i++)
	{
		for (int j = -paintSize; j <= paintSize; j++)
		{
			glBegin(GL_POINTS);
			glColor3ub(blurredMatR[i + halfSize][j + halfSize], blurredMatG[i + halfSize][j + halfSize], blurredMatB[i + halfSize][j + halfSize]);
			glVertex2d(source.x + i, source.y + j);
			glEnd();
		}
	}
}

void BlurBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

