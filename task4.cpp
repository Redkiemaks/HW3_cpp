// Команда filter_priority k оставляет заявки с приоритетом не ниже k.
// Пример: filter_priority 5 оставит заявки с приоритетом 5 и выше.

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

struct IsCourse {
  int course;

  bool operator()(const Request &request) const {
    return request.course == course;
  }
};

void Filter(std::vector<Request> &requests,
            const std::function<bool(const Request &)> &keep) {
  const auto new_end = std::remove_if(
      requests.begin(), requests.end(),
      [&keep](const Request &request) { return !keep(request); });
  requests.erase(new_end, requests.end());
}

void SortPriority(std::vector<Request> &requests) {
  std::stable_sort(requests.begin(), requests.end(),
                   [](const Request &a, const Request &b) {
                     return a.priority > b.priority;
                   });
}

void Print(const std::vector<Request> &requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  const char *separator = "";
  for (const Request &request : requests) {
    std::cout << separator << request.id << ':' << request.course << ':'
              << request.priority;
    separator = " ";
  }
  std::cout << '\n';
}

bool ExtraArguments(std::istringstream &input) {
  std::string extra;
  return !(input >> extra).fail();
}

bool RunCommand(const std::string &command, std::istringstream &input,
                std::vector<Request> &requests) {
  if (command == "add") {
    Request request;
    if (!(input >> request.id >> request.course >> request.priority) ||
        ExtraArguments(input)) {
      return false;
    }
    requests.push_back(request);
  } else if (command == "print") {
    if (ExtraArguments(input)) {
      return false;
    }
    Print(requests);
  } else if (command == "filter_course") {
    int course;
    if (!(input >> course) || ExtraArguments(input)) {
      return false;
    }
    Filter(requests, IsCourse{course});
  } else if (command == "sort_priority") {
    if (ExtraArguments(input)) {
      return false;
    }
    SortPriority(requests);
  } else if (command == "filter_priority") {
    int minimum;
    if (!(input >> minimum) || ExtraArguments(input)) {
      return false;
    }
    Filter(requests, [minimum](const Request &request) {
      return request.priority >= minimum;
    });
  } else {
    return false;
  }
  return true;
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit" && !ExtraArguments(input)) {
      break;
    }
    if (!RunCommand(command, input, requests)) {
      std::cout << "error\n";
    }
  }
  return 0;
}
