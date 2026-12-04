#include "Book.h"
#include "Textbook.h"
#include "Magazine.h"
#include "Catalog.h"

#include <iostream>
#include <string>
#include <vector>

using namespace miit::algebra;

int failed = 0;
int total = 0;

const std::vector<Book> books =
{
	Book("Война и мир", std::vector<std::string>{ "Толстой Л.Н." },
		"Классика", "Азбука", 2018, 1, 1),
	Book("Трудно быть богом", std::vector<std::string>{ "Стругацкий А.Н.", "Стругацкий Б.Н." },
		"Фантастика", "АСТ", 2017, 2, 1)
};

const std::vector<Textbook> textbooks =
{
	Textbook("Дискретная математика", std::vector<std::string>{ "Новиков Ф.А.", "Стругацкий А.Н." },
		"Математика", "Питер", 2016, 3, 2, "Дискретная математика")
};

const std::vector<Magazine> magazines =
{
	Magazine("Наука и жизнь", std::vector<std::string>{},
		"Классика", "Азбука", 2023, 4, 1, 5)
};

bool nearSize(const size_t actual, const size_t expected);
bool contains(const std::string& text, const std::string& part);
size_t countItems(const std::string& text);
void check(bool condition, const std::string& name);
void testPublications();
void testListAll();
void testFindByTitle();
void testFindByAuthor();
void testFindByTopicAndPublisher();
void testLocation();
void testEmptyCatalog();

int main()
{
	testPublications();
	testListAll();
	testFindByTitle();
	testFindByAuthor();
	testFindByTopicAndPublisher();
	testLocation();
	testEmptyCatalog();

	std::cout << "\nПройдено: " << (total - failed) << " из " << total << std::endl;
	return !failed ? 0 : 1;
}

bool nearSize(const size_t actual, const size_t expected)
{
	return actual >= expected && actual <= expected;
}

bool contains(const std::string& text, const std::string& part)
{
	return text.find(part) != std::string::npos;
}

// Каждое издание в описании содержит одну строку "Расположение:", по ним считаем издания
size_t countItems(const std::string& text)
{
	size_t count = 0;
	size_t position = text.find("Расположение:");
	while (position != std::string::npos)
	{
		count++;
		position = text.find("Расположение:", position + 1);
	}
	return count;
}

void check(bool condition, const std::string& name)
{
	total++;
	if (!condition)
	{
		failed++;
		std::cout << "[FAIL] " << name << std::endl;
	}
	else
	{
		std::cout << "[ OK ] " << name << std::endl;
	}
}

void testPublications()
{
	Book book("Война и мир", std::vector<std::string>{ "Толстой Л.Н." },
		"Классика", "Азбука", 2018, 3, 2);

	check(!book.getTitle().compare("Война и мир"), "Book: название");
	check(nearSize(book.getAuthors().size(), 1) && !book.getAuthors()[0].compare("Толстой Л.Н."), "Book: авторы");
	check(!book.getTopic().compare("Классика"), "Book: тематика");
	check(!book.getPublisher().compare("Азбука"), "Book: издательство");
	check(nearSize(book.getYear(), 2018), "Book: год издания");
	check(nearSize(book.getRack(), 3) && nearSize(book.getShelf(), 2), "Book: стеллаж и полка");
	check(!book.getLocation().compare("стеллаж 3, полка 2"), "Book: местонахождение");
	check(!book.getKind().compare("Книга"), "Book: вид издания");
	check(contains(book.toString(), "[Книга] Война и мир"), "Book: toString содержит вид и название");

	Book coauthors("Трудно быть богом", std::vector<std::string>{ "Стругацкий А.Н.", "Стругацкий Б.Н." },
		"Фантастика", "АСТ", 2017, 2, 1);
	check(!coauthors.getAuthorsText().compare("Стругацкий А.Н., Стругацкий Б.Н."), "Book: соавторы через запятую");

	Textbook textbook("Дискретная математика", std::vector<std::string>{ "Новиков Ф.А." },
		"Математика", "Питер", 2016, 3, 1, "Информатика");
	check(!textbook.getKind().compare("Учебник"), "Textbook: вид издания");
	check(!textbook.getDiscipline().compare("Информатика"), "Textbook: дисциплина");
	check(contains(textbook.toString(), "Дисциплина: Информатика"), "Textbook: toString содержит дисциплину");

	Magazine magazine("Наука и жизнь", std::vector<std::string>{},
		"Научно-популярный", "Правда", 2023, 4, 1, 5);
	check(!magazine.getKind().compare("Журнал"), "Magazine: вид издания");
	check(nearSize(magazine.getIssueNumber(), 5), "Magazine: номер выпуска");
	check(!magazine.getAuthorsText().compare("не указаны"), "Magazine: авторов нет");
	check(contains(magazine.toString(), "Номер выпуска: 5"), "Magazine: toString содержит номер выпуска");
}

