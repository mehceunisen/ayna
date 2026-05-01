#include <iostream>
#include <string_view>

struct Message {
  std::string name;
  int id;
};

template <typename T, typename MemberType>
class FieldDescriptor {
public:
  std::string_view name;
  MemberType T::*mem_ptr;
};

template <typename T>
class Reflect {};

template<> class Reflect<Message> {
public:
  Reflect<Message>() {
    m_name_ptr = &Message::name;
    m_id_ptr = &Message::id;
  }
  void print_name_id(const Message& m) {
    std::cout << m.*m_name_ptr << " = " << m.*m_id_ptr << "\n";
  }
private:
  std::string Message::*m_name_ptr;
  int Message::*m_id_ptr;
  
  static constexpr auto fields = std::make_tuple(
     FieldDescriptor<Message, std::string>{"name", &Message::name},
     FieldDescriptor<Message, int>{"id", &Message::id}
  ); 
};

int main() {
  Message m = {"first message", 0};
  Reflect<Message> refl;
  refl.print_name_id(m);
}

