#ifndef PTR_MATRIX_HPP
#define PTR_MATRIX_HPP

#include <iostream>
#include <algorithm>
#include <cstddef>

class matrix {
public:
    // constructor por defecto
    matrix() : filas_{0}, columnas_{0}, buffer_{nullptr} {}

    // constructor con parametros
    matrix(std::size_t filas, std::size_t columnas) :
        filas_{filas},
        columnas_{columnas},
        buffer_{new double[filas * columnas]{}} {}

    // destructor
    ~matrix() { delete[] buffer_; }

    // constructor de copia
    matrix(const matrix& otra) :
        filas_{otra.filas_},
        columnas_{otra.columnas_},
        buffer_{nullptr}
    {
        if (otra.buffer_) {
            buffer_ = new double[filas_ * columnas_];
            std::copy(otra.buffer_, otra.buffer_ + filas_ * columnas_, buffer_);
        }
    }

    // operador de asignacion por copia
    matrix& operator=(const matrix& otra) {
        if (this != &otra) {
            delete[] buffer_;
            filas_ = otra.filas_;
            columnas_ = otra.columnas_;
            if (otra.buffer_) {
                buffer_ = new double[filas_ * columnas_];
                std::copy(otra.buffer_, otra.buffer_ + filas_ * columnas_, buffer_);
            } else {
                buffer_ = nullptr;
            }
        }
        return *this;
    }

    // constructor de movimiento
    matrix(matrix&& otra) noexcept :
        filas_{otra.filas_},
        columnas_{otra.columnas_},
        buffer_{otra.buffer_}
    {
        otra.filas_ = 0;
        otra.columnas_ = 0;
        otra.buffer_ = nullptr;
    }

    // operador de asignacion por movimiento
    matrix& operator=(matrix&& otra) noexcept {
        if (this != &otra) {
            delete[] buffer_;
            filas_ = otra.filas_;
            columnas_ = otra.columnas_;
            buffer_ = otra.buffer_;
            otra.filas_ = 0;
            otra.columnas_ = 0;
            otra.buffer_ = nullptr;
        }
        return *this;
    }

    // operador suma
    matrix operator+(const matrix& otra) const {
        matrix resultado(filas_, columnas_);
        for (std::size_t i = 0; i < filas_ * columnas_; i++) {
            resultado.buffer_[i] = buffer_[i] + otra.buffer_[i];
        }
        return resultado;
    }

    // operador multiplicacion
    matrix operator*(const matrix& otra) const {
        matrix resultado(filas_, otra.columnas_);
        for (std::size_t i = 0; i < filas_; i++) {
            for (std::size_t j = 0; j < otra.columnas_; j++) {
                double suma = 0.0;
                for (std::size_t k = 0; k < columnas_; k++) {
                    suma += buffer_[i * columnas_ + k] * otra.buffer_[k * otra.columnas_ + j];
                }
                resultado.buffer_[i * otra.columnas_ + j] = suma;
            }
        }
        return resultado;
    }

    double& operator()(std::size_t i, std::size_t j) const { return buffer_[i * columnas_ + j]; }
    std::size_t filas() const { return filas_; }
    std::size_t columnas() const { return columnas_; }

private:
    std::size_t filas_ = 0;
    std::size_t columnas_ = 0;
    double* buffer_ = nullptr;
};

std::ostream& operator<<(std::ostream& stream, const matrix& matrix);

#endif//PTR_MATRIX_HPP
