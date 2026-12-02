// Concept PairValue требует, чтобы значения типа можно было вывести
// через << и сравнить через == с результатом, приводимым к bool.
// Pair<WithoutOperators, int> не скомпилируется, если WithoutOperators —
// пустая структура без этих операторов.
// Дополнение FindFirst ищет первую пару по first и возвращает указатель
// на неё. Если совпадения нет, возвращает nullptr.

#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
concept PairValue = requires(std::ostream& out, const T& a, const T& b) {
  { out << a } -> std::same_as<std::ostream&>;
  { a == b } -> std::convertible_to<bool>;
};

template <PairValue T, PairValue U>
class Pair {
public:
  T first;
  U second;

  Pair(const T& first, const U& second) : first(first), second(second) {}

  bool operator==(const Pair& other) const {
    return static_cast<bool>(first == other.first) &&
           static_cast<bool>(second == other.second);
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }
};

template <typename T, typename U>
const Pair<T, U>* FindFirst(const std::vector<Pair<T, U>>& journal,
                           const T& key) {
  for (const Pair<T, U>& pair : journal) {
    if (pair.first == key) {
      return &pair;
    }
  }
  return nullptr;
}

bool ExtraArguments(std::istringstream& input) {
  std::string extra;
  return static_cast<bool>(input >> extra);
}

template <typename T, typename U>
void Print(const std::vector<Pair<T, U>>& journal) {
  const char* separator = "";
  for (const Pair<T, U>& pair : journal) {
    std::cout << separator << pair;
    separator = " ";
  }
  std::cout << '\n';
}

template <typename T, typename U>
bool RunCommand(const std::string& command, std::istringstream& input,
                std::vector<Pair<T, U>>& journal) {
  if (command == "put") {
    T first{};
    U second{};
    if (!(input >> first >> second) || ExtraArguments(input)) {
      return false;
    }
    journal.emplace_back(first, second);
  } else if (command == "print") {
    if (ExtraArguments(input)) {
      return false;
    }
    Print(journal);
  } else if (command == "eq") {
    int i, j;
    if (!(input >> i >> j) || ExtraArguments(input) || i < 0 || j < 0) {
      return false;
    }
    const auto left = static_cast<std::size_t>(i);
    const auto right = static_cast<std::size_t>(j);
    if (left >= journal.size() || right >= journal.size()) {
      return false;
    }
    std::cout << (journal[left] == journal[right] ? "equal" : "not equal")
              << '\n';
  } else {
    return false;
  }
  return true;
}

bool FindRoom(std::istringstream& input,
              const std::vector<Pair<std::string, int>>& rooms) {
  std::string name;
  if (!(input >> name) || ExtraArguments(input)) {
    return false;
  }
  const auto* pair = FindFirst(rooms, name);
  if (pair == nullptr) {
    return false;
  }
  std::cout << *pair << '\n';
  return true;
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit") {
      if (!ExtraArguments(input)) {
        break;
      }
      std::cout << "error\n";
      continue;
    }

    bool ok = false;
    std::string journal;
    if (input >> journal) {
      if (journal == "room") {
        if (command == "find") {
          ok = FindRoom(input, rooms);
        } else {
          ok = RunCommand(command, input, rooms);
        }
      } else if (journal == "course") {
        ok = RunCommand(command, input, courses);
      }
    }
    if (!ok) {
      std::cout << "error\n";
    }
  }
  return 0;
}
