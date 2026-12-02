// Копирующее присваивание: copy-and-swap через временную копию.
// Перемещающее присваивание: move-and-swap через временный объект.
// Команда move a a сохраняет текст: второй обмен возвращает буфер в a.

#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Draft {
public:
  Draft() = default;

  ~Draft() {
    delete[] data_;
  }

  Draft(const Draft& other) {
    if (other.size_ != 0) {
      reserve(other.size_);
      std::memcpy(data_, other.data_, other.size_);
      size_ = other.size_;
    }
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  Draft(Draft&& other) {
    swap(other);
  }

  Draft& operator=(Draft&& other) {
    Draft moved(std::move(other));
    swap(moved);
    return *this;
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }

    const std::size_t max_size = static_cast<std::size_t>(
        std::numeric_limits<std::streamsize>::max());
    if (text.size() > max_size - size_) {
      throw std::length_error("draft is too large");
    }
    const std::size_t required = size_ + text.size();
    if (required > capacity_) {
      std::size_t new_capacity = required;
      if (capacity_ <= max_size / 2 && capacity_ * 2 > required) {
        new_capacity = capacity_ * 2;
      }
      reserve(new_capacity);
    }
    std::memcpy(data_ + size_, text.data(), text.size());
    size_ = required;
  }

  void clear() {
    size_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    return out.write(draft.data_, static_cast<std::streamsize>(draft.size_));
  }

private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;

  void swap(Draft& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void reserve(std::size_t capacity) {
    char* new_data = new char[capacity];
    if (size_ != 0) {
      std::memcpy(new_data, data_, size_);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = capacity;
  }
};

bool ExtraArguments(std::istringstream& input) {
  std::string extra;
  return !(input >> extra).fail();
}

bool RunCommand(const std::string& command, std::istringstream& input,
                std::map<std::string, Draft>& drafts) {
  std::string name;
  if (!(input >> name)) {
    return false;
  }

  if (command == "new") {
    if (ExtraArguments(input)) {
      return false;
    }
    drafts[name].clear();
    return true;
  }

  const auto dst = drafts.find(name);
  if (dst == drafts.end()) {
    return false;
  }

  if (command == "show") {
    if (ExtraArguments(input)) {
      return false;
    }
    std::cout << dst->second << '\n';
    return true;
  }

  std::string argument;
  if (!(input >> argument) || ExtraArguments(input)) {
    return false;
  }
  if (command == "append") {
    dst->second.append(argument);
    return true;
  }
  if (command != "copy" && command != "move") {
    return false;
  }

  const auto src = drafts.find(argument);
  if (src == drafts.end()) {
    return false;
  }
  if (command == "copy") {
    dst->second = src->second;
  } else {
    dst->second = std::move(src->second);
  }
  return true;
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit" && !ExtraArguments(input)) {
      break;
    }
    if (!RunCommand(command, input, drafts)) {
      std::cout << "error\n";
    }
  }
  return 0;
}
