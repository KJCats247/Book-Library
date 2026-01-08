#pragma once
#include <iostream>
#include <string>

enum class ReadStatus {
  NotRead,
  Reading,
  Finished,
  Dropped
};

class Book{
public:
  std::string title;
  std::string author;
  std::string isbn;
  int         pages;
  ReadStatus currentStatus;

  Book(std::string title, std::string author, std::string isbn, int pages, ReadStatus currentStatus);

  void toString();
};
