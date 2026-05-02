#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string_view>
#include <type_traits>
#include "nlohmann_json.hpp"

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

struct Record{
  int id;
  std::string_view name;
  double value;
};

template <typename T, typename MemberType>
struct FieldDescriptor {
  std::string_view name;
  MemberType T::*field_pointer;
};

template <typename T, typename MemberType>
FieldDescriptor(std::string_view, MemberType T::*) -> FieldDescriptor<T, MemberType>;

template <typename T>
struct Reflect {};

REFLECT(Record, id, name, value);

template <typename T>
T decode_json(const nlohmann::json& j) {
  T result;
  std::apply([&](const auto&...args) {
    ((result.*(args.field_pointer) = j[args.name].template get<std::decay_t<decltype(result.*(args.field_pointer))>>()), ...);
  }, Reflect<T>::fields);
  return result;
}

template <typename T>
nlohmann::basic_json<> encode_json(const T& obj) {
 nlohmann::basic_json<> j;

 std::apply([&] (const auto&... args) {
    ((j[args.name] = obj.*(args.field_pointer)), ...);
 }, Reflect<T>::fields);
 return j;
}

template <typename T>
void print_fields(const T& obj) {
  std::apply([&] (const auto&... args){
      ((std::cout << args.name << " = " << obj.*(args.field_pointer) << "\n"), ...);
      }, Reflect<T>::fields);
}

int main() {
  using namespace nlohmann;

  std::ifstream file("read.json");
  std::stringstream sstream;
  sstream << file.rdbuf();
  std::string whole_file = sstream.str();

  basic_json<> j = json::parse(whole_file);

  Record x = decode_json<Record>(j);
  print_fields(x);
  basic_json j2 = encode_json(x);
  std::cout << j2["id"].get<int>() << "\n";
  std::cout << j2["name"].get<std::string>() << "\n";
  std::cout << j2["value"].get<double>() << "\n";
}
