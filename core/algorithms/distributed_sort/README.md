# Distributed Sort — C++

Implementación de la especificación [09 — Distributed Sort](../../../../docs/core/algorithms/09_Distributed_Sort.md) en **C++**, con **Bazel** (Bazelisk, versión fijada en `.bazelversion`) y **Google Test** para las pruebas. Implementa `counting_sort`, `radix_sort`, `bucket_sort` y `shell_sort` sobre `std::vector<int>` con enteros no negativos, con bucles propios y sin ordenación de biblioteca.

Implementation of the [09 — Distributed Sort](../../../../docs/core/algorithms/09_Distributed_Sort.md) specification in **C++**, using **Bazel** (Bazelisk, version pinned in `.bazelversion`) and **Google Test** for testing. It implements `counting_sort`, `radix_sort`, `bucket_sort`, and `shell_sort` over `std::vector<int>` with non-negative integers, using own loops and no library sort.

**Estado / Status:** planificado para C++, no homologado todavía en el roadmap. Este README documenta la verificación del módulo; el registro en el roadmap lo hace `glot close`.
**Status / Estado:** planned for C++, not yet homologated in the roadmap. This README documents the module's verification; roadmap registration is done by `glot close`.

---

## 📂 Archivos y estructura / Files & Structure

| Archivo / Directory | Propósito / Purpose |
|---|---|
| `include/distributed_sort.h` | Cabecera pública: alias `Sequence` y las cuatro declaraciones en el espacio de nombres `distributed_sort`. / Public header: `Sequence` alias and the four declarations in namespace `distributed_sort`. |
| `src/distributed_sort.cpp` | Implementación de las cuatro operaciones y de sus helpers en un espacio anónimo. / Implementation of the four operations and their helpers in an anonymous namespace. |
| `tests/distributed_sort_test.cpp` | Pruebas Google Test: un `TEST` por algoritmo, con los casos comunes y los específicos. / Google Test suite: one `TEST` per algorithm, with common and specific cases. |
| `BUILD` | Targets `distributed_sort_lib` (biblioteca) y `distributed_sort_tests` (prueba). / Bazel targets `distributed_sort_lib` (library) and `distributed_sort_tests` (test). |
| `MODULE.bazel` | Manifiesto Bzlmod con `googletest` 1.15.2 (`repo_name = com_google_googletest`). / Bzlmod manifest with `googletest` 1.15.2. |
| `WORKSPACE` | Raíz del espacio de trabajo (compatibilidad). / Workspace root (compatibility). |
| `.bazelversion` | Versión fija de Bazel: `7.1.1`. / Pinned Bazel version: `7.1.1`. |
| `.gitignore` | Artefactos de Bazel (`/bazel-*`), `MODULE.bazel.lock`, bases de datos de compilación y caché. / Bazel artifacts, `MODULE.bazel.lock`, compilation databases and cache. |

**Estructura de directorios / Directory structure:**

```text
distributed_sort/
├── BUILD                      # Targets de Bazel / Bazel targets
├── MODULE.bazel               # Dependencias Bzlmod / Bzlmod dependencies
├── WORKSPACE                  # Raíz del espacio de trabajo / Workspace root
├── .bazelversion              # Versión de Bazel / Bazel version
├── .gitignore                 # Artefactos ignorados / Ignored artifacts
├── include/
│   └── distributed_sort.h     # API pública / Public API
├── src/
│   └── distributed_sort.cpp   # Implementación / Implementation
└── tests/
    └── distributed_sort_test.cpp  # Pruebas Google Test / Google Test suite
```

**ES:** El layout se desvía de la «Ubicación esperada» de la especificación (`test/` y `run_tests`); la desviación se justifica en _Adaptaciones idiomáticas_.
**EN:** The layout deviates from the specification's "Expected Location" (`test/` and `run_tests`); the deviation is justified in _Idiomatic adaptations_.

## 🛠️ Enfoque y construcción / Approach & Build

**ES:** El proyecto se creó a mano siguiendo el patrón Bazel de las bases homologadas del mismo lenguaje (`data_structures_basics` y `numbers`), sin andamiaje externo. Cabecera e implementación se separan con `strip_include_prefix = "include"`, de modo que la prueba incluye la cabecera con `../include/distributed_sort.h`.

**EN:** The project was created by hand following the Bazel pattern of the same-language homologated bases (`data_structures_basics` and `numbers`), with no external scaffolding. Header and implementation are split with `strip_include_prefix = "include"`; the test includes the header as `../include/distributed_sort.h`.

## 📄 Configuración clave / Key Configuration

**ES:**
- `BUILD`: `cc_library` con `srcs = ["src/distributed_sort.cpp"]`, `hdrs = ["include/distributed_sort.h"]` y visibilidad pública; `cc_test` con `size = "small"` y dependencia de `@com_google_googletest//:gtest_main`.
- `MODULE.bazel`: `module(name = "cpp_distributed_sort", version = "1.0")` y `bazel_dep(name = "googletest", version = "1.15.2", repo_name = "com_google_googletest")`.
- No se fija `-std` en `BUILD`: la compilación usa el valor por defecto de Bazel en esta toolchain, que en la salida real aparece como `-std=c++14`.

