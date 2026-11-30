#include "Publication.h"
#include "Book.h"
#include "Textbook.h"
#include "Magazine.h"
#include "Catalog.h"

#include <iostream>
#include <string>
#include <vector>

using namespace miit::algebra;

Book warAndPeace("Война и мир", std::vector<std::string>{ "Толстой Л.Н." },
	"Классика", "Азбука", 2018, 1, 1);

Book hardToBeAGod("Трудно быть богом", std::vector<std::string>{ "Стругацкий А.Н.", "Стругацкий Б.Н." },
	"Фантастика", "АСТ", 2017, 2, 1);

Textbook discreteMath("Дискретная математика", std::vector<std::string>{ "Новиков Ф.А.", "Стругацкий А.Н." },
	"Математика", "Питер", 2016, 3, 2, "Дискретная математика");

Magazine scienceAndLife("Наука и жизнь", std::vector<std::string>{},
	"Классика", "Азбука", 2023, 4, 1, 5);

const std::vector<const Publication*> collection =
{
	&warAndPeace, &hardToBeAGod, &discreteMath, &scienceAndLife
};

int failed = 0;
int total = 0;

bool nearSize(const size_t actual, const size_t expected);
bool contains(const std::string& text, const std::string& part);
void check(bool condition, const std::string& name);
void testPublications();
void testPolymorphism();
void testFindByTitle();
void testFindByAuthor();
void testFindByTopicAndPublisher();
void testLocation();
void testListToString();
void testEmptyCatalog();

int main()
{
	testPublications();
	testPolymorphism();
	testFindByTitle();
	testFindByAuthor();
	testFindByTopicAndPublisher();
	testLocation();
	testListToString();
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

void testPolymorphism()
{

	check(nearSize(collection.size(), 4), "Коллекция: размер");
	check(!collection[0]->getKind().compare("Книга"), "Полиморфизм: Book через базовый класс");
	check(!collection[2]->getKind().compare("Учебник"), "Полиморфизм: Textbook через базовый класс");
	check(!collection[3]->getKind().compare("Журнал"), "Полиморфизм: Magazine через базовый класс");
	check(contains(collection[2]->toString(), "Дисциплина:"), "Полиморфизм: toString наследника");
}

void testFindByTitle()
{
	Catalog catalog(collection);

	check(nearSize(catalog.getCount(), 4), "Catalog: количество изданий");

	std::vector<const Publication*> found = catalog.findByTitle("Война");
	check(nearSize(found.size(), 1) && !found[0]->getTitle().compare("Война и мир"), "findByTitle: часть названия");

	check(catalog.findByTitle("Несуществующая").empty(), "findByTitle: ничего не найдено");
}

void testFindByAuthor()
{
	Catalog catalog(collection);

	std::vector<const Publication*> found = catalog.findByAuthor("Стругацкий А.Н.");
	check(nearSize(found.size(), 2), "findByAuthor: учитывает соавторство");
	check(!found[0]->getTitle().compare("Трудно быть богом") && !found[1]->getTitle().compare("Дискретная математика"),
		"findByAuthor: найдены нужные труды");

	check(nearSize(catalog.findByAuthor("Стругацкий Б.Н.").size(), 1), "findByAuthor: второй соавтор");
	check(catalog.findByAuthor("Неизвестный").empty(), "findByAuthor: автор не найден");
}

void testFindByTopicAndPublisher()
{
	Catalog catalog(collection);

	check(nearSize(catalog.findByTopic("Классика").size(), 2), "findByTopic: книга и журнал одной тематики");
	check(catalog.findByTopic("Кулинария").empty(), "findByTopic: ничего не найдено");

	std::vector<const Publication*> found = catalog.findByPublisher("Азбука");
	check(nearSize(found.size(), 2), "findByPublisher: два издания издательства");
	check(catalog.findByPublisher("Нет такого").empty(), "findByPublisher: ничего не найдено");
}

void testLocation()
{
	Catalog catalog(collection);

	check(!catalog.getLocation("Трудно быть богом").compare("Трудно быть богом: стеллаж 2, полка 1\n"),
		"getLocation: местонахождение книги");
	check(catalog.getLocation("Нет такой").empty(), "getLocation: книга не найдена");
}

void testListToString()
{
	Catalog catalog(collection);

	std::string text = Catalog::listToString(catalog.findByTitle("Наука"));
	check(contains(text, "[Журнал] Наука и жизнь"), "listToString: описание найденного издания");

	std::vector<const Publication*> empty;
	check(Catalog::listToString(empty).empty(), "listToString: пустой список");
}

void testEmptyCatalog()
{
	std::vector<const Publication*> emptyCollection;
	Catalog catalog(emptyCollection);

	check(nearSize(catalog.getCount(), 0), "Пустой каталог: размер");
	check(catalog.findByTitle("Война").empty(), "Пустой каталог: поиск по названию");
	check(catalog.findByAuthor("Толстой").empty(), "Пустой каталог: поиск по автору");
	check(catalog.getLocation("Война").empty(), "Пустой каталог: местонахождение");
}
