#pragma once

#include <cmath>
#include <iostream>

class Complex {
public:
    Complex();                                 
    Complex(double real);                     
    Complex(double real, double imag);         
    Complex(const Complex& other);             

    Complex& operator=(const Complex& other);

    double Real() const;
    double Imag() const;
    double Abs() const;
    void Real(double real);   
    void Imag(double imag);

    Complex operator+() const;
    Complex operator-() const;

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex operator+(double scalar) const;
    Complex operator-(double scalar) const;
    Complex operator*(double scalar) const;
    Complex operator/(double scalar) const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    Complex& operator+=(double scalar);
    Complex& operator-=(double scalar);
    Complex& operator*=(double scalar);
    Complex& operator/=(double scalar);

    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
    friend std::istream& operator>>(std::istream& is, Complex& c);

private:
    double real_;
    double imag_;
};

Complex operator+(double scalar, const Complex& c);
Complex operator-(double scalar, const Complex& c);
Complex operator*(double scalar, const Complex& c);
Complex operator/(double scalar, const Complex& c);