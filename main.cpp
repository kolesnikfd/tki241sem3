#include "Matrix.h"
#include "Generator.h"
#include "RandomGenerator.h"
#include "IStreamGenerator.h"
#include "ZeroGenerator.h"
#include "ConstGenerator.h"
#include "Task1.h"
#include "Task2.h"

#include <iostream>

using namespace miit::algebra;

/**
* @brief Способы заполнения матрицы
*/
enum class FillMode
{
	Random = 1,
	Keyboard = 2,
	Zeros = 3,
	Constant = 4
};

/**
* @brief Вывод матрицы с заголовком. Для пустой матрицы выводит сообщение
* @param title Заголовок, который печатается перед матрицей
* @param matrix Матрица для вывода
*/
void printMatrix(const std::string& title, const Matrix<int>& matrix);

/**
* @brief Печать меню выбора способа заполнения матрицы
*/
void printMenu();

/**
* @brief Выполнение обоих заданий. У каждого задания своя матрица, она заполняется в конструкторе задания. Результат каждого шага выводится на экран
* @param rows Количество строк матриц
* @param cols Количество столбцов матриц
* @param generator Генератор, которым заполняются матрицы
*/
void runExercises(const size_t rows, const size_t cols, const Generator& generator);

/**
* @brief Точка входа в программу. Запрашивает размеры матрицы и способ заполнения, создаёт нужный генератор и запускает выполнение заданий
* @return 0 при успешном завершении, 1 при неверных размерах или пункте меню
*/
int main()
{
	int n = 0;
	int m = 0;
	std::cout << "Введите количество строк n и столбцов m: ";
	std::cin >> n >> m;

	if (n <= 0 || m <= 0)
	{
		std::cout << "Размеры должны быть положительными" << std::endl;
		return 1;
	}

	size_t rows = static_cast<size_t>(n);
	size_t cols = static_cast<size_t>(m);

	printMenu();
	int choice = 0;
	std::cin >> choice;

	switch (static_cast<FillMode>(choice))
	{
		case FillMode::Random:
		{
			int min = 0;
			int max = 0;
			std::cout << "Введите границы диапазона (min max): ";
			std::cin >> min >> max;
			RandomGenerator generator(min, max);
			runExercises(rows, cols, generator);
			break;
		}
		case FillMode::Keyboard:
		{
			std::cout << "Числа вводятся по строкам, через пробел или Enter. "
				<< "Матрицу нужно ввести для каждого задания" << std::endl;
			IStreamGenerator generator(std::cin);
			runExercises(rows, cols, generator);
			break;
		}
		case FillMode::Zeros:
		{
			ZeroGenerator generator;
			runExercises(rows, cols, generator);
			break;
		}
		case FillMode::Constant:
		{
			int value = 0;
			std::cout << "Введите число: ";
			std::cin >> value;
			ConstGenerator generator(value);
			runExercises(rows, cols, generator);
			break;
		}
		default:
		{
			std::cout << "Такого пункта меню нет" << std::endl;
			return 1;
		}
	}

	return 0;
}

void printMatrix(const std::string& title, const Matrix<int>& matrix)
{
	std::cout << title << std::endl;
	if (matrix.getRows() == 0)
	{
		std::cout << "(пустая матрица)" << std::endl;
	}
	else
	{
		std::cout << matrix << std::endl;
	}
}

void printMenu()
{
	std::cout << "Как заполнить матрицу?" << std::endl;
	std::cout << static_cast<int>(FillMode::Random) << " - случайными числами" << std::endl;
	std::cout << static_cast<int>(FillMode::Keyboard) << " - с клавиатуры" << std::endl;
	std::cout << static_cast<int>(FillMode::Zeros) << " - нулями" << std::endl;
	std::cout << static_cast<int>(FillMode::Constant) << " - одним и тем же числом" << std::endl;
}

void runExercises(const size_t rows, const size_t cols, const Generator& generator)
{
	Matrix<int> matrix1(rows, cols);
	Matrix<int> matrix2(rows, cols);

	std::cout << "\nЗадание 1: заполнение матрицы" << std::endl;
	Task1 task1(matrix1, generator);
	printMatrix("Исходная матрица:", matrix1);
	task1.solve();
	printMatrix("Кратные трём заменены нулём:", matrix1);

	std::cout << "Задание 2: заполнение матрицы" << std::endl;
	Task2 task2(matrix2, generator);
	printMatrix("Исходная матрица:", matrix2);
	task2.solve();
	printMatrix("Удалены строки, где 2-й элемент > предпоследнего:", matrix2);

	Matrix<int> copy = matrix2;
	Matrix<int> other;
	other = copy;
	printMatrix("Копия итоговой матрицы задания 2:", other);
}
