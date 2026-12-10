#ifndef TASKS_H
#define TASKS_H

#include <iosfwd>
#include <string>

int runTask1(std::istream& in, std::ostream& out);
int runTask2Batch(std::istream& in, std::ostream& out);
int runSetFileCommand(const std::string& filename, const std::string& query,
                      std::ostream& out, std::ostream& err);
int runTask3(std::istream& in, std::ostream& out);
int runTask4(std::istream& in, std::ostream& out);
int runTask5(std::istream& in, std::ostream& out);
int runTask61(std::ostream& out);
int runTask62(std::istream& in, std::ostream& out);
int runTask7(std::istream& in, std::ostream& out);

#endif
