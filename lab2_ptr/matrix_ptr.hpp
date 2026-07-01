#ifndef PTR_MATRIX_HPP
#define PTR_MATRIX_HPP

#include <iostream>
#include <algorithm>
#include <cstddef>

class matrix {
public:
    matrix() : filas_{0}, columnas_{0}, capacidad_{0}, buffer_{nullptr} {}

    matrix(std::size_t filas, std::size_t columnas) :
        filas_{filas},
        columnas_{columnas},
        capacidad_{filas * columnas},
        buffer_{new double[filas * columnas]{}} {}

    ~matrix() { delete[] buffer_; }

    matrix(const matrix& otra) :
        filas_{otra.filas_},
        columnas_{otra.columnas_},
        capacidad_{otra.capacidad_},
        buffer_{nullptr}
    {
        if (otra.buffer_) {
            buffer_ = new double[capacidad_];
            std::copy(otra.buffer_, otra.buffer_ + filas_ * columnas_, buffer_);
        }
    }

    matrix& operator=(const matrix& otra) {
        if (this != &otra) {
            delete[] buffer_;
            filas_ = otra.filas_;
            columnas_ = otra.columnas_;
            capacidad_ = otra.capacidad_;
            if (otra.buffer_) {
                buffer_ = new double[capacidad_];
                std::copy(otra.buffer_, otra.buffer_ + filas_ * columnas_, buffer_);
            } else {
                buffer_ = nullptr;
            }
        }
        return *this;
    }

    matrix(matrix&& otra) noexcept :
        filas_{otra.filas_},
        columnas_{otra.columnas_},
        capacidad_{otra.capacidad_},
        buffer_{otra.buffer_}
    {
        otra.filas_ = 0;
        otra.columnas_ = 0;
        otra.capacidad_ = 0;
        otra.buffer_ = nullptr;
    }

    matrix& operator=(matrix&& otra) noexcept {
        if (this != &otra) {
            delete[] buffer_;
            filas_ = otra.filas_;
            columnas_ = otra.columnas_;
            capacidad_ = otra.capacidad_;
            buffer_ = otra.buffer_;
            otra.filas_ = 0;
            otra.columnas_ = 0;
            otra.capacidad_ = 0;
            otra.buffer_ = nullptr;
        }
        return *this;
    }

    // TAREA 1: reservar
    void reservar(std::size_t n, std::size_t m) {
        std::size_t nueva_capacidad = n * m;
        if (nueva_capacidad <= capacidad_) return;

        double* nuevo_buffer = new double[nueva_capacidad]{};
        if (buffer_) {
            for (std::size_t i = 0; i < filas_; i++) {
                for (std::size_t j = 0; j < columnas_; j++) {
                    nuevo_buffer[i * m + j] = buffer_[i * columnas_ + j];
                }
            }
        }
        delete[] buffer_;
        buffer_ = nuevo_buffer;
        capacidad_ = nueva_capacidad;
    }

    // TAREA 2: redimensionar
    void redimensionar(std::size_t n, std::size_t m) {
        if (n * m > capacidad_) {
            reservar(n, m);
        } else {
            double* nuevo_buffer = new double[capacidad_]{};
            for (std::size_t i = 0; i < std::min(filas_, n); i++) {
                for (std::size_t j = 0; j < std::min(columnas_, m); j++) {
                    nuevo_buffer[i * m + j] = buffer_[i * columnas_ + j];
                }
            }
            delete[] buffer_;
            buffer_ = nuevo_buffer;
        }
        filas_ = n;
        columnas_ = m;
    }

    matrix operator+(const matrix& otra) const {
        matrix resultado(filas_, columnas_);
        for (std::size_t i = 0; i < filas_ * columnas_; i++) {
            resultado.buffer_[i] = buffer_[i] + otra.buffer_[i];
        }
        return resultado;
    }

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
    std::size_t capacidad_ = 0;
    double* buffer_ = nullptr;
};

std::ostream& operator<<(std::ostream& stream, const matrix& matrix);

#endif//PTR_MATRIX_HPP
