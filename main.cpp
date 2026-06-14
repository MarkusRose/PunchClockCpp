#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <chrono>
#include <list>

struct WorkItem {
  std::string command;
  std::string message;
  std::time_t start_time;
  std::time_t end_time;
};

void printWorkItem(WorkItem wi) {
  std::cout << "Command: " << wi.command << std::endl;
  std::cout << "Message: " << wi.message << std::endl;
  std::cout << "Start: " << wi.start_time << std::endl;
  std::cout << "End: " << wi.end_time << std::endl;
}

void _timeAndDateConsiderations() {
  const char* DATETIME_FORMAT = "%d.%m.%YT%H:%M:%S%z";
  const std::chrono::time_point t = std::chrono::system_clock::now();
  const std::chrono::time_point newT = t + std::chrono::hours(24);
  const time_t tmtime = std::chrono::system_clock::to_time_t(t); 
  const time_t tmtimeNew = std::chrono::system_clock::to_time_t(newT); 
  const std::tm* tm = std::localtime(&tmtime);
  std::cout << std::put_time(tm, DATETIME_FORMAT) << std::endl;
  std::localtime(&tmtimeNew);
  std::cout << std::put_time(tm, DATETIME_FORMAT) << std::endl;
  return;
}

void _fileReadingAndWriting() {
  const auto FILE_OUTPUT = "Hello, file! How are you today?";
  const auto FILE_NAME = "example.txt";

  std::ofstream myOutputFile(FILE_NAME);
  if (myOutputFile.is_open()) {
    std::cout << "Writing to file" << std::endl;
    myOutputFile << FILE_OUTPUT;
    myOutputFile << "\n";
    myOutputFile.close();
  } else {
    std::cerr << "Error: Unable to open file {FILE_NAME}.\n";
  }

  myOutputFile.open(FILE_NAME, std::ios::app);
  if (myOutputFile.is_open()) {
    std::cout << "Writing to file" << std::endl;
    myOutputFile << FILE_OUTPUT;
    myOutputFile << "\n";
    myOutputFile.close();
  } else {
    std::cerr << "Error: Unable to open file {FILE_NAME}.\n";
  }


  std::ifstream myInputFile(FILE_NAME);
  std::string mystream;
  if (myInputFile.is_open()) {
    std::cout << "Reading from file" << std::endl;
    std::string line;
    while (std::getline(myInputFile, line)) {
      std::cout << line << std::endl;
    }
    myInputFile.close();
  } else {
    std::cerr << "Error: Unable to open file {FILE_NAME}.\n";
  }

  return;
}

std::string ltrim(std::string s) {
  uint start = 0;
  while (start < s.length() && std::isspace(s[start])) {
    ++start;
  }
  return s.substr(start, s.length());
}

std::string rtrim(std::string s) {
  uint start = s.length();
  while (start >= 0 && std::isspace(s[start])) {
    --start;
  }
  return s.substr(0, start);
}

std::string trim(std::string& s) {
  return ltrim(rtrim(s));
}

std::pair<std::string, std::string> process_input() {
  std::string in;
  std::string command;
  std::string message;

  std::cout << "> ";
  std::getline(std::cin, in);
  std::stringstream s(in);
  if (s >> command) {
    std::getline(s, message);
  } else {
    command = "";
    message = "";
  }

  return {command, message};
}

void user_input_loop() {
  std::list<WorkItem> work_items = {};

  std::string command;
  std::string message;

  std::chrono::time_point start_time = std::chrono::system_clock::now();

  while (command != "q") {
    const std::pair input_values = process_input();
    command = trim(std::get<0>(input_values));
    message = trim(std::get<1>(input_values));
    std::cout << "Command: " << trim(command) << std::endl;
    std::cout << "Message: " << trim(message) << std::endl;
    std::chrono::time_point current_time = std::chrono::system_clock::now();
    work_items.back().end_time = std::chrono::system_clock::to_time_t(current_time);
    WorkItem saveWorkItem;
    saveWorkItem.command = command;
    saveWorkItem.message = message;
    saveWorkItem.start_time = std::chrono::system_clock::to_time_t(current_time);
    saveWorkItem.end_time = 0;
    work_items.push_back(saveWorkItem);
  }

  for (WorkItem wi : work_items) {
    printWorkItem(wi);
  }
  return;
}

int main() {
  const char* HELP_AND_WELCOME_MESSAGE = R"(
  Welcome to Punch Clock
  ----------------------

  Usage: Type a command and an optional message to log your work day.
  Commands:
  - q: quit
  - n: new work item
  - c: continue work
  - p: pause
  )";

  std::cout << HELP_AND_WELCOME_MESSAGE << std::endl;
  user_input_loop();
}
