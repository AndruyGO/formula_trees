#ifndef RATIONAL_HPP
#define RATIONAL_HPP

#include <string>
#include <numeric>

class Rational {
public:
    long long num;
    long long den;

    Rational(long long n = 0, long long d = 1);
    
    Rational operator+(const Rational& other) const;
    Rational operator-(const Rational& other) const;
    Rational operator*(const Rational& other) const;
    Rational operator/(const Rational& other) const;
    Rational operator-() const;
    
    bool operator==(const Rational& other) const;
    bool operator!=(const Rational& other) const;
    
    int Sign() const;
    bool IsOne() const;
    void Reduce();
    std::string ToString() const;
};

#endif