// PrinterGuard моделирует захват общего принтера.
// Дополнение printPages(count) печатает указанное число страниц за один захват.
// В аварийном сценарии released выводится перед error, а free показывает,
// что деструктор сбросил флаг занятости принтера.

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
public:
  PrinterGuard(const std::string& name) : name_(name) {
    if (busy_) {
      throw std::runtime_error("printer is busy");
    }
    busy_ = true;
    std::cout << "acquired " << name_ << '\n';
  }

  ~PrinterGuard() {
    busy_ = false;
    std::cout << "released " << name_ << '\n';
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (busy_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  void printPages(int count) const {
    if (count <= 0) {
      throw std::invalid_argument("page count must be positive");
    }
    std::cout << "printing " << count << " pages on " << name_ << '\n';
  }

  static bool isBusy() {
    return busy_;
  }

private:
  std::string name_;
  static bool busy_;
};

bool PrinterGuard::busy_ = false;

void PrintStatus() {
  if (PrinterGuard::isBusy()) {
    std::cout << "busy\n";
  } else {
    std::cout << "free\n";
  }
}

int main() {
  const std::string name = "lab-printer";
  {
    PrinterGuard printer(name);
    printer.use();
  }
  PrintStatus();

  try {
    PrinterGuard printer(name);
    throw std::runtime_error("simulated failure");
  } catch (const std::runtime_error& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  PrintStatus();

  {
    PrinterGuard printer(name);
    printer.printPages(3);
  }
  return 0;
}
