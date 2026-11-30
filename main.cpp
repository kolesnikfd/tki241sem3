#include "Publication.h"
#include "Book.h"
#include "Textbook.h"
#include "Magazine.h"
#include "Catalog.h"

#include <iostream>
#include <string>
#include <vector>

using namespace miit::algebra;

/**
* @brief Пункты меню справочной библиотеки
*/
enum class MenuItem
{
	Exit = 0,
	ShowAll = 1,
	FindByTitle = 2,
	FindByAuthor = 3,
	FindByTopic = 4,
	FindByPublisher = 5,
	ShowLocation = 6
};

/**
* @brief Вывод всех изданий коллекции
* @param collection Коллекция изданий
*/
void printCollection(const std::vector<const Publication*>& collection);

/**
* @brief Вывод результата поиска с заголовком. Если ничего не найдено, выводит сообщение
* @param title Заголовок результата
* @param found Найденные издания
*/
void printResult(const std::string& title, const std::vector<const Publication*>& found);

/**
* @brief Ввод строки после вывода приглашения
* @param prompt Текст приглашения к вводу
* @return Введённая строка
*/
std::string readLine(const std::string& prompt);

/**
* @brief Печать меню справочной библиотеки
*/
void printMenu();

/**
* @brief Точка входа в демонстрационную программу. Создаёт издания, коллекцию указателей на них и каталог, затем в цикле выводит меню и выполняет выбранный поиск до выхода
* @return 0 при завершении программы
*/
int main()
{
	Book warAndPeace("Война и мир", std::vector<std::string>{ "Толстой Л.Н." },
		"Классика", "Азбука", 2018, 1, 1);

	Book masterAndMargarita("Мастер и Маргарита", std::vector<std::string>{ "Булгаков М.А." },
		"Классика", "Азбука", 2019, 1, 2);

	Book hardToBeAGod("Трудно быть богом", std::vector<std::string>{ "Стругацкий А.Н.", "Стругацкий Б.Н." },
		"Фантастика", "АСТ", 2017, 2, 1);

	Textbook cppTextbook("Программирование на C++", std::vector<std::string>{ "Страуструп Б." },
		"Программирование", "Диалектика", 2020, 3, 1, "Объектно-ориентированное программирование");

	Textbook discreteMath("Дискретная математика", std::vector<std::string>{ "Новиков Ф.А.", "Иванов И.И." },
		"Математика", "Питер", 2016, 3, 2, "Дискретная математика");

	Magazine scienceAndLife("Наука и жизнь", std::vector<std::string>{},
		"Научно-популярный", "Правда", 2023, 4, 1, 5);

	std::vector<const Publication*> collection =
	{
		&warAndPeace, &masterAndMargarita, &hardToBeAGod,
		&cppTextbook, &discreteMath, &scienceAndLife
	};

	std::cout << "Все издания библиотеки:" << std::endl;
	printCollection(collection);

	Catalog catalog(collection);

	bool running = true;
	while (running)
	{
		printMenu();

		int choice = 0;
		if (!(std::cin >> choice))
		{
			std::cout << std::endl << "Ввод завершён" << std::endl;
			break;
		}

		switch (static_cast<MenuItem>(choice))
		{
			case MenuItem::ShowAll:
			{
				printCollection(collection);
				break;
			}
			case MenuItem::FindByTitle:
			{
				std::string title = readLine("Введите название: ");
				printResult("\nРезультат поиска по названию:", catalog.findByTitle(title));
				break;
			}
			case MenuItem::FindByAuthor:
			{
				std::string author = readLine("Введите автора: ");
				printResult("\nТруды автора:", catalog.findByAuthor(author));
				break;
			}
			case MenuItem::FindByTopic:
			{
				std::string topic = readLine("Введите тематику: ");
				printResult("\nИздания по тематике:", catalog.findByTopic(topic));
				break;
			}
			case MenuItem::FindByPublisher:
			{
				std::string publisher = readLine("Введите издательство: ");
				printResult("\nИздания издательства:", catalog.findByPublisher(publisher));
				break;
			}
			case MenuItem::ShowLocation:
			{
				std::string title = readLine("Введите название книги: ");
				std::string location = catalog.getLocation(title);
				if (location.empty())
				{
					std::cout << "\nКнига не найдена" << std::endl;
				}
				else
				{
					std::cout << "\nМестонахождение:" << std::endl << location;
				}
				break;
			}
			case MenuItem::Exit:
			{
				running = false;
				break;
			}
			default:
			{
				std::cout << "Такого пункта меню нет" << std::endl;
				break;
			}
		}
		std::cout << std::endl;
	}

	return 0;
}

void printCollection(const std::vector<const Publication*>& collection)
{
	for (size_t i = 0; i < collection.size(); i++)
	{
		std::cout << collection[i]->toString() << std::endl;
	}
}

void printResult(const std::string& title, const std::vector<const Publication*>& found)
{
	std::cout << title << std::endl;
	if (found.empty())
	{
		std::cout << "Ничего не найдено" << std::endl;
	}
	else
	{
		std::cout << Catalog::listToString(found);
	}
}

std::string readLine(const std::string& prompt)
{
	std::string line;
	std::cout << prompt;
	std::cin >> std::ws;
	std::getline(std::cin, line);
	return line;
}

void printMenu()
{
	std::cout << "Справочная библиотеки" << std::endl;
	std::cout << static_cast<int>(MenuItem::ShowAll) << " - показать все издания" << std::endl;
	std::cout << static_cast<int>(MenuItem::FindByTitle) << " - найти по названию" << std::endl;
	std::cout << static_cast<int>(MenuItem::FindByAuthor) << " - найти труды автора" << std::endl;
	std::cout << static_cast<int>(MenuItem::FindByTopic) << " - найти по тематике" << std::endl;
	std::cout << static_cast<int>(MenuItem::FindByPublisher) << " - найти по издательству" << std::endl;
	std::cout << static_cast<int>(MenuItem::ShowLocation) << " - узнать местонахождение книги" << std::endl;
	std::cout << static_cast<int>(MenuItem::Exit) << " - выход" << std::endl;
	std::cout << "Ваш выбор: ";
}
