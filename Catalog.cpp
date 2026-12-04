#include "Catalog.h"

miit::algebra::Catalog::Catalog(const std::vector<Book>& books, const std::vector<Textbook>& textbooks, const std::vector<Magazine>& magazines)
	: books{ books }, textbooks{ textbooks }, magazines{ magazines }
{
}

bool miit::algebra::Catalog::contains(const std::string& text, const std::string& part)
{
	return text.find(part) != std::string::npos;
}

bool miit::algebra::Catalog::matches(const Publication& publication, const Field field, const std::string& query)
{
	switch (field)
	{
		case Field::Title:
		{
			return contains(publication.getTitle(), query);
		}
		case Field::Author:
		{
			const std::vector<std::string>& authors = publication.getAuthors();
			for (size_t i = 0; i < authors.size(); i++)
			{
				if (contains(authors[i], query))
				{
					return true;
				}
			}
			return false;
		}
		case Field::Topic:
		{
			return contains(publication.getTopic(), query);
		}
		case Field::Publisher:
		{
			return contains(publication.getPublisher(), query);
		}
	}
	return false;
}

template <typename T>
void miit::algebra::Catalog::appendAll(const std::vector<T>& list, std::string& result)
{
	for (size_t i = 0; i < list.size(); i++)
	{
		result += list[i].toString() + "\n";
	}
}

template <typename T>
void miit::algebra::Catalog::appendFound(const std::vector<T>& list, const Field field, const std::string& query, std::string& result)
{
	for (size_t i = 0; i < list.size(); i++)
	{
		if (matches(list[i], field, query))
		{
			result += list[i].toString() + "\n";
		}
	}
}

template <typename T>
void miit::algebra::Catalog::appendLocations(const std::vector<T>& list, const std::string& title, std::string& result)
{
	for (size_t i = 0; i < list.size(); i++)
	{
		if (contains(list[i].getTitle(), title))
		{
			result += list[i].getTitle() + ": " + list[i].getLocation() + "\n";
		}
	}
}

std::string miit::algebra::Catalog::findBy(const Field field, const std::string& query) const
{
	std::string result;
	appendFound(this->books, field, query, result);
	appendFound(this->textbooks, field, query, result);
	appendFound(this->magazines, field, query, result);
	return result;
}

size_t miit::algebra::Catalog::getCount() const
{
	return this->books.size() + this->textbooks.size() + this->magazines.size();
}

std::string miit::algebra::Catalog::listAll() const
{
	std::string result;
	appendAll(this->books, result);
	appendAll(this->textbooks, result);
	appendAll(this->magazines, result);
	return result;
}

std::string miit::algebra::Catalog::findByTitle(const std::string& title) const
{
	return this->findBy(Field::Title, title);
}

std::string miit::algebra::Catalog::findByAuthor(const std::string& author) const
{
	return this->findBy(Field::Author, author);
}

std::string miit::algebra::Catalog::findByTopic(const std::string& topic) const
{
	return this->findBy(Field::Topic, topic);
}

std::string miit::algebra::Catalog::findByPublisher(const std::string& publisher) const
{
	return this->findBy(Field::Publisher, publisher);
}

std::string miit::algebra::Catalog::getLocation(const std::string& title) const
{
	std::string result;
	appendLocations(this->books, title, result);
	appendLocations(this->textbooks, title, result);
	appendLocations(this->magazines, title, result);
	return result;
}
