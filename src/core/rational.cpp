#include "core/rational.hpp"

Rational::Rational(long long n, long long d) : num(n), den(d) {
    Reduce();
}

void Rational::Reduce() {
    long long gcd = std::gcd(std::abs(num), den);
    num /= gcd;
    den /= gcd;    
}

Rational Rational::operator+(const Rational& other) const {
    Rational new_q(0, 0);
    new_q.num = num*other.den + other.num*den;
    new_q.den = den*other.den;
    new_q.Reduce();
    return new_q;
}

Rational Rational::operator-(const Rational& other) const {
    return Rational(num, den) + Rational(-other.num, other.den);
}

Rational Rational::operator*(const Rational& other) const {
    Rational new_q(num, den);
    new_q.num *= other.num;
    new_q.den *= other.den;
    new_q.Reduce();
    return new_q;
}

Rational Rational::operator/(const Rational& other) const {
    return Rational(num, den) * Rational(other.den, other.num);
}

bool Rational::operator==(const Rational& other) const {
    Rational a(num, den);
    a.Reduce();
    Rational b(other.num, other.den);
    b.Reduce();
    return (a.num == b.num && a.den == b.den);
}

bool Rational::operator!=(const Rational& other) const {
    return !((*this) == other);
}

int Rational::Sign() const {
    if(num > 0) {
        return 1;
    } else if(num < 0) {
        return -1;
    } else {
        return 0;
    }
}

bool Rational::IsOne() const {
    Rational a(num, den);
    a.Reduce();
    if(a.num == 1 && a.den == 1) {
        return true;
    } else {
        return false;
    }
}

std::string Rational::ToString() const {
    std::string num_str = std::to_string(num);
    std::string den_str = std::to_string(den);
    if(den != 1) { 
        return num_str + "/" + den_str;
    } else {
        return num_str;
    }
}