**EN:**
- `BUILD`: a `cc_library` with `srcs = ["src/distributed_sort.cpp"]`, `hdrs = ["include/distributed_sort.h"]` and public visibility; a `cc_test` with `size = "small"` and a dependency on `@com_google_googletest//:gtest_main`.
- `MODULE.bazel`: `module(name = "cpp_distributed_sort", version = "1.0")` and `bazel_dep(name = "googletest", version = "1.15.2", repo_name = "com_google_googletest")`.
- `-std` is not set in `BUILD`: compilation uses Bazel's default for this toolchain, which appears as `-std=c++14` in the real build log.

## 🚀 Compilación y ejecución / Build & Run

```bash
bazelisk build //...
bazelisk test //...
```

**ES:** En el entorno de verificación el sandbox de Bazel no podía montar su directorio temporal; por eso se ejecutó con `--spawn_strategy=local` (mismo código, mismas acciones, sin aislamiento de procesos):

**EN:** In the verification environment Bazel's sandbox could not mount its temporary directory; the runs therefore used `--spawn_strategy=local` (same code, same actions, without process isolation):

```bash
bazel test //... --spawn_strategy=local --test_output=all
```

**Salida real / Actual output:**

```text
==================== Test output for //:distributed_sort_tests:
Running main() from gmock_main.cc
[==========] Running 4 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 4 tests from DistributedSortTests
[ RUN      ] DistributedSortTests.countingSort
[       OK ] DistributedSortTests.countingSort (0 ms)
[ RUN      ] DistributedSortTests.radixSort
[       OK ] DistributedSortTests.radixSort (0 ms)
[ RUN      ] DistributedSortTests.shellSort
[       OK ] DistributedSortTests.shellSort (0 ms)
[ RUN      ] DistributedSortTests.bucketSort
[       OK ] DistributedSortTests.bucketSort (0 ms)
[----------] 4 tests from DistributedSortTests (0 ms total)

[----------] Global test environment tear-down
[==========] 4 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 4 tests.
================================================================================
INFO: Found 1 target and 1 test target...
INFO: Elapsed time: 2.632s, Critical Path: 2.48s
INFO: 19 processes: 1 internal, 18 local.
INFO: Build completed successfully, 19 total actions
//:distributed_sort_tests                                                PASSED in 0.0s

Executed 1 out of 1 test: 1 test passes.
```

**ES:** Verificación estática previa: `g++ -std=c++14 -fsyntax-only -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Iinclude src/distributed_sort.cpp` terminó con código 0 y sin diagnósticos. La compilación de Bazel con los mismos warnings (`--copt`) también terminó sin errores. Registro completo de la acta: [`cpp.md`](../../../../docs/evidence/algorithms/distributed_sort/cpp.md).

**EN:** Prior static check: `g++ -std=c++14 -fsyntax-only -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast -Iinclude src/distributed_sort.cpp` exited with code 0 and no diagnostics. The Bazel build with the same warnings (`--copt`) also finished without errors. Sprint evidence record: [`cpp.md`](../../../../docs/evidence/algorithms/distributed_sort/cpp.md).

## 🧠 Algoritmos y operaciones / Algorithms & Operations

| Operación / Operation | Entrada → salida / Input → output | Complejidad / Complexity | Notas / Notes |
|---|---|---|---|
| `distributed_sort::counting_sort` | `Sequence*` → mismo `Sequence*` / same `Sequence*` | Tiempo `Θ(n + k)`, espacio auxiliar `O(n + k)`; `k = max + 1` / Time `Θ(n + k)`, auxiliary space `O(n + k)`; `k = max + 1` | Estable: colocación de derecha a izquierda. Ordena en el sitio copiando la salida auxiliar de vuelta. / Stable: right-to-left placement. Sorts in place by copying the auxiliary output back. |
| `distributed_sort::radix_sort` | `Sequence*` → mismo `Sequence*` / same `Sequence*` | Tiempo `Θ(n + d(n + 10))`, espacio auxiliar `O(n + 10)`; `d` pasadas / Time `Θ(n + d(n + 10))`, auxiliary space `O(n + 10)`; `d` passes | LSD decimal; cada pasada es un conteo estable por dígito. Con máximo `0` no hay pasadas. / Decimal LSD; each pass is a stable digit count. With maximum `0` there are no passes. |
| `distributed_sort::bucket_sort` | `Sequence*` → mismo `Sequence*` / same `Sequence*` | Peor caso `O(n²)`, espacio auxiliar `O(n)` / Worst case `O(n²)`, auxiliary space `O(n)` | `n` cubetas por rango, inserción propia por cubeta, reescritura de `arr`. El caso lineal esperado requiere distribución adecuada; no se mide aquí. / `n` range buckets, own insertion sort per bucket, rewrite of `arr`. Linear expected cost requires suitable distribution; not measured here. |
| `distributed_sort::shell_sort` | `Sequence*` → mismo `Sequence*` / same `Sequence*` | Peor caso `O(n²)`, `O(1)` auxiliar / Worst case `O(n²)`, `O(1)` auxiliary | Brechas `n/2, n/4, …, 1`, en el sitio. No es estable. / Gaps `n/2, n/4, …, 1`, in place. Not stable. |

