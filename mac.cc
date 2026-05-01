#include <iostream>
#include <cstdio>

#define HELLO 42
#define DOUBLE(x, y) (x + y)
#define STRINGIFY(x) #x
#define ECHO(...) __VA_ARGS__

#define FOR_EACH_1(F, Type, x) F(Type, x)
#define FOR_EACH_2(F, Type, x, ...) F(Type, x), FOR_EACH_1(F, Type, __VA_ARGS__)
#define FOR_EACH_3(F, Type, x, ...) F(Type, x), FOR_EACH_2(F, Type, __VA_ARGS__)

#define WELP(F, value) F(value)
#define WELP_2(F, value, ...) F(value), WELP(F, __VA_ARGS__)

int main() {
  std::cout << HELLO << "\n";
  std::cout << DOUBLE(10, 20) << "\n";
  int will_this_work = 10;
  std::cout << STRINGIFY(will_this_work) << "\n";
  std::string whaat(STRINGIFY(hello));
  std::string how(STRINGIFY(im in utter shock that this works));
  std::cout << whaat << "\n" << how << "\n";
  WELP_2(printf, "Hello ", "World\n");
}
