#include <iostream>
#include "matrix_smart.hpp"

std::ostream& operator<<(std::ostream& stream,
                     const matrix& matrix) {
    for (std::size_t i=0; i<matrix.filas(); i++) {
        for (std::size_t j=0; j<matrix.columnas(); j++) {
            stream << matrix(i,j) << ",";
        }
        stream << "\b \n";
    }
    return stream;
 }
