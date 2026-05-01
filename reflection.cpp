#include <iostream>
#include <string_view>

#define MAKE_FIELD(Type, field) FieldDescriptor{#field, &Type::field}

#define CONCAT_(a, b) a##b
#define CONCAT(a, b) CONCAT_(a, b)

#define COUNT_ARGS_IMPL(_1, _2, _3, _4, _5, N, ...) N
#define COUNT_ARGS(...) COUNT_ARGS_IMPL(__VA_ARGS__, 5, 4, 3, 2, 1)


#define FOR_EACH_1(F, Type, x) F(Type, x)
#define FOR_EACH_2(F, Type, x, ...) F(Type, x), FOR_EACH_1(F, Type, __VA_ARGS__)
#define FOR_EACH_3(F, Type, x, ...) F(Type, x), FOR_EACH_2(F, Type, __VA_ARGS__)
#define FOR_EACH_4(F, Type, x, ...) F(Type, x), FOR_EACH_3(F, Type, __VA_ARGS__)
#define FOR_EACH_5(F, Type, x, ...) F(Type, x), FOR_EACH_4(F, Type, __VA_ARGS__)

#define FOR_EACH(F, Type, ...) \
  CONCAT(FOR_EACH_, COUNT_ARGS(__VA_ARGS__))(F, Type, __VA_ARGS__)

#define REFLECT(Type, ...)                          \
  template <> struct Reflect<Type> {                \
    static constexpr auto fields = std::make_tuple( \
        FOR_EACH(MAKE_FIELD, Type, __VA_ARGS__));   \
  };                                                \

struct Message {
  std::string name;
  int id;
};

template <typename T, typename MemberType> 
struct FieldDescriptor {
  std::string_view name;
  MemberType T::*field_pointer;
};

template <typename T, typename MemberType>
FieldDescriptor(std::string_view, MemberType T::*) -> FieldDescriptor<T, MemberType>;

template <typename T>
struct Reflect{};

REFLECT(Message, name, id);

template <typename T> 
void print_fields(const T& obj) {
  std::apply([&] (auto const&... args) {
    ((std::cout << args.name << "=" << obj.*(args.field_pointer) << "\n"), ...);
  }, Reflect<T>::fields);
}

int main() {
  Message m{"first field", 1};
  print_fields(m);
}
