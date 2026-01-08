#include <iostream>
#include <string>
#include "library.h"
#include "book.h"

Book createBookFromInput();

int main() {
  Library lib;
  lib.loadFromFile();
  {
    int user_input;
    do {
      std::cout << "What do you want to do?\n"
        << '\n'
        << "[1] Add a Book\n"
        << "[2] Search a Book\n"
        << "[3] Remove a Book\n"
        << "[4] Show all Books\n"
        << "[5] Save changes\n"
        << "[0] Quit\n"
        << '\n'
        << "Please enter a digit from 0 to 5: ";
      std::cin >> user_input;

      if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        user_input = -1;
      }
      
      switch(user_input){
        case 1:
          {
            Book newBook = createBookFromInput();
            lib.addBook(newBook);
          }
          break;
        case 2:
          lib.searchTitle();
          break;
        case 3:
          lib.removeBook();
          break;
        case 4:
          lib.printAllBooks();
          break;
        case 5:
          lib.saveToFile();
          break;
        case 0: 
          break;
        default:
          std::cout << '\n' << "Invalid input" << '\n' << '\n';
      }
    } while (user_input != 0);
  }

  return 0;
}

Book createBookFromInput() {
  std::string title;
  std::string author;
  std::string isbn;
  int pages;
  ReadStatus currentStatus;

  std::cin.ignore(10000, '\n');
  std::cout << "Please enter the: " << '\n' << "Title: ";
  std::getline(std::cin, title);

  std::cout << "Author: ";
  std::getline(std::cin, author);

  std::cout << "ISBN: ";
  std::getline(std::cin, isbn);

  std::cout << "Page count: ";
  std::cin >> pages;

  std::cout << "Current Status: " << '\n'
            << "1: Not read" << '\n'
            << "2: Reading" << '\n'
            << "3: Finished" << '\n'
            << "4: Dropped" << '\n';
  int temp;
  std::cin >> temp;
  if (std::cin.fail()) {
    std::cin.clear();
    std::cin.ignore(10000, '\n');
    temp = -1;
  }

  switch(temp) {
    case 1:
      currentStatus = ReadStatus::NotRead;
      break;
    case 2:
      currentStatus = ReadStatus::Reading;
      break;
    case 3:
      currentStatus = ReadStatus::Finished;
      break;
    case 4:
      currentStatus = ReadStatus::Dropped;
      break;
    default:
      std::cout << "Invalid input, set to Not read" << '\n';
      currentStatus = ReadStatus::NotRead;
      break;
  }

  return Book(title, author, isbn, pages, currentStatus);

}
