#include "distributed_sort.h"

#include <cstddef>
#include <cstdint>

namespace distributed_sort {

namespace {

// Maximo de una secuencia no vacia; apoyo de bucket, counting y radix.
// Pasos: 1) iniciar con arr[0]; 2) recorrer desde el indice 1 y conservar
// el mayor; 3) devolverlo.
int maximum(const Sequence& arr) {
    int max_val = arr[0];
    for (std::size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    return max_val;
}

// Indice floor(value * bucket_count / (max_value + 1)), entre 0 y n - 1.
// Pasos: 1) formar el divisor en uintmax_t; 2) descomponer bucket_count en
// cociente y resto; 3) acumular esos pares segun los bits de value y normalizar
// los restos sin desbordar ni formar el producto completo; 4) devolver indice.
std::size_t bucket_index(int value, std::size_t bucket_count, int max_value) {
    std::uintmax_t divisor = static_cast<std::uintmax_t>(max_value) + 1;
    std::uintmax_t quotient = static_cast<std::uintmax_t>(bucket_count) / divisor;
    std::uintmax_t remainder = static_cast<std::uintmax_t>(bucket_count) % divisor;
    std::uintmax_t index = 0;
    std::uintmax_t fraction = 0;
    std::uintmax_t multiplier = static_cast<std::uintmax_t>(value);

    while (multiplier > 0) {
        if (multiplier % 2 != 0) {
            index += quotient;
            if (fraction >= divisor - remainder) {
                fraction -= divisor - remainder;
                ++index;
            } else {
                fraction += remainder;
            }
        }
        multiplier /= 2;
        if (multiplier > 0) {
            quotient *= 2;
            if (remainder >= divisor - remainder) {
                remainder -= divisor - remainder;
                ++quotient;
            } else {
                remainder += remainder;
            }
        }
    }
    return static_cast<std::size_t>(index);
}

// Insercion estable en una cubeta, sin ordenar mediante biblioteca.
// Pasos: 1) guardar cada valor desde el indice 1; 2) desplazar los mayores
// a la derecha mientras j > 0; 3) insertar el valor en el hueco resultante.
void insertion_sort(Sequence& bucket) {
    for (std::size_t i = 1; i < bucket.size(); ++i) {
        int key = bucket[i];
        std::size_t j = i;
        while (j > 0 && bucket[j - 1] > key) {
            bucket[j] = bucket[j - 1];
            --j;
        }
        bucket[j] = key;
    }
}

} // namespace

// Ordena en n cubetas por rango, con insercion propia; O(n^2) en el peor caso.
// Pasos: 1) nullptr devuelve nullptr; 2) n <= 1 devuelve arr; 3) hallar el
// maximo y crear n cubetas; 4) distribuir cada valor con bucket_index;
// 5) ordenar cada cubeta y copiar sus valores a arr; 6) devolver arr.
// Los vectores auxiliares gestionan su propia memoria.
Sequence* bucket_sort(Sequence* arr) {
    if (arr == nullptr) {
        return nullptr;
    }
    std::size_t n = arr->size();
    if (n <= 1) {
        return arr;
    }
    int max_value = maximum(*arr);
    std::vector<Sequence> buckets(n);
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t index = bucket_index((*arr)[i], n, max_value);
        buckets[index].push_back((*arr)[i]);
    }
    std::size_t pos = 0;
    for (auto& bucket : buckets) {
        insertion_sort(bucket);
        for (auto value : bucket) {
            (*arr)[pos++] = value;
        }
    }
    return arr;
}

// Insercion con brechas por mitades, en el sitio; O(n^2) en el peor caso.
// Pasos: 1) nullptr devuelve nullptr; 2) n <= 1 devuelve arr; 3) gap := n / 2;
// 4) para cada indice desde gap, guardar el valor y desplazar los mayores
// separados por gap, sin restar cuando j < gap; insertar el valor;
// 5) dividir gap entre 2 hasta cero; 6) devolver arr.
Sequence* shell_sort(Sequence* arr) {
    if (arr == nullptr) {
        return nullptr;
    }
    std::size_t n = arr->size();
    if (n <= 1) {
        return arr;
    }
    for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < n; ++i) {
            int temp = (*arr)[i];
            std::size_t j = i;
            while (j >= gap && (*arr)[j - gap] > temp) {
                (*arr)[j] = (*arr)[j - gap];
                j -= gap;
            }
            (*arr)[j] = temp;
        }
    }
    return arr;
}

