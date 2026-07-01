# C++ Matrix Library

Implementación progresiva de una clase matrix en C++ como parte del curso de Programación de Altas Prestaciones (Máster FINTECH, UC3M).

## Estructura

- **lab1_ptr/** — Clase matrix con punteros primitivos (copy/move semantics, operator+, operator*)
- **lab1_smart/** — Clase matrix con std::unique_ptr
- **lab2_ptr/** — Gestión de memoria dinámica (reservar, redimensionar) con punteros primitivos
- **lab2_smart/** — Gestión de memoria dinámica con std::unique_ptr
- **lab3/** — Programación genérica (template matrix<T>, función map)
- **lab4/** — Programación concurrente (par_map con std::thread, par_reduce con std::async)

## Compilación

```bash
g++ -std=c++17 test.cpp matrix_ptr.cpp -o test
```

Para lab3 y lab4 (header-only templates):
```bash
g++ -std=c++17 test.cpp -o test
```

Lab4 requiere soporte de threading:
```bash
g++ -std=c++17 -pthread test.cpp -o test
```