**Entrada, mutabilidad y propiedad / Input, mutability and ownership:** el llamador conserva el `std::vector<int>` y las cuatro funciones lo ordenan **en el sitio**, devolviendo el mismo puntero. Las únicas copias son los buffers auxiliares de cada algoritmo (salida de conteo, cubetas, salida por dígito), que son `std::vector` y se liberan al salir de su ámbito.
**Input, mutability and ownership:** the caller keeps the `std::vector<int>` and all four functions sort it **in place**, returning the same pointer. The only copies are each algorithm's auxiliary buffers (count output, buckets, digit output), which are `std::vector` and are released when their scope ends.

### Counting Sort

**ES:** **Idea:** si los valores son enteros pequeños, contar cuántas veces aparece cada clave y convertir esos conteos en posiciones finales. **Pasos:** (1) contar; (2) acumular, de modo que `counts[v]` sea el final exclusivo del grupo de `v`; (3) recorrer la entrada de derecha a izquierda, colocando cada valor en `--counts[v]` y (4) copiar la salida. **Invariante:** al procesar un elemento, `counts[v]` es la primera posición libre del grupo de `v` que no ha sido ocupada aún. **Terminación:** cada bucle recorre un rango finito con índice creciente o decreciente. **Coste:** cada elemento se visita una vez y la tabla tiene `k` entradas, de ahí `Θ(n + k)`. **Ejemplo:** para `[3, 1, 3, 0]`, `k = 4`, los conteos son `[1, 1, 0, 2]` y los acumulados `[1, 2, 2, 4]`. Recorriendo de derecha a izquierda: `0 → 0`, `3 → 3`, `1 → 1`, `3 → 2`. Resultado: `[0, 1, 3, 3]`; los dos `3` ocupan posiciones distintas sin cambiar su orden relativo.

**EN:** **Idea:** if the values are small integers, count how often each key appears and turn those counts into final positions. **Steps:** (1) count; (2) prefix-sum, so `counts[v]` is the exclusive end of `v`'s group; (3) scan the input right to left, placing each value at `--counts[v]`; (4) copy the output back. **Invariant:** when an element is processed, `counts[v]` is the first still-free position of `v`'s group. **Termination:** each loop covers a finite range with a monotone index. **Cost:** each element is visited once and the table has `k` entries, hence `Θ(n + k)`. **Example:** for `[3, 1, 3, 0]`, `k = 4`, counts are `[1, 1, 0, 2]` and prefix sums `[1, 2, 2, 4]`. Scanning right to left: `0 → 0`, `3 → 3`, `1 → 1`, `3 → 2`. Result: `[0, 1, 3, 3]`; the two `3`s occupy distinct positions and keep their relative order.

### Radix Sort (LSD, base 10)

**ES:** **Idea:** ordenar por dígitos, del menos al más significativo, con una pasada estable por dígito. La estabilidad hace que el orden de las pasadas anteriores se conserve dentro de cada grupo del dígito actual. **Pasos:** `exp = 1`; mientras `max / exp > 0`, ordenar por `(x / exp) % 10` y, si `exp > max / 10`, terminar; si no, `exp *= 10`. **Invariante:** tras la pasada con `exp`, la secuencia está ordenada según los dígitos procesados (desde las unidades hasta `exp`). **Terminación:** `exp` crece por factor 10 y el bucle se corta antes de que `exp * 10` pueda superar `max`. **Coste:** `d` pasadas de coste `Θ(n + 10)`, con `d` la cantidad de dígitos del máximo, y `Θ(n)` para hallar el máximo. **Ejemplo:** `[31, 12, 22, 11]`: por unidades, `[31, 11, 12, 22]`; por decenas, `[11, 12, 22, 31]`. Dos pasadas (`d = 2`).

**EN:** **Idea:** sort by digits from least to most significant, using one stable pass per digit. Stability keeps the order from earlier passes inside each group of the current digit. **Steps:** `exp = 1`; while `max / exp > 0`, sort by `(x / exp) % 10`, and if `exp > max / 10` stop; otherwise `exp *= 10`. **Invariant:** after the pass with `exp`, the sequence is ordered by the digits processed so far (units up to `exp`). **Termination:** `exp` grows by a factor of 10 and the loop stops before `exp * 10` can exceed `max`. **Cost:** `d` passes costing `Θ(n + 10)` each, with `d` the number of digits of the maximum, plus `Θ(n)` to find the maximum. **Example:** `[31, 12, 22, 11]`: by units, `[31, 11, 12, 22]`; by tens, `[11, 12, 22, 31]`. Two passes (`d = 2`).

