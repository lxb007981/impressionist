#ifndef CONVOLUTIONUTILS_H
#define CONVOLUTIONUTILS_H

#include <vector>
class ConvolutionUtils
{
public:
	static std::vector<std::vector<double>>getGaussian(int size, double sigma = 0.84089642);
	static std::vector<std::vector<double>>applyKernel(const std::vector<std::vector<double>>&sourceMat, const std::vector<std::vector<double>>&kernel);
	//conv2(source, kernel, 'same') need to be square source and square kernel
	static std::vector<std::vector<double>>applyKernelNonSquare(const std::vector<std::vector<double>>& sourceMat, const std::vector<std::vector<double>>& kernel);
};

#endif