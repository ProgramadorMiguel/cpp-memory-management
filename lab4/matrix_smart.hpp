#ifndef SMART_MATRIX_HPP
#define SMART_MATRIX_HPP

#include <iostream>
#include <memory>
#include <algorithm>
#include <cstddef>
#include <thread>
#include <vector>
#include <future>

template <typename T>
class matrix {
public:
    matrix() : filas_{0}, columnas_{0}, buffer_{nullptr} {}

    matrix(std::size_t filas, std::size_t columnas) :
        filas_{filas},
        columnas_{columnas},
        buffer_{std::make_unique<T[]>(filas * columnas)} {}

    matrix(const matrix& otra) :
        filas_{otra.filas_},
        columnas_{otra.columnas_},
        buffer_{nullptr}
    {
        if (otra.buffer_) {
            buffer_ = std::make_unique<T[]>(filas_ * columnas_);
            std::copy(otra.buffer_.get(), otra.buffer_.get() + filas_ * columnas_, buffer_.get());
        }
    }

    matrix& operator=(const matrix& otra) {
        if (this != &otra) {
            filas_ = otra.filas_;
            columnas_ = otra.columnas_;
            if (otra.buffer_) {
                buffer_ = std::make_unique<T[]>(filas_ * columnas_);
                std::copy(otra.buffer_.get(), otra.buffer_.get() + filas_ * columnas_, buffer_.get());
            } else {
                buffer_ = nullptr;
            }
        }
        return *this;
    }

    matrix(matrix&& otra) noexcept :
        filas_{otra.filas_},
        columnas_{otra.columnas_},
        buffer_{std::move(otra.buffer_)}
    {
        otra.filas_ = 0;
        otra.columnas_ = 0;
    }

    matrix& operator=(matrix&& otra) noexcept {
        if (this != &otra) {
            filas_ = otra.filas_;
            columnas_ = otra.columnas_;
            buffer_ = std::move(otra.buffer_);
            otra.filas_ = 0;
            otra.columnas_ = 0;
        }
        return *this;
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
                T suma = T{};
                for (std::size_t k = 0; k < columnas_; k++) {
                    suma += buffer_[i * columnas_ + k] * otra.buffer_[k * otra.columnas_ + j];
                }
                resultado.buffer_[i * otra.columnas_ + j] = suma;
            }
        }
        return resultado;
    }

    // map secuencial (del lab 3)
    template <typename F>
    matrix map(F func) const {
        matrix resultado(filas_, columnas_);
        for (std::size_t i = 0; i < filas_ * columnas_; i++) {
            resultado.buffer_[i] = func(buffer_[i]);
        }
        return resultado;
    }

    // TAREA 1: par_map - map paralelo con hilos
    template <typename F>
    matrix par_map(F func, int num_cores) const {
        matrix result(filas_, columnas_);
        int filas_por_thread = filas_ / (num_cores - 1);

        std::vector<std::thread> threads;

        for (int core = 0; core < (num_cores - 1); core++) {
            threads.emplace_back([&, core]() {
                for (int i = 0; i < filas_por_thread; i++) {
                    for (std::size_t j = 0; j < columnas_; j++) {
                        int fila = (core * filas_por_thread) + i;
                        result(fila, j) = func((*this)(fila, j));
                    }
                }
            });
        }

        // El hilo principal hace el remanente
        for (std::size_t i = (num_cores - 1) * filas_por_thread; i < filas_; i++) {
            for (std::size_t j = 0; j < columnas_; j++) {
                result(i, j) = func((*this)(i, j));
            }
        }

        for (auto& t : threads) {
            t.join();
        }

        return result;
    }

    // TAREA 2: par_reduce - reduce paralelo con hilos
    template <typename F>
    T par_reduce(F func, T valor_inicial, int num_cores) const {
        int filas_por_thread = filas_ / (num_cores - 1);

        std::vector<std::future<T>> futures;

        for (int core = 0; core < (num_cores - 1); core++) {
            futures.push_back(std::async(std::launch::async, [&, core]() {
                T acumulado_parcial = valor_inicial;
                for (int i = 0; i < filas_por_thread; i++) {
                    for (std::size_t j = 0; j < columnas_; j++) {
                        int fila = (core * filas_por_thread) + i;
                        acumulado_parcial = func((*this)(fila, j), acumulado_parcial);
                    }
                }
                return acumulado_parcial;
            }));
        }

        // El hilo principal hace el remanente
        T acumulado = valor_inicial;
        for (std::size_t i = (num_cores - 1) * filas_por_thread; i < filas_; i++) {
            for (std::size_t j = 0; j < columnas_; j++) {
                acumulado = func((*this)(i, j), acumulado);
            }
        }

        // Combinar resultados
        for (auto& f : futures) {
            acumulado = func(f.get(), acumulado);
        }

        return acumulado;
    }

    T& operator()(std::size_t i, std::size_t j) const { return buffer_[i * columnas_ + j]; }
    std::size_t filas() const { return filas_; }
    std::size_t columnas() const { return columnas_; }

private:
    std::size_t filas_ = 0;
    std::size_t columnas_ = 0;
    std::unique_ptr<T[]> buffer_;
};

template <typename T>
std::ostream& operator<<(std::ostream& stream, const matrix<T>& mat) {
    for (std::size_t i = 0; i < mat.filas(); i++) {
        for (std::size_t j = 0; j < mat.columnas(); j++) {
            stream << mat(i,j) << ",";
        }
        stream << "\b \n";
    }
    return stream;
}

#endif//SMART_MATRIX_HPP
