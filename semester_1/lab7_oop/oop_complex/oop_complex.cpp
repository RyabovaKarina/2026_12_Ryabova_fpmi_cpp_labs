#include "oop_complex.h"
#include <cmath>

Complex::Complex()
    : real_(0), imag_(0)
{}

Complex::Complex(double real)
    : real_(real), imag_(0)
{}

Complex::Complex(double real, double imag)
    : real_(real), imag_(imag)
{}

Complex::Complex(const Complex& other)
    : real_(other.real_), imag_(other.imag_)
{}

Complex& Complex::operator=(const Complex& other) {
    real_ = other.real_;
    imag_ = other.imag_;
    return *this;
}

double Complex::Real() const { 
    return real_;
}

double Complex::Imag() const { 
    return imag_;
}

double Complex::Abs() const { 
    return std::sqrt(real_ * real_ + imag_ * imag_); 
}

void Complex::Real(double real) { 
    real_ = real; 
}

void Complex::Imag(double imag) { 
    imag_ = imag; 
}

Complex Complex::operator+() const { 
    return *this;
}

Complex Complex::operator-() const { 
    return Complex(-real_, -imag_); 
}

bool Complex::operator==(const Complex& other) const {
    return real_ == other.real_ && imag_ == other.imag_;
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(real_ + other.real_, imag_ + other.imag_);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(real_ - other.real_, imag_ - other.imag_);
}

Complex Complex::operator*(const Complex& other) const {
    return Complex(real_ * other.real_ - imag_ * other.imag_,
                   real_ * other.imag_ + imag_ * other.real_);
}

Complex Complex::operator/(const Complex& other) const {
    double denom = other.real_ * other.real_ + other.imag_ * other.imag_;
    return Complex((real_ * other.real_ + imag_ * other.imag_) / denom,
                   (imag_ * other.real_ - real_ * other.imag_) / denom);
}

Complex Complex::operator+(double scalar) const { 
    return Complex(real_ + scalar, imag_);
}

Complex Complex::operator-(double scalar) const { 
    return Complex(real_ - scalar, imag_); 
}

Complex Complex::operator*(double scalar) const { 
    return Complex(real_ * scalar, imag_ * scalar); 
}

Complex Complex::operator/(double scalar) const { 
    return Complex(real_ / scalar, imag_ / scalar); 
}

Complex& Complex::operator+=(const Complex& other) {
    real_ += other.real_;
    imag_ += other.imag_;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    real_ -= other.real_; 
    imag_ -= other.imag_;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    double new_real = real_ * other.real_ - imag_ * other.imag_;
    double new_imag = real_ * other.imag_ + imag_ * other.real_;
    real_ = new_real; imag_ = new_imag; 
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double denom = other.real_ * other.real_ + other.imag_ * other.imag_;
    double new_real = (real_ * other.real_ + imag_ * other.imag_) / denom;
    double new_imag = (imag_ * other.real_ - real_ * other.imag_) / denom;
    real_ = new_real; 
    imag_ = new_imag; 
    return *this;
}

Complex& Complex::operator+=(double scalar) {
    real_ += scalar; 
    return *this;
}

Complex& Complex::operator-=(double scalar) {
    real_ -= scalar; 
    return *this;
}

Complex& Complex::operator*=(double scalar) {
    real_ *= scalar; 
    imag_ *= scalar; 
    return *this;
}

Complex& Complex::operator/=(double scalar) {
    real_ /= scalar; 
    imag_ /= scalar; 
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Complex& c) {
    const double re = c.real_;
    const double im = c.imag_;

    if (im == 0) {
        return os << re;
    }

    if (re != 0) {
        os << re;
        if (im > 0) os << "+";
    }

    if (im == -1) {
        os << "-";
    } else if (im != 1) {
        os << im;
    }

    return os << "i";
}

std::istream& operator>>(std::istream& is, Complex& c) {
    is >> c.real_ >> c.imag_;
    return is;
}

Complex operator+(double scalar, const Complex& c) { 
    return c + scalar; 
}

Complex operator-(double scalar, const Complex& c) {
     return Complex(scalar - c.Real(), -c.Imag());
}

Complex operator*(double scalar, const Complex& c) { 
    return c * scalar;
}

Complex operator/(double scalar, const Complex& c) { 
    return Complex(scalar, 0) / c; 
}