#pragma once
#include <vector>
#include <iostream>
#include <fstream>
#include "book.h"

class Library{
public:
  std::vector<Book> books;

  Library();

  void addBook(Book newBook);

  void searchTitle();

  void removeBook();

  void printAllBooks();

  void saveToFile();

  void loadFromFile();
};
