#include "book.h"

Book::Book (std::string title, std::string author, std::string isbn, int pages, ReadStatus currentStatus) {
  this -> title = title;
  this -> author = author;
  this -> isbn = isbn;
  this -> pages = pages;
  this -> currentStatus = currentStatus;
}

void Book::toString() {
  std::cout << '\n'
            << "Title: " << this -> title << '\n'
            << "Author: " << this -> author << '\n'
            << "ISBN: " << this -> isbn << '\n'
            << "Pages: " << this -> pages << '\n';
  switch(this -> currentStatus){
    case ReadStatus::NotRead:
      std::cout << "Status: Not read" << '\n';
      break;
    case ReadStatus::Reading:
      std::cout << "Status: Reading" << '\n';
      break;
    case ReadStatus::Finished:
      std::cout << "Status: Finished" << '\n';
      break;
    case ReadStatus::Dropped:
      std::cout << "Status: Dropped" << '\n';
      break;
  }
  std::cout << '\n';
}
