//
// SharpenBrush.cpp
//
// The implementation of Point Brush. It is a kind of ImpBrush. All your brush implementations
// will look like the file with the different GL primitive calls.
//

#include "impressionistDoc.h"
#include "impressionistUI.h"
#include "SharpenBrush.h"
#include "ConvolutionUtils.h"


SharpenBrush::SharpenBrush(ImpressionistDoc* pDoc, char* name) :
	ImpBrush(pDoc, name)
{
}

void SharpenBrush::BrushBegin(const Point source, const Point target)
{
	BrushMove(source, target);
}

void SharpenBrush::BrushMove(const Point source, const Point target)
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
	std::vector<std::vector<double>>sharpenFilter{ {0,-1,0},{-1,5,-1},{0,-1,0} };
	auto&& sharpenedMatR = ConvolutionUtils::applyKernel(sourceMatR, sharpenFilter);
	auto&& sharpenedMatG = ConvolutionUtils::applyKernel(sourceMatG, sharpenFilter);
	auto&& sharpenedMatB = ConvolutionUtils::applyKernel(sourceMatB, sharpenFilter);
	pixelFilter(sharpenedMatR);
	pixelFilter(sharpenedMatG);
	pixelFilter(sharpenedMatB);
	int paintSize = halfSize;
	if (size > 4) {
		paintSize = halfSize - 2;
	}
	for (int i = -paintSize; i <= paintSize; i++)
	{
		for (int j = -paintSize; j <= paintSize; j++)
		{
			glBegin(GL_POINTS);
			glPointSize(1);
			glColor3ub(sharpenedMatR[i + halfSize][j + halfSize], sharpenedMatG[i + halfSize][j + halfSize], sharpenedMatB[i + halfSize][j + halfSize]);
			glVertex2d(source.x + i, source.y + j);
			glEnd();
		}
	}
}

void SharpenBrush::BrushEnd(const Point source, const Point target)
{
	// do nothing so far
}

void SharpenBrush::pixelFilter(std::vector<std::vector<double>>& mat)
{
	size_t size = mat.size();
	for (size_t i = 0; i < size; i++)
	{
		for (size_t j = 0; j < size; j++)
		{
			if (mat[i][j] > 255) {
				mat[i][j] = 255;
			}
			if (mat[i][j] < 0) {
				mat[i][j] = 0;
			}
		}
	}
}

