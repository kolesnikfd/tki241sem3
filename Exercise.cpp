#include "Exercise.h"

miit::algebra::Exercise::Exercise(Matrix<int>& matrix, const Generator& generator)
	: matrix{ matrix }, generator{ generator }
{
	this->matrix.fill(this->generator);
}

miit::algebra::Exercise::~Exercise()
{
}
