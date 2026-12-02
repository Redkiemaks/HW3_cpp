// best выводит запись с максимальным баллом в формате id:score.
// При равенстве баллов берётся первая запись. Пустой журнал вызывает StateError.

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

class ParseError : public LabError {
public:
  using LabError::LabError;
};

class RangeError : public LabError {
public:
  RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
public:
  using LabError::LabError;
};

struct Entry {
  int id;
  int score;
};

void CheckNoExtraArguments(std::istringstream& input) {
  std::string extra;
  if (input >> extra) {
    throw ParseError("unexpected argument");
  }
}

void Add(std::vector<Entry>& journal, std::istringstream& input) {
  Entry entry{};
  if (!(input >> entry.id >> entry.score)) {
    throw ParseError("expected integer id and score");
  }
  CheckNoExtraArguments(input);
  if (entry.score < 0 || entry.score > 10) {
    throw RangeError();
  }
  journal.push_back(entry);
}

void Undo(std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void List(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  const char* separator = "";
  for (const Entry& entry : journal) {
    std::cout << separator << entry.id << ':' << entry.score;
    separator = " ";
  }
  std::cout << '\n';
}

void Best(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("no scores in journal");
  }

  Entry best = journal.front();
  for (const Entry& entry : journal) {
    if (entry.score > best.score) {
      best = entry;
    }
  }
  std::cout << best.id << ':' << best.score << '\n';
}

int main() {
  std::vector<Entry> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream input(line);
      std::string command;
      if (!(input >> command)) {
        throw ParseError("missing command");
      }

      if (command == "add") {
        Add(journal, input);
        continue;
      }

      CheckNoExtraArguments(input);
      if (command == "undo") {
        Undo(journal);
      } else if (command == "list") {
        List(journal);
      } else if (command == "best") {
        Best(journal);
      } else if (command == "stop") {
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
  return 0;
}
