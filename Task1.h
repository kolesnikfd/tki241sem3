#pragma once

#include "Exercise.h"

namespace miit::algebra
{
	/**
	* @brief Задание 1 (вариант 12): заменить нулём элементы,
	*        кратные трём, в каждом столбце матрицы.
	*/
	class Task1 : public Exercise
	{
		public:
			/**
			* @brief Конструктор
			*/
			Task1(Matrix<int>& matrix, const Generator& generator);

			/**
			* @brief Выполнить задание
			*/
			void solve() override;
	};
}
