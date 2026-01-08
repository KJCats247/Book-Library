#include "library.h"

Library::Library() {}

void Library::addBook(Book newBook) {
  this -> books.push_back(newBook);
}

void Library::printAllBooks() {
  std::cout << books.size() << '\n';
  for ( Book book : books ) {
    std::cout << "---" << '\n';
    std::cout << book.title << " by " << book.author << '\n';
    std::cout << "---" << '\n';
  }
}

void Library::searchTitle() {
  std::string query;
  std::cin.ignore(10000, '\n');
  std::cout << "Title: ";
  std::getline(std::cin, query);
  for (Book& book : books) {
    if (book.title == query) {
      book.toString();
      return;
    }
  }
  std::cout << "Found None" << '\n';
}

void Library::removeBook() {
  std::string query;
  std::cin.ignore(10000, '\n');
  std::cout << "Title: ";
  std::getline(std::cin, query);
  for (int i = 0; i < books.size(); i++) {
    if (books[i].title == query) {
      books[i].toString();
      std::cout << "Is this the right Book?" << '\n';
      std::cout << "1: Yes" << '\n'
                << "2: No" << '\n';
      int temp;
      std::cin >> temp;
      if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        temp = -1;
      }
      if (temp == 1) {
        std::cout << '\n' << "Deleting " << books[i].title << " by " << books[i].author << '\n';
        books.erase(books.begin() + i);
        return;
      } else {
        continue;
      }
    }
  }
  std::cout << "Found None" << '\n';
}

void Library::saveToFile() {
  std::ofstream saveFile("saveFile.txt");
  for (Book book : books) {
    saveFile << book.title << ';' 
             << book.author << ';' 
             << book.isbn << ';' 
             << book.pages << ';';
    switch(book.currentStatus){
      case ReadStatus::NotRead:
        saveFile << "NotRead" << '\n';
        break;
      case ReadStatus::Reading:
        saveFile << "Reading" << '\n';
        break;
      case ReadStatus::Finished:
        saveFile << "Finished" << '\n';
        break;
      case ReadStatus::Dropped:
        saveFile << "Dropped" << '\n';
        break;
    }
  }
}

void Library::loadFromFile() {
  std::ifstream saveFile("saveFile.txt");
  std::cout << "Loading..." << '\n';
  
  std::string title;
  std::string author;
  std::string isbn;
  std::string pagesStr;
  std::string statusStr;

  if (saveFile.is_open()) {
    while (std::getline(saveFile, title, ';')) { 
      std::getline(saveFile, author, ';'); 
      std::getline(saveFile, isbn, ';'); 
      std::getline(saveFile, pagesStr, ';'); 
      std::getline(saveFile, statusStr, '\n'); 

      ReadStatus currentStatus;

      if ( statusStr == "NotRead" ) {
          currentStatus = ReadStatus::NotRead;
      } else if (statusStr == "Reading") {
          currentStatus = ReadStatus::Reading;
      } else if (statusStr == "Finished") {
          currentStatus = ReadStatus::Finished;
      } else{
          currentStatus = ReadStatus::Dropped;
      }

      Book book(title, author, isbn, std::stoi(pagesStr), currentStatus);

      books.push_back(book);
    }
    std::cout << "Finished Loading" << '\n';
  }
}
