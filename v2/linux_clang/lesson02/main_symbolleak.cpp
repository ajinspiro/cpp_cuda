#include <iostream>
#include <string>

int mylib_internal(int, int);
int main(int argc, char **argv, char **envp) {
  std::cout
      << "Warning - no input validation. Program will break on invalid input. "
         "Expecting 2 valid positive integers as command line args."
      << std::endl;
  int num1 = std::stoi(argv[1]);
  int num2 = std::stoi(argv[2]);
  int num3 = mylib_internal(num1, num2);
  std::cout << "The sum is " << num3 << std::endl;
  return 0;
}