### Bucket Sort

**ES:** **Idea:** repartir los valores en `n` intervalos ordenados (`floor(x · n / (max + 1))`), ordenar cada intervalo y concatenarlos. **Pasos:** (1) máximo; (2) crear `n` cubetas; (3) asignar cada valor; (4) inserción propia en cada cubeta; (5) reescribir `arr` concatenando. **Invariante:** los intervalos están en orden, así que todo valor de una cubeta es menor o igual que los de las cubetas posteriores. **Terminación:** recorridos finitos de `arr`, de las cubetas y de cada cubeta. **Coste:** el peor caso `O(n²)` aparece si todos los valores caen en una misma cubeta en orden inverso (la inserción cuesta `Θ(m²)` en una cubeta de tamaño `m`); con distribución uniforme el coste esperado es lineal, pero no se demuestra aquí. **Ejemplo:** `[3, 1, 2, 0, 1]`, `n = 5`, `max = 3`: índices `[3, 1, 2, 0, 1]`; cubetas `0:[0]`, `1:[1, 1]`, `2:[2]`, `3:[3]`; resultado `[0, 1, 1, 2, 3]`.

**EN:** **Idea:** split the values into `n` ordered intervals (`floor(x · n / (max + 1))`), sort each interval, and concatenate them. **Steps:** (1) maximum; (2) create `n` buckets; (3) assign each value; (4) own insertion sort inside each bucket; (5) rewrite `arr` by concatenation. **Invariant:** the intervals are ordered, so every value in a bucket is less than or equal to those in later buckets. **Termination:** finite traversals of `arr`, of the buckets, and of each bucket. **Cost:** worst case `O(n²)` occurs when all values land in one bucket in reverse order (insertion costs `Θ(m²)` for a bucket of size `m`); with uniform distribution the expected cost is linear, which is not demonstrated here. **Example:** `[3, 1, 2, 0, 1]`, `n = 5`, `max = 3`: indices `[3, 1, 2, 0, 1]`; buckets `0:[0]`, `1:[1, 1]`, `2:[2]`, `3:[3]`; result `[0, 1, 1, 2, 3]`.

### Shell Sort (brechas por mitades / halving gaps)

**ES:** **Idea:** insertar elementos separados por una brecha `gap`, para mover valores pequeños hacia la izquierda antes de la última pasada con `gap = 1`. **Pasos:** `gap = n / 2`; para cada `i ≥ gap`, desplazar los mayores separados por `gap` e insertar el valor; luego `gap /= 2` hasta cero. **Invariante:** tras cada pasada con brecha `g`, cada subsecuencia de índices congruentes módulo `g` está ordenada. **Terminación:** `gap` se divide por 2 hasta `0` y cada desplazamiento reduce `j`. **Coste:** peor caso `O(n²)` para esta secuencia de brechas; `O(1)` auxiliar en el sitio. **Ejemplo:** `[5, 3, 4, 1]`: con `gap = 2` queda `[4, 1, 5, 3]`; con `gap = 1` queda `[1, 3, 4, 5]`.

**EN:** **Idea:** insertion-sort elements separated by a gap `gap`, moving small values left before the final pass with `gap = 1`. **Steps:** `gap = n / 2`; for each `i ≥ gap`, shift larger elements separated by `gap` and insert the value; then `gap /= 2` until zero. **Invariant:** after each pass with gap `g`, every subsequence of indices congruent modulo `g` is sorted. **Termination:** `gap` halves to `0` and every shift decreases `j`. **Cost:** worst case `O(n²)` for this gap sequence; `O(1)` auxiliary, in place. **Example:** `[5, 3, 4, 1]`: with `gap = 2` it becomes `[4, 1, 5, 3]`; with `gap = 1` it becomes `[1, 3, 4, 5]`.

## 🧩 Decisiones de diseño / Design decisions

