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
  SmartFloat &operator=(double value) {
    _value = value;
    return *this;
  }
  ~SmartFloat() {}
  SmartFloat &operator++() {
    // prefix
    _value+=1;
    return *this;
  }
  SmartFloat operator++(int) {
    SmartFloat nu(*this);
    _value+=1;
    reutrn nu;
  }
  void print() { std::cout << _value << std::endl; }
};

int main() {
  SmartFloat f1(42), f2;
  f1.print();
  f2.print();
  f2 = 420;
  f2.print();
  std::cout
  return 0;
}
