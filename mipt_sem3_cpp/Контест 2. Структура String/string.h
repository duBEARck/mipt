#include <cstddef>

struct String
{
    String(const char *str = "");
    String(size_t n, char c);
    ~String();

    void append(String &other);
    String(const String &other);
    String &operator=(const String &other);
    
    std::size_t m_size;
    char *m_str;
};