| Decisión / Decision | Alternativa considerada / Alternative | Razón / Reason |
|---|---|---|
| Ordenar en el sitio y devolver el mismo puntero / In-place sort returning the same pointer | Devolver un `Sequence*` nuevo con la salida / Return a new `Sequence*` holding the output | El contrato permite ambas formas; en el sitio evita un `new` del llamador y mantiene `shell_sort` en `O(1)` auxiliar. / The contract allows both; in place avoids a caller-side allocation and keeps `shell_sort` at `O(1)` auxiliary. |
| `nullptr` como indicador de fallo / `nullptr` as failure indicator | `-1` o `std::optional` / `-1` or `std::optional` | Ausente es un puntero nulo; no hace falta envoltorio ni centinela que choque con el vector vacío. / Absence is a null pointer; no wrapper or sentinel is needed and none collides with an empty vector. |
| Índice de cubeta por bits (`bucket_index`) / Bucket index via bit decomposition | `value * n / (max + 1)` directo / direct product | El producto puede desbordar `int`; la forma por bits calcula el mismo piso sin producto completo. / The direct product can overflow `int`; the bit form computes the same floor without a full product. |
| Un solo binario de prueba con cuatro `TEST` / One test binary with four `TEST`s | Un binario por algoritmo / One binary per algorithm | Los cuatro algoritmos comparten casos comunes y un `run_cases` aísla cada uno; un único target ejecuta todos los grupos. / The four algorithms share common cases and `run_cases` isolates each; one target runs all groups. |
| Helpers en espacio anónimo / Helpers in an anonymous namespace | Exponerlos en la cabecera / Exposing them in the header | La especificación no autoriza superficie de inspección interna; las pruebas usan solo la API pública. / The specification does not authorize internal inspection surface; tests use only the public API. |

## 🔀 Adaptaciones idiomáticas / Idiomatic adaptations

| Especificación / Specification | Adaptación / Adaptation | Justificación / Justification |
|---|---|---|
| Ubicación esperada: `src/` y `test/` con `run_tests.ext` / Expected location: `src/` and `test/` with `run_tests.ext` | `src/`, `include/` y `tests/`; sin `run_tests`, con los targets `cc_test` de Bazel / `src/`, `include/` and `tests/`; no `run_tests`, with Bazel `cc_test` targets | Las bases homologadas de C++ (`data_structures_basics` y `numbers`) usan `tests/` y el runner nativo `bazel test //...`. La separación de `src/` y pruebas se mantiene. / Both homologated C++ bases use `tests/` and the native runner `bazel test //...`. The `src/`/tests separation is kept. |
| Funciones que reciben una secuencia y devuelven una nueva (pseudocódigo con `output`) / Functions that take a sequence and return a new one (pseudocode with `output`) | `Sequence* f(Sequence* arr)` en el sitio, copiando la salida auxiliar de vuelta / In-place `Sequence* f(Sequence* arr)`, copying the auxiliary output back | La especificación admite salida nueva o modificación in-place que conserve el contrato. / The specification accepts a new output or an in-place change that preserves the contract. |
| Entrada nula: «`-1` cuando el tipo lo permite» / Null input: "`-1` when the type permits it" | `nullptr` | El tipo de entrada es un puntero: `-1` no es representable como `Sequence*`; `nullptr` es el indicador de fallo nativo de C++ (`null` en la tabla de lenguajes). / The input type is a pointer: `-1` is not representable as `Sequence*`; `nullptr` is C++'s native failure indicator. |
| Índice `floor(x · n / (max + 1))` / Index `floor(x · n / (max + 1))` | `bucket_index` calcula el mismo piso con aritmética en `uintmax_t` por descomposición binaria de `x`, sin producto `x · n` | La especificación exige evitar desbordamiento. Se comprobó contra la fórmula exacta en 73 749 casos exhaustivos pequeños (`n` de 2 a 40, `max` de 0 a 60) sin discrepancias. / The specification requires avoiding overflow. It was checked against the exact formula on 73,749 small exhaustive cases (`n` 2–40, `max` 0–60) with no mismatches. |
| Pseudocódigo: `insertion_sort`, `maximum`, `counting_sort_by_digit` como helpers propios / Pseudocode: own helpers `insertion_sort`, `maximum`, `counting_sort_by_digit` | Mismos nombres y pasos en el espacio anónimo de `src/` / Same names and steps in the anonymous namespace of `src/` | Helpers propios, sin biblioteca de ordenación; coinciden con la especificación. / Own helpers, no sorting library; they match the specification. |
| `counting_sort` del pseudocódigo: `output[count[x] - 1]` con decremento posterior / Pseudocode `output[count[x] - 1]` with later decrement | `output[--counts[x]]` (decremento previo) / `output[--counts[x]]` (pre-decrement) | Equivalente: la posición resultante es la misma y evita un `- 1` separado. / Equivalent: the resulting position is the same and avoids a separate `- 1`. |

## 🚨 Indicadores de fallo / Failure indicators

