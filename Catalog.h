#pragma once

#include "Book.h"
#include "Textbook.h"
#include "Magazine.h"
#include <cstddef>
#include <string>
#include <vector>

namespace miit::algebra
{
	/**
	* @brief Справочная библиотеки: поиск изданий по названию, автору, тематике, издательству и выдача местонахождения на полке
	*        Каталог не владеет изданиями: он хранит ссылки на три списка (книги, учебники, журналы), которые должны существовать, пока существует каталог
	*        Поиск выполняется по вхождению подстроки с учётом регистра
	*        Результат поиска - текст с описанием найденных изданий (пустая строка, если ничего не найдено)
	*/
	class Catalog
	{
		private:
			/**
			* @brief Поле издания, по которому выполняется поиск
			*/
			enum class Field
			{
				Title,
				Author,
				Topic,
				Publisher
			};

			const std::vector<Book>& books;
			const std::vector<Textbook>& textbooks;
			const std::vector<Magazine>& magazines;

			/**
			* @brief Проверить, что строка text содержит подстроку part
			*/
			static bool contains(const std::string& text, const std::string& part);

			/**
			* @brief Проверить, подходит ли издание под поисковый запрос по выбранному полю
			*/
			static bool matches(const Publication& publication, const Field field, const std::string& query);

			/**
			* @brief Добавить в result описания всех изданий списка
			*/
			template <typename T>
			static void appendAll(const std::vector<T>& list, std::string& result);

			/**
			* @brief Добавить в result описания изданий списка, подходящих под запрос
			*/
			template <typename T>
			static void appendFound(const std::vector<T>& list, const Field field, const std::string& query, std::string& result);

			/**
			* @brief Добавить в result местонахождение изданий списка с данным названием
			*/
			template <typename T>
			static void appendLocations(const std::vector<T>& list, const std::string& title, std::string& result);

			/**
			* @brief Найти издания во всех трёх списках (сначала книги, затем учебники, затем журналы)
			*/
			std::string findBy(const Field field, const std::string& query) const;

		public:
			/**
			* @brief Конструктор
			* @param books Список книг
			* @param textbooks Список учебников
			* @param magazines Список журналов
			*/
			Catalog(const std::vector<Book>& books, const std::vector<Textbook>& textbooks, const std::vector<Magazine>& magazines);

			/**
			* @brief Количество изданий в каталоге
			*/
			size_t getCount() const;

			/**
			* @brief Описание всех изданий каталога
			*/
			std::string listAll() const;

			/**
			* @brief Найти издания по названию
			*/
			std::string findByTitle(const std::string& title) const;

			/**
			* @brief Найти труды автора. Учитывает соавторство: издание подходит, если автор указан среди любых его авторов
			*/
			std::string findByAuthor(const std::string& author) const;

			/**
			* @brief Найти издания по тематике
			*/
			std::string findByTopic(const std::string& topic) const;

			/**
			* @brief Найти издания по издательству
			*/
			std::string findByPublisher(const std::string& publisher) const;

			/**
			* @brief Местонахождение изданий с данным названием
			*        Каждая строка имеет вид "Название: стеллаж N, полка M"
			*        Если ничего не найдено, возвращает пустую строку
			*/
			std::string getLocation(const std::string& title) const;
	};
}
