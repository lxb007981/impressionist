#include "ConvolutionUtils.h"


std::vector<std::vector<double>> ConvolutionUtils::getGaussian(int size, double sigma)
{
	std::vector<std::vector<double>>res;
    double PI = 3.14126535897931626;
	for (int i = 0; i < size; i++) {
		std::vector<double> row;
		int x, y;
		for (int j = 0; j < size; j++) {
			x = i - size / 2;
			y = j - size / 2;
			double v = exp(-(x * x + y * y) / (2 * sigma * sigma)) / (2 * PI * sigma * sigma);
			row.push_back(v);
		}
		res.push_back(row);
	}
    return res;
}

std::vector<std::vector<double>> ConvolutionUtils::applyKernel(const std::vector<std::vector<double>>& sourceMat, const std::vector<std::vector<double>>& kernel)
{
    int sSize = sourceMat.size(), kSize = kernel.size();
    std::vector<std::vector<double>> res(sSize, std::vector<double>(sSize, 0));
    int padSize = (kSize - 1) / 2;
    bool oddFlag = !(kSize % 2);
    int sSizePadded = sSize + 2 * padSize;
    if (oddFlag)
    {
        sSizePadded += 1;
    }
    std::vector<std::vector<double>> sourcePadded(sSizePadded, std::vector<double>(sSizePadded, 0));
    for (int i = 0; i < sSize; i++)
    {
        for (int j = 0; j < sSize; j++)
        {
            sourcePadded[i + padSize][j + padSize] = sourceMat[i][j];
        }
    }
    double temp = 0.0;
    for (int i = 0; i < sSize; ++i)
    {
        for (int j = 0; j < sSize; ++j)
        {
            temp = 0.0;
            for (int m = 0; m < kSize; m++)
            {
                for (int n = 0; n < kSize; n++)
                {
                    temp += sourcePadded[i + m][j + n] * kernel[kSize - m - 1][kSize - n - 1];
                }
            }
            res[i][j] = temp;
        }
    }
    return res;
}
std::vector<std::vector<double>> ConvolutionUtils::applyKernelNonSquare(const std::vector<std::vector<double>>& sourceMat, const std::vector<std::vector<double>>& kernel)
{
    int height = sourceMat.size(), width = sourceMat[0].size(), kSize = kernel.size();
    std::vector<std::vector<double>> res(height, std::vector<double>(width, 0));
    int padLeftTop, padRightBottom;
    if ((kSize - 1) % 2)
    { //odd
        padLeftTop = (kSize - 1) / 2;
        padRightBottom = padLeftTop + 1;
    }
    else
    { //even
        padLeftTop = padRightBottom = (kSize - 1) / 2;
    }
    int paddedHeight = height + padLeftTop + padRightBottom;
    int paddedWidth = width + padLeftTop + padRightBottom;
    std::vector<std::vector<double>> sourcePadded(paddedHeight, std::vector<double>(paddedWidth, 0));
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            sourcePadded[i + padLeftTop][j + padLeftTop] = sourceMat[i][j];
        }
    }
    double temp = 0.0;
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            temp = 0.0;
            for (int m = 0; m < kSize; m++)
            {
                for (int n = 0; n < kSize; n++)
                {
                    temp += sourcePadded[i + m][j + n] * kernel[kSize - m - 1][kSize - n - 1];
                }
            }
            res[i][j] = temp;
        }
    }
    return res;
}