| Operación / Operation | Situación de fallo / Failure situation | Indicador / Indicator | Ejemplo / Example |
|---|---|---|---|
| `counting_sort` | Entrada nula / Null input | `nullptr` | `counting_sort(nullptr) == nullptr` |
| `counting_sort` | Vacía o un elemento / Empty or single element | Devuelve la entrada (no nula) / Returns the input (non-null) | `[]` → `[]`; `[5]` → `[5]` |
| `radix_sort` | Entrada nula / Null input | `nullptr` | `radix_sort(nullptr) == nullptr` |
| `radix_sort` | Vacía o un elemento / Empty or single element | Devuelve la entrada (no nula) / Returns the input (non-null) | `[]` → `[]`; `[5]` → `[5]` |
| `bucket_sort` | Entrada nula / Null input | `nullptr` | `bucket_sort(nullptr) == nullptr` |
| `bucket_sort` | Vacía o un elemento / Empty or single element | Devuelve la entrada (no nula) / Returns the input (non-null) | `[]` → `[]`; `[5]` → `[5]` |
| `shell_sort` | Entrada nula / Null input | `nullptr` | `shell_sort(nullptr) == nullptr` |
| `shell_sort` | Vacía o un elemento / Empty or single element | Devuelve la entrada (no nula) / Returns the input (non-null) | `[]` → `[]`; `[5]` → `[5]` |
| Todas / All | Valor negativo / Negative value | No validado: fuera del dominio común / Not validated: outside the common domain | Precondición, no error observado / Precondition, not an observed error |
| Todas / All | Fallo de memoria en un buffer auxiliar / Memory failure in an auxiliary buffer | Excepción `std::bad_alloc` (no es un indicador de fallo) / `std::bad_alloc` exception (not a failure indicator) | Ver _Limitaciones_ / See _Limitations_ |

**ES:** La vacía (`[]`) se distingue de la ausencia porque es un puntero no nulo a un vector vacío. Por eso no hace falta `Option`/`Maybe`.
**EN:** The empty sequence (`[]`) is distinct from absence because it is a non-null pointer to an empty vector. Therefore `Option`/`Maybe` is not needed.

## ✅ Cobertura de pruebas / Test coverage

**ES:** Las cuatro `TEST` (una por algoritmo) ejecutan 28 casos internos mediante `run_cases` y `expect_common_cases`, cada uno con su `SCOPED_TRACE`. Cada caso comparte la entrada solo a través de una copia local (`working_copy`), así que las constantes de entrada no se modifican entre casos. Los casos comunes se ejecutan para los cuatro algoritmos.
**EN:** The four `TEST`s (one per algorithm) run 28 internal cases through `run_cases` and `expect_common_cases`, each with its `SCOPED_TRACE`. Every case mutates only a local copy (`working_copy`), so input constants are not modified between cases. The common cases run for all four algorithms.

| Caso de la especificación / Specification case | Cubierto / Covered | Prueba / Test | Notas / Notes |
|---|:--:|---|---|
| `counting_sort` `[4, 2, 2, 8, 3, 3, 1]` → `[1, 2, 2, 3, 3, 4, 8]` | Sí / Yes | `countingSort` / «counting sort with duplicates» (`tests/distributed_sort_test.cpp:89`) | — |
| `radix_sort` `[170, 45, 75, 90, 802, 24, 2, 66]` | Sí / Yes | `radixSort` / «radix sort classic example» (`:103`) | — |
| `shell_sort` `[12, 34, 54, 2, 3]` | Sí / Yes | `shellSort` / «shell sort five elements» (`:123`) | — |
| `counting_sort` `[0, 0, 1, 0]` → `[0, 0, 0, 1]` | Sí / Yes | `countingSort` / «counting sort with zeros» (`:92`) | — |
| `bucket_sort` `[8, 2, 4, 1]` → `[1, 2, 4, 8]` | Sí / Yes | `bucketSort` / «bucket sort distinct values» (`:137`) | — |
| `bucket_sort` `[5, 5, 5, 5]` | Sí / Yes | `bucketSort` / «bucket sort equal values» (`:140`) | — |
| `bucket_sort` `[2, 1, 0, 16]` → `[0, 1, 2, 16]` | Sí / Yes | `bucketSort` / «bucket sort sparse maximum» (`:143`) | — |
| `bucket_sort`, `radix_sort` `[1000, 0, 10, 1000]` | Sí / Yes | `bucketSort` / «bucket sort shared with radix» (`:146`); `radixSort` / «radix sort shared with bucket» (`:106`) | Caso compartido: un grupo por algoritmo. / Shared case: one group per algorithm. |
| `radix_sort` `[21, 12, 11]` → `[11, 12, 21]` | Sí / Yes | `radixSort` / «radix sort digit order» (`:109`) | — |
| `radix_sort` `[0, 0]` | Sí / Yes | `radixSort` / «radix sort zeros» (`:112`) | — |
| `shell_sort` `[4, 0, 5, 1, 6, 2, 7, 3]` → `[0, …, 7]` | Sí / Yes | `shellSort` / «shell sort halving gaps» (`:126`) | — |
| Vacía `[]` y unitaria `[5]` / Empty `[]` and single `[5]` (todas / all) | Sí / Yes | `expect_common_cases` / «empty sequence» (`:66`), «single-element sequence» (`:72`) | Se ejecuta en cada `TEST` de algoritmo. / Run in each algorithm `TEST`. |
| `[3, 0, 3, 1]` → `[0, 1, 3, 3]` (todas / all) | Sí / Yes | `expect_common_cases` / «duplicates preserved» (`:75`) | — |
| Entrada ausente / Absent input (todas, si es representable / all, if representable) | Sí / Yes | `expect_common_cases` / «absent input» (`:78`) | Indicador `nullptr`, distinto de vacío. / `nullptr` indicator, distinct from empty. |