void testListAll()
{
	Catalog catalog(books, textbooks, magazines);
	std::string text = catalog.listAll();

	check(nearSize(catalog.getCount(), 4), "Catalog: количество изданий");
	check(nearSize(countItems(text), 4), "listAll: все издания в описании");
	check(contains(text, "[Книга] Война и мир"), "listAll: книга");
	check(contains(text, "[Учебник] Дискретная математика"), "listAll: учебник");
	check(contains(text, "[Журнал] Наука и жизнь"), "listAll: журнал");
}

void testFindByTitle()
{
	Catalog catalog(books, textbooks, magazines);

	std::string found = catalog.findByTitle("Война");
	check(nearSize(countItems(found), 1) && contains(found, "Война и мир"), "findByTitle: часть названия");

	check(catalog.findByTitle("Несуществующая").empty(), "findByTitle: ничего не найдено");
}

void testFindByAuthor()
{
	Catalog catalog(books, textbooks, magazines);

	std::string found = catalog.findByAuthor("Стругацкий А.Н.");
	check(nearSize(countItems(found), 2), "findByAuthor: учитывает соавторство");
	check(contains(found, "Трудно быть богом") && contains(found, "Дискретная математика"),
		"findByAuthor: найдены нужные труды");

	check(nearSize(countItems(catalog.findByAuthor("Стругацкий Б.Н.")), 1), "findByAuthor: второй соавтор");
	check(catalog.findByAuthor("Неизвестный").empty(), "findByAuthor: автор не найден");
}

void testFindByTopicAndPublisher()
{
	Catalog catalog(books, textbooks, magazines);

	std::string byTopic = catalog.findByTopic("Классика");
	check(nearSize(countItems(byTopic), 2), "findByTopic: книга и журнал одной тематики");
	check(contains(byTopic, "Война и мир") && contains(byTopic, "Наука и жизнь"), "findByTopic: найдены нужные издания");
	check(catalog.findByTopic("Кулинария").empty(), "findByTopic: ничего не найдено");

	check(nearSize(countItems(catalog.findByPublisher("Азбука")), 2), "findByPublisher: два издания издательства");
	check(catalog.findByPublisher("Нет такого").empty(), "findByPublisher: ничего не найдено");
}

void testLocation()
{
	Catalog catalog(books, textbooks, magazines);

	check(!catalog.getLocation("Трудно быть богом").compare("Трудно быть богом: стеллаж 2, полка 1\n"),
		"getLocation: местонахождение книги");
	check(!catalog.getLocation("Дискретная").compare("Дискретная математика: стеллаж 3, полка 2\n"),
		"getLocation: местонахождение учебника");
	check(catalog.getLocation("Нет такой").empty(), "getLocation: книга не найдена");
}

void testEmptyCatalog()
{
	std::vector<Book> noBooks;
	std::vector<Textbook> noTextbooks;
	std::vector<Magazine> noMagazines;
	Catalog catalog(noBooks, noTextbooks, noMagazines);

	check(nearSize(catalog.getCount(), 0), "Пустой каталог: размер");
	check(catalog.listAll().empty(), "Пустой каталог: список изданий");
	check(catalog.findByTitle("Война").empty(), "Пустой каталог: поиск по названию");
	check(catalog.findByAuthor("Толстой").empty(), "Пустой каталог: поиск по автору");
	check(catalog.getLocation("Война").empty(), "Пустой каталог: местонахождение");
}
