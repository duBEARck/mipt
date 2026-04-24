#include <iostream>
#include <string>

struct Foo {
    void say() const { std::cout << "Foo says: " << msg << "\n"; }
protected:
    Foo(const std::string& msg) : msg(msg) { }
private:
    const std::string& msg;
};

class Foo_help : public Foo {
    public:
    Foo_help(const std::string& msg) : Foo(msg) {}
};

Foo_help get_foo (const std::string& msg){
    return Foo_help(msg);
}