**ES:** Trazabilidad: 14 filas de la especificación, 4 `TEST` de Google Test (salida: `Running 4 tests`) y 28 casos internos. Las aserciones de Google Test (`EXPECT_*`/`ASSERT_*`) son mayores en número y no se igualan a los casos.
**EN:** Traceability: 14 specification rows, 4 Google Test `TEST`s (output: `Running 4 tests`) and 28 internal cases. Google Test assertions (`EXPECT_*`/`ASSERT_*`) are more numerous and are not matched one-to-one with cases.

## ⚠️ Limitaciones conocidas / Known limitations

| Limitación / Limitation | Impacto / Impact | Alternativa o plan / Workaround or plan |
|---|---|---|
| Negativos fuera del dominio: no hay validación / Negatives outside the domain: no validation | `counting_sort` y `radix_sort` indexan con el valor convertido a `size_t`: comportamiento indefinido. `bucket_sort` también puede acceder fuera de rango. / `counting_sort` and `radix_sort` index with the value converted to `size_t`: undefined behaviour. `bucket_sort` can also index out of range. | Precondición de la especificación. Una variante con desplazamiento de rango pertenece a la guía, no a esta referencia. / Specification precondition. A range-offset variant belongs to the guide, not this reference. |
| `counting_sort` necesita tabla de tamaño `max + 1` / `counting_sort` needs a table of size `max + 1` | Un máximo grande reserva memoria proporcional: `std::bad_alloc` si no cabe. / A large maximum reserves proportional memory: `std::bad_alloc` if it does not fit. | Propiedad inherente del algoritmo; la guía lo señala. / Inherent to the algorithm; the guide notes it. |
| Excepciones de `std::vector` / `std::vector` exceptions | `bad_alloc` puede propagarse desde los buffers auxiliares. La entrada nula nunca lanza. En `radix_sort`, si falla una pasada posterior a la primera, `arr` queda con las pasadas ya aplicadas; en las demás operaciones `arr` no cambia antes de asignar. / `bad_alloc` can propagate from auxiliary buffers. Null input never throws. In `radix_sort`, if a pass after the first fails, `arr` keeps the passes already applied; in the other operations `arr` is unchanged until allocation succeeds. | Se documenta en la cabecera. La especificación prohíbe excepciones solo para la entrada nula. / Documented in the header. The specification forbids exceptions only for null input. |
| Compilador `clang++` no ejecutado / `clang++` not run | En el entorno de verificación faltan las cabeceras de libc++, así que la comprobación estática se hizo con g++ 13.3. / In the verification environment libc++ headers are missing, so the static check used g++ 13.3. | Repetir la comprobación con un entorno que tenga clang completo. / Repeat the check in an environment with full clang. |
| Estabilidad de `shell_sort` no garantizada / `shell_sort` stability not guaranteed | Con enteros no es observable; la especificación no la exige. / With integers it is not observable; the specification does not require it. | Ninguna necesaria. / None needed. |
| Coste esperado de cubetas no medido / Bucket expected cost not measured | Solo se documenta la cota de peor caso y la esperada teórica; no hay mediciones de tiempo. / Only the worst-case bound and theoretical expected cost are documented; there are no timing measurements. | Las cotas se justifican por revisión del algoritmo, no por tiempos. / Bounds are justified by reviewing the algorithm, not by timings. |

## 📝 Notas de implementación / Implementation Notes

**ES:**
- **Recursión y TCO:** no hay recursión; todas las operaciones son iterativas, así que no aplica la eliminación de llamadas de cola.
- **Memoria:** no hay `new` ni `delete` manuales. Los buffers auxiliares son `std::vector` locales, con RAII; el espacio extra es `O(n + k)` en conteo, `O(n + 10)` en radix y `O(n)` en cubetas. `shell_sort` no reserva memoria.
- **Aritmética:** en `counting_sort` los conteos se guardan en `std::size_t` y el tamaño `max + 1` se calcula en `size_t` antes de crear la tabla. En `bucket_index` se usa `uintmax_t` (ver _Adaptaciones_). Las conversiones explícitas con `static_cast<std::size_t>` evitan advertencias de `-Wsign-conversion`.
- **Helpers:** `maximum`, `bucket_index`, `insertion_sort` y `counting_sort_by_digit` están en el espacio anónimo de `src/`. La especificación no exige ni autoriza helpers de inspección, así que los tests no acceden a ellos: solo usan `distributed_sort::*`.
- **Pruebas:** cada caso trabaja sobre una copia local de las constantes de entrada; `run_cases` ejecuta los casos con `SCOPED_TRACE` para identificarlos en el fallo. `gtest_main` devuelve código distinto de cero si algún caso falla, y `bazel test` propaga ese fallo.
- **Otras implementaciones / Other implementations:** este proyecto también está implementado en otros lenguajes. Explora el repositorio principal para consultar las demás versiones.