// Conteo acumulado y colocacion estable; O(n + k), con k = maximo + 1.
// Pasos: 1) nullptr devuelve nullptr; 2) n <= 1 devuelve arr; 3) hallar el
// maximo, crear k conteos a cero y una salida de n elementos; 4) contar y
// acumular las frecuencias; 5) recorrer arr de derecha a izquierda,
// decrementar el conteo del valor y colocarlo en esa posicion de la salida;
// 6) copiar la salida en arr y devolver arr.
// El tamano se calcula en size_t y los contadores representan posiciones.
Sequence* counting_sort(Sequence* arr) {
    if (arr == nullptr) {
        return nullptr;
    }
    std::size_t n = arr->size();
    if (n <= 1) {
        return arr;
    }
    int max_value = maximum(*arr);
    std::vector<std::size_t> counts(static_cast<std::size_t>(max_value) + 1, 0);
    Sequence output(n);
    for (std::size_t i = 0; i < n; ++i) {
        ++counts[static_cast<std::size_t>((*arr)[i])];
    }
    for (std::size_t i = 1; i < counts.size(); ++i) {
        counts[i] += counts[i - 1];
    }
    for (std::size_t i = n; i-- > 0;) {
        output[--counts[static_cast<std::size_t>((*arr)[i])]] = (*arr)[i];
    }
    for (std::size_t i = 0; i < n; ++i) {
        (*arr)[i] = output[i];
    }
    return arr;
}

namespace {

// Pasada estable por el digito decimal (value / exp) % 10, con exp > 0.
// Pasos: 1) contar en diez posiciones; 2) acumular los conteos; 3) recorrer
// arr de derecha a izquierda y colocar cada valor segun su conteo
// decrementado; 4) copiar la salida en arr.
void counting_sort_by_digit(Sequence& arr, int exp) {
    std::vector<std::size_t> counts(10, 0);
    for (std::size_t i = 0; i < arr.size(); ++i) {
        ++counts[static_cast<std::size_t>((arr[i] / exp) % 10)];
    }
    for (std::size_t i = 1; i < counts.size(); ++i) {
        counts[i] += counts[i - 1];
    }
    Sequence output(arr.size());
    for (std::size_t i = arr.size(); i-- > 0;) {
        output[--counts[static_cast<std::size_t>((arr[i] / exp) % 10)]] = arr[i];
    }
    for (std::size_t i = 0; i < arr.size(); ++i) {
        arr[i] = output[i];
    }
}

} // namespace

// Pasadas estables LSD en base 10; O(n + d(n + 10)) con d pasadas.
// Pasos: 1) nullptr devuelve nullptr; 2) n <= 1 devuelve arr; 3) hallar el
// maximo y comenzar con exp = 1; 4) mientras maximo / exp > 0, ordenar por
// el digito actual; 5) si exp > maximo / 10 terminar, o multiplicar exp por
// 10; 6) devolver arr. Con maximo cero no se realizan pasadas.
Sequence* radix_sort(Sequence* arr) {
    if (arr == nullptr) {
        return nullptr;
    }
    std::size_t n = arr->size();
    if (n <= 1) {
        return arr;
    }
    int max_value = maximum(*arr);
    int exp = 1;
    while (max_value / exp > 0) {
        counting_sort_by_digit(*arr, exp);
        if (exp > max_value / 10) {
            break;
        }
        exp *= 10;
    }
    return arr;
}

} // namespace distributed_sort
