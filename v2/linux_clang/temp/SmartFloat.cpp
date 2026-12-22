#include <algorithm>
#include <iostream>
#include <vector>

class SmartFloat {
  double _value;

public:
  SmartFloat(double value) : _value(value) {}
  SmartFloat() : _value(0) {}
  SmartFloat(const SmartFloat &other) { _value = other._value; }
  SmartFloat &operator=(const SmartFloat &other) {
    if (this != &other) {
      _value = other._value;
    }
    return *this;
  }
  void print() { std::cout << _value << std::endl; }
};

int main(){
  SmartFloat f1(42), f2;
  f1.print();
  f2.print();
  f2 = f1;
  f2.print();
  return 0;
}