**EN:**
- **Recursion and TCO:** there is no recursion; all operations are iterative, so tail-call elimination does not apply.
- **Memory:** there is no manual `new` or `delete`. Auxiliary buffers are local `std::vector`s, under RAII; the extra space is `O(n + k)` for counting, `O(n + 10)` for radix, and `O(n)` for buckets. `shell_sort` allocates nothing.
- **Arithmetic:** in `counting_sort` counts are `std::size_t` and `max + 1` is computed in `size_t` before creating the table. `bucket_index` uses `uintmax_t` (see _Adaptations_). Explicit `static_cast<std::size_t>` conversions avoid `-Wsign-conversion` warnings.
- **Helpers:** `maximum`, `bucket_index`, `insertion_sort` and `counting_sort_by_digit` are in the anonymous namespace of `src/`. The specification neither requires nor authorizes inspection helpers, so tests do not access them: they use only `distributed_sort::*`.
- **Tests:** each case works on a local copy of the input constants; `run_cases` runs the cases with `SCOPED_TRACE` to identify them on failure. `gtest_main` returns a non-zero code if any case fails, and `bazel test` propagates that failure.
- **Other implementations:** this project is also implemented in other languages. Explore the main repository to see the other versions.

## 🔍 Checklist de validación / Validation checklist

- [x] **ES:** La suite nativa se ejecutó y su salida real está copiada en este README. / **EN:** The native suite ran and its real output is copied in this README.
- [x] **ES:** _Algoritmos y operaciones_ incluye explicación teórica (idea, invariantes, terminación, coste) y ejemplo razonado para cada algoritmo. / **EN:** _Algorithms & Operations_ includes theoretical explanation (idea, invariants, termination, cost) and a worked example for each algorithm.
- [x] **ES:** Cada caso de la especificación tiene su fila en _Cobertura de pruebas_. / **EN:** Every specification case has its row in _Test coverage_.
- [x] **ES:** Cada desviación del pseudocódigo, representación o ubicación esperada está en _Adaptaciones idiomáticas_. / **EN:** Every deviation from pseudocode, representation or expected location is in _Idiomatic adaptations_.
- [x] **ES:** Cada operación con fallo posible y coste real/mutabilidad está en _Indicadores de fallo_ y _Algoritmos y operaciones_. / **EN:** Every fallible operation and actual cost/mutability is in _Failure indicators_ and _Algorithms & Operations_.
- [x] **ES:** No hay rutas absolutas del autor, credenciales ni salidas inventadas. / **EN:** No author absolute paths, credentials, or invented outputs.
- [x] **ES:** Los enlaces relativos resuelven dentro del monorepo y el documento es bilingüe. / **EN:** Relative links resolve inside the monorepo and the document is bilingual.
- [x] **ES:** Ninguna sección repite en bloque lo que ya dice la especificación. / **EN:** No section copies the specification verbatim.

## 📚 Referencias / References

| Tipo / Kind | Referencia / Reference |
|---|---|
| Especificación / Specification | [`09_Distributed_Sort.md`](../../../../docs/core/algorithms/09_Distributed_Sort.md) |
| Guía por familias / Family guide | [`09_Distributed_Sort.md`](../../../../docs/implementations/09_Distributed_Sort.md) (guía de variantes y adaptaciones / variants and adaptations guide) |
| Primera base del lenguaje / First language reference | `data_structures_basics` — [`README.md`](../data_structures_basics/README.md): forma de README, layout Bazel, `tests/` y Google Test. Homologada para C++. / Layout, README form, Bazel setup, `tests/` and Google Test. Homologated for C++. |
| Segunda base del lenguaje / Second language reference | `numbers` — [`README.md`](../../foundations/numbers/README.md): targets Bazel de `BUILD`, uso de `bazel test //...` y separación de pruebas en `tests/`. Homologada para C++. / Bazel targets in `BUILD`, `bazel test //...` usage and test split in `tests/`. Homologated for C++. |
| Guía de inicialización / Initialisation guide | [`00_Project_Initialization_Guide.md`](../../../../docs/core/00_Project_Initialization_Guide.md) |
| Adaptaciones idiomáticas / Idiomatic adaptations | [`AGENT_Template.md`](../../../../docs/AGENT_Template.md) |
| Validación de la documentación / Documentation validation | [`WORKFLOW.md`](../../../../docs/WORKFLOW.md) |
| Documentación oficial del lenguaje / Language official docs | No consultada en este encargo / Not consulted in this request |

---

*[← Volver a Algorithms Pure](../README.md) | [↑ Volver a Core](../../README.md)*

*🌐 [github.com/yorche3/programming_languages](https://github.com/yorche3/programming_languages) · [GitHub Pages](https://yorche3.github.io/programming_languages/)*
