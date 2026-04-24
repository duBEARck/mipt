#include <iostream>
#include <cstdint>

struct Cls {
    Cls(char c, double d, std::int32_t i)
        : m_c(c)
        , m_d(d)
        , m_i(i)
    {}
private:
    char m_c;
    double m_d;
    std::int32_t m_i;
};


struct ClsPublic {
public:
    char m_c;
    double m_d;
    std::int32_t m_i;
};

char& get_c(Cls& cls) {
    return reinterpret_cast<ClsPublic&>(cls).m_c;
}

double& get_d(Cls& cls) {
    return reinterpret_cast<ClsPublic&>(cls).m_d;
}

int& get_i(Cls& cls) {
    return reinterpret_cast<ClsPublic&>(cls).m_i;
}
