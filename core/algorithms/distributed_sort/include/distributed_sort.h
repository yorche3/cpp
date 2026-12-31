#ifndef DISTRIBUTED_SORT_H
#define DISTRIBUTED_SORT_H

#include <vector>

namespace distributed_sort {

using Sequence = std::vector<int>;

// El llamador conserva la propiedad del vector de enteros no negativos.
// Cada operacion ordena el vector recibido y devuelve el mismo puntero;
// nullptr indica entrada ausente y es distinto de un vector vacio.
// Las reservas auxiliares de std::vector pueden lanzar excepciones; en
// radix_sort, una pasada anterior puede haber modificado ya la entrada.

// n cubetas por rango e insercion propia; O(n^2) en el peor caso y O(n)
// de espacio auxiliar, bajo las hipotesis habituales de acceso y reserva.
Sequence* bucket_sort(Sequence* arr);

// Insercion con brechas reducidas a la mitad; O(n^2) en el peor caso y
// O(1) de espacio auxiliar.
Sequence* shell_sort(Sequence* arr);

// Conteo acumulado y colocacion estable; O(n + k) de tiempo y espacio,
// con k = maximo + 1.
Sequence* counting_sort(Sequence* arr);

// Pasadas decimales LSD estables; O(n + d(n + 10)) de tiempo y O(n + 10)
// de espacio auxiliar, con d pasadas.
Sequence* radix_sort(Sequence* arr);

} // namespace distributed_sort

#endif // DISTRIBUTED_SORT_H
