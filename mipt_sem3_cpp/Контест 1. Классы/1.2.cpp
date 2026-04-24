//В этой задаче требуется реализовать класс рациональных дробей Rational.
//У класса должно быть реализовано следующее

//Конструкторы:
//конструктор от двух int, значения по умолчанию 0 для числителя и 1 для знаменателя
//конструктор копирования

//Операторы:
//копирующий оператор присваивания
//Сложения += и + с целыми числами и другими дробями
//Вычитания -= и - с целыми числами и другими дробями
//Умножения *= и * с целыми числами и другими дробями
//Деления /= и / с целыми числами и другими дробями
//Унарные операторы + и - с целыми числами и другими дробями
//Сравнения >, >=, ==, != и операторы меньше и меньше-равно с целыми числами и другими дробями
//Определить оператор явного приведения Rational к типу double
//Определить функцию toDouble приводящую дробь в десятичный формат



#include <iostream>
#include <stdexcept>
#include <cassert>
#include <cmath>
#include <algorithm>

// Используем алгоритм Евклида вместо простого перебора
int gcd(int a, int b) {
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

class Rational final {
public:
    Rational() : Rational(0, 1) {}
    Rational(int numerator) : m_numerator(numerator), m_denominator(1) {}
    
    Rational(int numerator, int denominator) : m_numerator(numerator), m_denominator(denominator) {
        if (denominator == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        simplify();
    }
    
    Rational(const Rational& other) = default;

    void simplify() {
        if (m_numerator == 0) {
            m_denominator = 1;
            return;
        }
        
        int divisor = gcd(m_numerator, m_denominator);
        m_numerator /= divisor;
        m_denominator /= divisor;
        
        // Убедимся, что знаменатель всегда положительный
        if (m_denominator < 0) {
            m_numerator = -m_numerator;
            m_denominator = -m_denominator;
        }
    }
    
    Rational& operator+=(const Rational& other) {
        m_numerator = m_numerator * other.m_denominator + other.m_numerator * m_denominator;
        m_denominator *= other.m_denominator;
        simplify();
        return *this;
    }
    
    Rational& operator-=(const Rational& other) {
        m_numerator = m_numerator * other.m_denominator - other.m_numerator * m_denominator;
        m_denominator *= other.m_denominator;
        simplify();
        return *this;
    }
    
    Rational& operator*=(const Rational& other) {
        m_numerator *= other.m_numerator;
        m_denominator *= other.m_denominator;
        simplify();
        return *this;
    }
    
    Rational& operator/=(const Rational& other) {
        if (other.m_numerator == 0) {
            throw std::domain_error("Division by zero");
        }
        m_numerator *= other.m_denominator;
        m_denominator *= other.m_numerator;
        simplify();
        return *this;
    }

    Rational operator-() const {
        return Rational(-m_numerator, m_denominator);
    }
    
    Rational operator+() const {
        return *this;
    }
    
    Rational& operator++() {
        *this += Rational(1);
        return *this;
    }
    
    Rational& operator--() {
        *this -= Rational(1);
        return *this;
    }

    explicit operator double() const {
        return static_cast<double>(m_numerator) / m_denominator;
    }

    double toDouble() const {
        return static_cast<double>(m_numerator) / m_denominator;
    }

    int get_numerator() const { return m_numerator; }
    int get_denominator() const { return m_denominator; }

private:
    friend bool operator<(const Rational& lhs, const Rational& rhs) {
        return lhs.m_numerator * rhs.m_denominator < rhs.m_numerator * lhs.m_denominator;
    }
    
    friend bool operator==(const Rational& lhs, const Rational& rhs) {
        return lhs.m_numerator * rhs.m_denominator == rhs.m_numerator * lhs.m_denominator;
    }

    int m_numerator;
    int m_denominator;
};

Rational operator+(const Rational& lhs, const Rational& rhs) {
    Rational result = lhs;
    result += rhs;
    return result;
}

Rational operator-(const Rational& lhs, const Rational& rhs) {
    Rational result = lhs;
    result -= rhs;
    return result;
}

Rational operator*(const Rational& lhs, const Rational& rhs) {
    Rational result = lhs;
    result *= rhs;
    return result;
}

Rational operator/(const Rational& lhs, const Rational& rhs) {
    Rational result = lhs;
    result /= rhs;
    return result;
}

bool operator>(const Rational& lhs, const Rational& rhs) {
    return rhs < lhs;
}

bool operator!=(const Rational& lhs, const Rational& rhs) {
    return !(lhs == rhs);
}

bool operator>=(const Rational& lhs, const Rational& rhs) {
    return !(lhs < rhs);
}

bool operator<=(const Rational& lhs, const Rational& rhs) {
    return !(rhs < lhs);
}

void test_rational() {
    std::cout << "Testing Rational class..." << std::endl;
    
    // Тестирование конструкторов
    std::cout << "Testing constructors..." << std::endl;
    Rational r1;
    assert(r1.get_numerator() == 0 && r1.get_denominator() == 1);
    std::cout << "Default constructor: OK" << std::endl;
    
    Rational r2(5);
    assert(r2.get_numerator() == 5 && r2.get_denominator() == 1);
    std::cout << "Constructor with one parameter: OK" << std::endl;
    
    Rational r3(2, 3);
    assert(r3.get_numerator() == 2 && r3.get_denominator() == 3);
    std::cout << "Constructor with two parameters: OK" << std::endl;
    
    Rational r4(4, -6);
    assert(r4.get_numerator() == -2 && r4.get_denominator() == 3);
    std::cout << "Simplification with negative denominator: OK" << std::endl;
    
    Rational r5(-2, -3);
    assert(r5.get_numerator() == 2 && r5.get_denominator() == 3);
    std::cout << "Simplification with double negative: OK" << std::endl;
    
    // Тестирование копирования
    std::cout << "Testing copy operations..." << std::endl;
    Rational original(3, 5);
    Rational copy = original;
    assert(copy.get_numerator() == 3 && copy.get_denominator() == 5);
    std::cout << "Copy constructor: OK" << std::endl;
    
    // Тестирование арифметических операций
    std::cout << "Testing arithmetic operations..." << std::endl;
    Rational a(1, 2);
    Rational b(1, 3);
    
    Rational sum = a + b;
    assert(sum.get_numerator() == 5 && sum.get_denominator() == 6);
    std::cout << "Addition: OK" << std::endl;
    
    Rational diff = a - b;
    assert(diff.get_numerator() == 1 && diff.get_denominator() == 6);
    std::cout << "Subtraction: OK" << std::endl;
    
    Rational prod = a * b;
    assert(prod.get_numerator() == 1 && prod.get_denominator() == 6);
    std::cout << "Multiplication: OK" << std::endl;
    
    Rational quot = a / b;
    assert(quot.get_numerator() == 3 && quot.get_denominator() == 2);
    std::cout << "Division: OK" << std::endl;
    
    // Тестирование операций с целыми числами
    std::cout << "Testing operations with integers..." << std::endl;
    Rational c = a + Rational(1);
    assert(c.get_numerator() == 3 && c.get_denominator() == 2);
    std::cout << "Addition with integer: OK" << std::endl;
    
    c = Rational(1) + a;
    assert(c.get_numerator() == 3 && c.get_denominator() == 2);
    std::cout << "Integer + Rational: OK" << std::endl;
    
    // Тестирование составных присваиваний
    std::cout << "Testing compound assignments..." << std::endl;
    Rational e(1, 2);
    e += Rational(1, 3);
    assert(e.get_numerator() == 5 && e.get_denominator() == 6);
    std::cout << "+= operator: OK" << std::endl;
    
    e = Rational(1, 2);
    e -= Rational(1, 3);
    assert(e.get_numerator() == 1 && e.get_denominator() == 6);
    std::cout << "-= operator: OK" << std::endl;
    
    e = Rational(1, 2);
    e *= Rational(2, 3);
    assert(e.get_numerator() == 1 && e.get_denominator() == 3);
    std::cout << "*= operator: OK" << std::endl;
    
    e = Rational(1, 2);
    e /= Rational(2, 3);
    assert(e.get_numerator() == 3 && e.get_denominator() == 4);
    std::cout << "/= operator: OK" << std::endl;
    
    // Тестирование сравнений
    std::cout << "Testing comparisons..." << std::endl;
    assert(Rational(1, 2) == Rational(2, 4));
    std::cout << "== operator: OK" << std::endl;
    
    assert(Rational(1, 2) != Rational(1, 3));
    std::cout << "!= operator: OK" << std::endl;
    
    assert(Rational(1, 2) > Rational(1, 3));
    std::cout << "> operator: OK" << std::endl;
    
    assert(Rational(1, 3) < Rational(1, 2));
    std::cout << "< operator: OK" << std::endl;
    
    assert(Rational(1, 2) >= Rational(1, 3));
    assert(Rational(1, 2) >= Rational(2, 4));
    std::cout << ">= operator: OK" << std::endl;
    
    assert(Rational(1, 3) <= Rational(1, 2));
    assert(Rational(2, 4) <= Rational(1, 2));
    std::cout << "<= operator: OK" << std::endl;
    
    // Тестирование приведения к double
    std::cout << "Testing double conversion..." << std::endl;
    assert(std::abs(Rational(1, 2).toDouble() - 0.5) < 1e-10);
    std::cout << "toDouble(): OK" << std::endl;
    
    assert(std::abs(static_cast<double>(Rational(3, 4)) - 0.75) < 1e-10);
    std::cout << "explicit operator double(): OK" << std::endl;
    
    // Тестирование унарных операторов
    std::cout << "Testing unary operators..." << std::endl;
    Rational d(3, 4);
    Rational neg = -d;
    assert(neg.get_numerator() == -3 && neg.get_denominator() == 4);
    std::cout << "Unary minus: OK" << std::endl;
    
    Rational pos = +d;
    assert(pos.get_numerator() == 3 && pos.get_denominator() == 4);
    std::cout << "Unary plus: OK" << std::endl;
    
    // Тестирование инкремента и декремента
    std::cout << "Testing increment/decrement..." << std::endl;
    Rational inc(3, 4);
    ++inc;
    assert(inc.get_numerator() == 7 && inc.get_denominator() == 4);
    std::cout << "Prefix increment: OK" << std::endl;
    
    Rational dec(5, 4);
    --dec;
    assert(dec.get_numerator() == 1 && dec.get_denominator() == 4);
    std::cout << "Prefix decrement: OK" << std::endl;
    
    // Тестирование особых случаев
    std::cout << "Testing special cases..." << std::endl;
    Rational zero(0, 5);
    assert(zero.get_numerator() == 0 && zero.get_denominator() == 1);
    std::cout << "Zero numerator: OK" << std::endl;
    
    std::cout << "All tests passed!" << std::endl;
}

int main() {
    try {
        test_rational();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}