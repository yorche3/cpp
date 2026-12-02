# Efficient Sort — C++

Implementación de la especificación [`08_Efficient_Sort.md`](../../../../docs/core/algorithms/08_Efficient_Sort.md) en **C++**, utilizando **Bazelisk** (Bazel) y **Google Test** para las pruebas unitarias.

Implementation of the [`08_Efficient_Sort.md`](../../../../docs/core/algorithms/08_Efficient_Sort.md) specification in **C++**, using **Bazelisk** (Bazel) and **Google Test** for unit testing.

**ES:** Implementa manualmente los cuatro algoritmos de ordenamiento por comparación (`quick_sort`, `merge_sort`, `heap_sort` y `red_black_tree_sort`), junto con su nodo propio `RedBlackNode` y una superficie mínima de inspección en `efficient_sort::test_support`, ejecutados con Google Test mediante Bazelisk.

**EN:** Manually implements all four comparison-based sorting algorithms (`quick_sort`, `merge_sort`, `heap_sort`, and `red_black_tree_sort`), together with an own `RedBlackNode` and a minimal inspection surface under `efficient_sort::test_support`, executed with Google Test via Bazelisk.

---

## 📂 Archivos y estructura / Files & Structure

| Archivo / Directory | Propósito / Purpose |
|---|---|
| [`include/efficient_sort.h`](include/efficient_sort.h) | Cabecera pública: alias `Sequence`, las 4 funciones del contrato y la superficie mínima `test_support` (`heap_build`, `sift_down`, `RedBlackTree` e inspectores). / Public header: `Sequence` alias, the 4 contract functions, and minimal `test_support` surface. |
| [`src/efficient_sort.cpp`](src/efficient_sort.cpp) | Implementación manual de Quick Sort (Hoare), Merge Sort (top-down con buffer único), Heap Sort (max-heap plano iterativo) y LLRB 2-3 con contador de duplicados. / Manual implementation of Quick Sort (Hoare), Merge Sort (top-down with single buffer), Heap Sort (iterative flat max-heap), and counted 2-3 LLRB. |
| [`tests/efficient_sort_test.cpp`](tests/efficient_sort_test.cpp) | Suite Google Test con 12 pruebas que cubren casos de ordenamiento, propiedad, ausencia, invariantes del heap por paso e invariantes LLRB tras cada inserción. / Google Test suite with 12 tests covering sorting cases, ownership, absence, per-step heap invariants, and post-insertion LLRB invariants. |
| [`BUILD`](BUILD) | Reglas de Bazel (`efficient_sort_lib` y `efficient_sort_tests`). / Bazel rules (`efficient_sort_lib` and `efficient_sort_tests`). |
| [`MODULE.bazel`](MODULE.bazel) | Manifiesto Bzlmod con dependencia a `googletest` `1.15.2`. / Bzlmod manifest declaring `googletest` `1.15.2`. |
| [`WORKSPACE`](WORKSPACE) | Raíz del espacio de trabajo para compatibilidad con Bazel. / Workspace root for Bazel compatibility. |
| [`.bazelversion`](.bazelversion) | Versión fijada de Bazel (`7.1.1`). / Pinned Bazel version (`7.1.1`). |
| [`.gitignore`](.gitignore) | Exclusión de artefactos generados por Bazel y cachés de compilación. / Exclusion of Bazel build artifacts and compiler caches. |

**Estructura real / Real directory structure:**

```text
efficient_sort/
├── BUILD
├── MODULE.bazel
├── WORKSPACE
├── .bazelversion
├── .gitignore
├── include/
│   └── efficient_sort.h
├── src/
│   └── efficient_sort.cpp
├── tests/
│   └── efficient_sort_test.cpp
└── README.md
```

> **Nota de desviación / Deviation note:** La especificación propone `src/efficient_sort.ext`, `test/efficient_sort_test.ext` y `test/run_tests.ext`. Siguiendo el layout idiomático de C++ en Bazel (como en [`data_structures_basics`](../data_structures_basics/README.md)), la interfaz pública se separa en `include/efficient_sort.h`, la implementación vive en `src/efficient_sort.cpp`, las pruebas se ubican en `tests/efficient_sort_test.cpp` y Bazel/Google Test (`gtest_main`) descubre y ejecuta todos los tests sin requerir un script `run_tests` separado.
>
> **Deviation note:** The specification proposes `src/efficient_sort.ext`, `test/efficient_sort_test.ext`, and `test/run_tests.ext`. Following the idiomatic C++ Bazel layout (as in [`data_structures_basics`](../data_structures_basics/README.md)), the public header is separated into `include/efficient_sort.h`, implementation resides in `src/efficient_sort.cpp`, tests live in `tests/efficient_sort_test.cpp`, and Bazel/Google Test (`gtest_main`) discovers and runs all tests without a separate `run_tests` script.

---

## 🛠️ Enfoque y construcción / Approach & Build

**ES:** El módulo se construyó manualmente con **Bazelisk** (Bazel `7.1.1`) y **Bzlmod**. Utiliza `std::vector<int>` (`Sequence`) como contenedor plano con acceso indexado $O(1)$ y gestión automática de memoria. Las operaciones *in-place* (`quick_sort`, `heap_sort`) reciben y devuelven `Sequence*`, usando `nullptr` para representar `absent`; las operaciones que preservan la entrada (`merge_sort`, `red_black_tree_sort`) reciben `const Sequence*` y devuelven `std::unique_ptr<Sequence>` (también `nullptr` ante `absent`). Para verificar invariantes internas sin romper la encapsulación de `RedBlackNode` (Vía B de la especificación), se expone el subespacio `efficient_sort::test_support`.

**EN:** The module was configured manually using **Bazelisk** (Bazel `7.1.1`) and **Bzlmod**. It uses `std::vector<int>` (`Sequence`) as a flat container with $O(1)$ indexed access and automatic memory management. In-place operations (`quick_sort`, `heap_sort`) accept and return `Sequence*`, using `nullptr` to represent `absent`; input-preserving operations (`merge_sort`, `red_black_tree_sort`) accept `const Sequence*` and return `std::unique_ptr<Sequence>` (also `nullptr` for `absent`). To verify internal invariants without breaking `RedBlackNode` encapsulation (Path B of the specification), the `efficient_sort::test_support` namespace is exposed.

### Pasos de inicialización / Initialization steps

1. **Definir dependencias / Define dependencies:** Declarar `googletest` `1.15.2` en `MODULE.bazel` y fijar `7.1.1` en `.bazelversion`.
2. **Configurar targets / Configure targets:** Definir `efficient_sort_lib` (`cc_library` con `strip_include_prefix = "include"`) y `efficient_sort_tests` (`cc_test`) en `BUILD`.
3. **Compilar y probar / Build and test:** Ejecutar `bazelisk build` y `bazelisk test`.

---

## 📄 Configuración clave / Key Configuration

### `BUILD` — Targets de Bazel / Bazel targets

```python
cc_library(
    name = "efficient_sort_lib",
    srcs = ["src/efficient_sort.cpp"],
    hdrs = ["include/efficient_sort.h"],
    strip_include_prefix = "include",
    visibility = ["//visibility:public"],
)

cc_test(
    name = "efficient_sort_tests",
    size = "small",
    srcs = ["tests/efficient_sort_test.cpp"],
    deps = [
        ":efficient_sort_lib",
        "@com_google_googletest//:gtest_main",
    ],
)
```

### `MODULE.bazel` — Manifiesto Bzlmod / Bzlmod manifest

```python
module(
    name = "cpp_efficient_sort",
    version = "1.0",
)

bazel_dep(name = "googletest", version = "1.15.2", repo_name = "com_google_googletest")
```

---

## 🚀 Compilación y ejecución / Build & Run

```bash
bazelisk build //... --copt=-Wall --copt=-Wextra --copt=-Wpedantic
bazelisk test //:efficient_sort_tests --test_output=all
```

**Salida real / Actual output:**

```text
Computing main repo mapping: 
Loading: 
Loading: 0 packages loaded
WARNING: Build option --copt has changed, discarding analysis cache (this can be expensive, see https://bazel.build/advanced/performance/iteration-speed).
Analyzing: target //:efficient_sort_tests (0 packages loaded, 0 targets configured)
Analyzing: target //:efficient_sort_tests (0 packages loaded, 0 targets configured)
[0 / 1] [Prepa] BazelWorkspaceStatusAction stable-status.txt
INFO: Analyzed target //:efficient_sort_tests (0 packages loaded, 475 targets configured).
[29 / 33] Compiling googletest/src/gtest.cc; 1s linux-sandbox
INFO: From Testing //:efficient_sort_tests:
==================== Test output for //:efficient_sort_tests:
Running main() from gmock_main.cc
[==========] Running 12 tests from 1 test suite.
[----------] Global test environment set-up.
[----------] 12 tests from EfficientSortTests
[ RUN      ] EfficientSortTests.quickSortCases
[       OK ] EfficientSortTests.quickSortCases (0 ms)
[ RUN      ] EfficientSortTests.quickSortAbsentInput
[       OK ] EfficientSortTests.quickSortAbsentInput (0 ms)
[ RUN      ] EfficientSortTests.heapSortCases
[       OK ] EfficientSortTests.heapSortCases (0 ms)
[ RUN      ] EfficientSortTests.heapSortAbsentInput
[       OK ] EfficientSortTests.heapSortAbsentInput (0 ms)
[ RUN      ] EfficientSortTests.mergeSortCases
[       OK ] EfficientSortTests.mergeSortCases (0 ms)
[ RUN      ] EfficientSortTests.mergeSortAbsentInput
[       OK ] EfficientSortTests.mergeSortAbsentInput (0 ms)
[ RUN      ] EfficientSortTests.redBlackTreeSortCases
[       OK ] EfficientSortTests.redBlackTreeSortCases (0 ms)
[ RUN      ] EfficientSortTests.redBlackTreeSortAbsentInput
[       OK ] EfficientSortTests.redBlackTreeSortAbsentInput (0 ms)
[ RUN      ] EfficientSortTests.heapBuildAndExtractionInvariants
[       OK ] EfficientSortTests.heapBuildAndExtractionInvariants (0 ms)
[ RUN      ] EfficientSortTests.heapStepsRejectInvalidArguments
[       OK ] EfficientSortTests.heapStepsRejectInvalidArguments (0 ms)
[ RUN      ] EfficientSortTests.redBlackEmptyTree
[       OK ] EfficientSortTests.redBlackEmptyTree (0 ms)
[ RUN      ] EfficientSortTests.redBlackInvariantsAfterEachInsertion
[       OK ] EfficientSortTests.redBlackInvariantsAfterEachInsertion (0 ms)
[----------] 12 tests from EfficientSortTests (0 ms total)

[----------] Global test environment tear-down
[==========] 12 tests from 1 test suite ran. (0 ms total)
[  PASSED  ] 12 tests.
================================================================================
INFO: Found 1 test target...
Target //:efficient_sort_tests up-to-date:
  bazel-bin/efficient_sort_tests
INFO: Elapsed time: 2.695s, Critical Path: 2.52s
INFO: 19 processes: 1 internal, 18 linux-sandbox.
INFO: Build completed successfully, 19 total actions
//:efficient_sort_tests                                                  PASSED in 0.0s

Executed 1 out of 1 test: 1 test passes.
```

*(Acta de evidencia del sprint / Sprint evidence record: [`docs/evidence/algorithms/efficient_sort/cpp.md`](../../../../docs/evidence/algorithms/efficient_sort/cpp.md).)*

---

## 🧠 Algoritmos y operaciones / Algorithms & Operations

| Operación / Operation | Entrada → salida / Input → output | Complejidad / Complexity | Notas / Notes |
|---|---|---|---|
| `quick_sort(Sequence* arr)` | `Sequence* → Sequence*` | $O(n \log n)$ promedio / average, $O(n^2)$ peor / worst; $O(\log n)$ pila / stack | Ordena *in-place* con Hoare (pivote central) y recursión sobre la partición menor; devuelve `arr` o `nullptr`. / In-place Hoare with middle pivot and smaller-side recursion; returns `arr` or `nullptr`. |
| `merge_sort(const Sequence* arr)` | `const Sequence* → std::unique_ptr<Sequence>` | $O(n \log n)$ en todos los casos / all cases; $O(n)$ aux + $O(n)$ salida / output | Estable; preserva la entrada, copia una vez a `result` y fusiona con un único `buffer` auxiliar de tamaño $n$. / Stable; preserves input, copies once to `result`, merges with one auxiliary `buffer` of size $n$. |
| `heap_sort(Sequence* arr)` | `Sequence* → Sequence*` | $O(n \log n)$ peor / worst; $O(1)$ aux | Ordena *in-place* sobre max-heap plano con `heap_build_impl` ($O(n)$) y `sift_down_impl` iterativo; devuelve `arr` o `nullptr`. / In-place over flat max-heap with bottom-up build ($O(n)$) and iterative `sift_down_impl`; returns `arr` or `nullptr`. |
| `red_black_tree_sort(const Sequence* arr)` | `const Sequence* → std::unique_ptr<Sequence>` | $O(n \log(d + 1))$ inserción + $\Theta(n)$ emisión; $O(d)$ nodos + $O(n)$ salida | Preserva la entrada; inserta en LLRB 2-3 propio con `count_` por clave y emite *in-order* en un nuevo `Sequence`. / Preserves input; inserts into own counted 2-3 LLRB and emits in-order into a new `Sequence`. |
| `test_support::heap_build`, `sift_down` | `Sequence* → Sequence*` | $O(n)$ / $O(\log n)$ | Superficie de prueba para verificar invariantes del heap por paso; validan límites y retornan `nullptr` si son inválidos. / Test surface for per-step heap invariants; validate bounds and return `nullptr` if invalid. |
| `test_support::rb_empty`, `rb_insert`, `rb_to_sequence`, inspectores | `RedBlackTree` / `const RedBlackNode*` | $O(1)$ / $O(\log(d + 1))$ / $\Theta(n)$ | Superficie de solo lectura y paso LLRB para que `tests/` verifique invariantes tras cada inserción. / Read-only and step LLRB surface so `tests/` verifies invariants after each insertion. |

### Explicación teórica y ejemplos razonados / Theoretical explanation & worked examples

1. **Quick Sort (`quick_sort` — Hoare, pivote central):**
   - **Idea e invariante / Idea & invariant:** El esquema de Hoare particiona `[low, high]` alrededor de `pivot = arr[low + (high - low) / 2]` manteniendo dos regiones: `[low, i)` con valores `<= pivot` y `(j, high]` con valores `>= pivot`. Cuando ambos punteros se detienen, intercambiar `arr[i]` y `arr[j]` y avanzar ambos índices (`++i; --j;`) garantiza progreso incluso con duplicados. Al cruzarse (`i >= j`), todo `[low, j]` es `<=` todo `[j + 1, high]`.
   - **Terminación y coste / Termination & cost:** La frontera `j` satisface `low <= j < high`, por lo que cada subproblema es estrictamente menor hasta llegar a `low >= high`. Recorrer `[low, high]` cuesta $O(n)$; `quick_help` recurre únicamente sobre la partición más corta e itera sobre la mayor, acotando la profundidad de pila a $O(\log n)$ incluso si una partición es degenerada ($O(n^2)$ temporal en el peor caso).
   - **Ejemplo razonado / Worked example:** Con `[2, 3, 1]` (`low = 0, high = 2`), `pivot = arr[1] = 3`. `i` avanza hasta `1` (`arr[1] = 3 >= 3`), `j` permanece en `2` (`arr[2] = 1 <= 3`). Se intercambian `3` y `1` → `[2, 1, 3]`, `i = 2, j = 1`. Como `i >= j`, `partition` devuelve `j = 1`. La partición menor es `[2, 2]` (vacía/unitaria, se resuelve por iteración) y queda `[0, 1]` (`[2, 1]`), que tras una partición más produce `[1, 2, 3]`.

2. **Merge Sort (`merge_sort` — top-down con buffer único):**
   - **Idea e invariante / Idea & invariant:** Divide el rango `[lo, hi]` por la mitad (`mid = lo + (hi - lo) / 2`) hasta subarreglos de longitud 1 (trivialmente ordenados) y fusiona dos corridas ya ordenadas `[lo, mid]` y `[mid + 1, hi]`. En cada paso de `merge_runs`, la cabeza menor entre `arr[i]` y `arr[j]` es el mínimo global restante; tomar `arr[i]` cuando `arr[i] <= arr[j]` conserva el orden relativo de iguales (estabilidad).
   - **Terminación y coste / Termination & cost:** Cada división reduce el tamaño a la mitad ($\lceil \log_2 n \rceil$ niveles) y cada nivel fusiona exactamente $n$ elementos en tiempo $O(n)$, dando $O(n \log n)$ en todos los casos. Copiar la entrada una sola vez a `result` y reutilizar un único `Sequence buffer(n)` evita asignaciones por nivel manteniendo memoria auxiliar $O(n)$ y preservando intacta la entrada.
   - **Ejemplo razonado / Worked example:** Para `[4, 1, 3, 2]`, se divide en `[4, 1]` y `[3, 2]`, que recursivamente ordenan a `[1, 4]` y `[2, 3]`. Al fusionar en `buffer`: `1 <= 2` → `1`, `4 > 2` → `2`, `4 > 3` → `3`, restante `4` → `[1, 2, 3, 4]`.

3. **Heap Sort (`heap_sort` — max-heap plano iterativo):**
   - **Idea e invariante / Idea & invariant:** Un árbol binario completo almacenado implícitamente en `Sequence` sitúa los hijos de `i` en `2i + 1` y `2i + 2`. En la fase de construcción (`heap_build_impl`), `sift_down_impl` recorre de `n / 2 - 1` a `0` asegurando la propiedad de max-heap (`arr[parent] >= arr[child]`). En la fase de extracción, se intercambia la raíz máxima `arr[0]` con `arr[end]` y se repara `[0, end)` manteniendo la invariante «prefijo `[0, end)` es max-heap, sufijo `[end, n)` está ordenado y todo elemento del prefijo es `<=` todo elemento del sufijo».
   - **Terminación y coste / Termination & cost:** `sift_down_impl` desciende estrictamente hacia un hijo mayor mientras `current < n / 2` en $O(\log n)$ pasos y $O(1)$ espacio auxiliar (sin recursión). Construir el heap de abajo arriba cuesta $O(n)$ y las $n - 1$ extracciones cuestan $O(n \log n)$ en el peor caso.
   - **Ejemplo razonado / Worked example:** `[2, 1, 3]` tiene `n = 3`; `heap_build_impl` ejecuta `sift_down_impl(arr, 3, 0)` e intercambia `2` con `3` → `[3, 1, 2]`. Primera extracción (`end = 2`): intercambia `3` y `2` → `[2, 1 | 3]`, `sift_down_impl(arr, 2, 0)` no mueve `2` (`2 >= 1`). Segunda extracción (`end = 1`): intercambia `2` y `1` → `[1 | 2, 3]`.

4. **Red-Black Tree Sort (`red_black_tree_sort` — LLRB 2-3 con contador):**
   - **Idea e invariante / Idea & invariant:** Cada clave distinta se guarda en un `RedBlackNode` con `count_` positivo (los duplicados incrementan `count_` en lugar de crear nodos). El árbol LLRB 2-3 mantiene: (1) orden ABB estricto en todo subárbol, (2) raíz negra, (3) ningún enlace rojo a la derecha, (4) sin dos enlaces rojos consecutivos y (5) igual altura negra en todos los caminos a `nullptr`. Las tres reparaciones tras insertar (`rotate_left`, `rotate_right`, `flip_colors`) restauran localmente estas invariantes preservando el recorrido *in-order*.
   - **Terminación y coste / Termination & cost:** Con $d$ claves distintas, la altura es $O(\log(d + 1))$, por lo que insertar $n$ elementos cuesta $O(n \log(d + 1)) \subseteq O(n \log n)$ en el peor caso. La emisión *in-order* (`emit_in_order`) inserta `node->count_` copias de cada clave al final de `out` en tiempo amortizado $\Theta(n)$ y $O(d)$ nodos en el árbol.
   - **Ejemplo razonado / Worked example:** Al insertar `2, 2, 1, 3`: `2` crea raíz negra `(2, count=1)`; segundo `2` incrementa a `count=2`; `1` se inserta rojo a la izquierda de `2` (válido en LLRB); `3` se inserta rojo a la derecha de `2`, quedando ambos hijos rojos, por lo que `flip_colors` los vuelve negros y `rb_insert` repinta la raíz `2` de negro. `emit_in_order` produce `[1, 2, 2, 3]`.

---

## 🧩 Decisiones de diseño / Design decisions

| Decisión / Decision | Alternativa considerada / Alternative | Razón / Reason |
|---|---|---|
| Representar secuencias con `std::vector<int>` (`Sequence`) | Arreglos crudos `(int*, std::size_t)` o `std::list<int>` | Garantiza acceso aleatorio e intercambio en $O(1)$ real para el heap plano y Hoare, con gestión automática de memoria RAII. / Guarantees true $O(1)$ random access and swaps for the flat heap and Hoare, with RAII memory management. |
| Usar `Sequence*` para in-place (`quick_sort`, `heap_sort`) y `std::unique_ptr<Sequence>` para copias (`merge_sort`, `red_black_tree_sort`) | Devolver `std::optional<Sequence>` por valor en todas | Distingue `absent` (`nullptr`) de `[]` sin copiar la secuencia en operaciones in-place y expresa propiedad exclusiva en las copias sin envoltorios `Option` en Fase 1. / Distinguishes `absent` (`nullptr`) from `[]` without copying in-place and expresses unique ownership for copies without Phase-1 `Option` wrappers. |
| Buffer único preasignado en `merge_sort` | Reservar nuevos subvectores (`slice`) en cada llamada recursiva | Reduce las asignaciones dinámicas de $O(n \log n)$ acumulado a una copia de salida más un buffer auxiliar de tamaño $n$, manteniendo $O(n)$ espacio auxiliar. / Reduces dynamic allocations from $O(n \log n)$ cumulative to one output copy plus one $n$-sized buffer, keeping $O(n)$ auxiliary space. |
| Exponer `namespace test_support` (Vía B) con `RedBlackTree` opaco e inspectores | Hacer `RedBlackNode` público en el espacio principal o usar `FRIEND_TEST` | Mantiene encapsulada la representación interna de nodos y colores mientras permite a `tests/` comprobar independientemente todas las invariantes de heap y LLRB. / Keeps node representation encapsulated while allowing `tests/` to independently verify all heap and LLRB invariants. |

---

## 🔀 Adaptaciones idiomáticas / Idiomatic adaptations

| Especificación / Specification | Adaptación / Adaptation | Justificación / Justification |
|---|---|---|
| `arr is absent` y retorno `absent` | `Sequence*` / `const Sequence*` y retorno `Sequence*` / `std::unique_ptr<Sequence>` con `nullptr` | En C++ `std::vector<int>` por valor no es anulable; pasar/devolver punteros permite distinguir `absent` (`nullptr`) de una secuencia vacía presente (`{}`) sin recurrir a `std::optional` antes de la Fase 4. / In C++, `std::vector<int>` by value is non-nullable; pointers distinguish `absent` (`nullptr`) from present empty (`{}`) without introducing `std::optional` before Phase 4. |
| `merge_sort` con `slice(arr, 0, mid)` y `sequence(...)` por nivel | Copia única inicial en `result` y fusión sobre rango `[lo, hi]` usando un `buffer` auxiliar preasignado | Conserva exactamente el mismo orden, estabilidad y cota $O(n)$ auxiliar evitando asignaciones repetidas en cada nivel de recursión. / Preserves exact order, stability, and $O(n)$ auxiliary bound while avoiding per-level allocations. |
| `append_in_order` con `repeat node.count times: append` | `out.insert(out.end(), node->count_, node->key_)` | Construcción lineal $\Theta(n)$ amortizada usando inserción en bloque al final de `std::vector<int>`. / Amortized linear $\Theta(n)$ construction via tail block insertion on `std::vector<int>`. |
| Ubicación esperada `src/` + `test/run_tests.ext` | `include/` + `src/` + `tests/` gestionado por Bazel y Google Test | Convención idiomática C++ con separación de cabecera pública y descubrimiento automático de pruebas con `gtest_main`. / Idiomatic C++ layout separating public headers and using `gtest_main` for automatic test discovery. |

---

## 🚨 Indicadores de fallo / Failure indicators

| Operación / Operation | Situación de fallo / Failure situation | Indicador / Indicator | Ejemplo / Example |
|---|---|---|---|
| `quick_sort(arr)` | Entrada ausente (`arr == nullptr`) / Absent input | `nullptr` | `quick_sort(nullptr) == nullptr` |
| `merge_sort(arr)` | Entrada ausente (`arr == nullptr`) / Absent input | `nullptr` | `merge_sort(nullptr) == nullptr` |
| `heap_sort(arr)` | Entrada ausente (`arr == nullptr`) / Absent input | `nullptr` | `heap_sort(nullptr) == nullptr` |
| `red_black_tree_sort(arr)` | Entrada ausente (`arr == nullptr`) / Absent input | `nullptr` | `red_black_tree_sort(nullptr) == nullptr` |
| `test_support::heap_build(arr)` | Entrada ausente (`arr == nullptr`) / Absent input | `nullptr` | `heap_build(nullptr) == nullptr` |
| `test_support::sift_down(arr, n, root)` | Entrada ausente o límites inválidos (`n == 0`, `n > size`, `root >= n`) / Absent input or invalid bounds | `nullptr` (sin mutar / no mutation) | `sift_down(&arr, arr.size() + 1, 0) == nullptr` |

---

## ✅ Cobertura de pruebas / Test coverage

**Mapa de agrupación / Grouping map:**
`quick_sort` / `heap_sort` (variantes mutables *in-place*) → 14 casos de ordenamiento + ausencia (`quickSortCases`, `quickSortAbsentInput`, `heapSortCases`, `heapSortAbsentInput`) → `EfficientSortTests` → `tests/efficient_sort_test.cpp` → `bazelisk test //:efficient_sort_tests`.
`merge_sort` / `red_black_tree_sort` (variantes que preservan entrada) → 14 casos de ordenamiento + ausencia (`mergeSortCases`, `mergeSortAbsentInput`, `redBlackTreeSortCases`, `redBlackTreeSortAbsentInput`) → `EfficientSortTests` → `tests/efficient_sort_test.cpp`.
`heap_build` / `sift_down` (invariantes de heap y límites) → `heapBuildAndExtractionInvariants` (sobre los 14 casos), `heapStepsRejectInvalidArguments` → `EfficientSortTests`.
`RedBlackTree` / inspectores (invariantes LLRB tras cada inserción) → `redBlackEmptyTree`, `redBlackInvariantsAfterEachInsertion` (7 secuencias de referencia) → `EfficientSortTests`.

| Caso de la especificación / Specification case | Cubierto / Covered | Prueba / Test | Notas / Notes |
|---|---|:--:|---|
| Secuencia desordenada `[12, 11, 13, 5, 6, 7]` | Sí | `tests/efficient_sort_test.cpp:25` (`quickSortCases`, `heapSortCases`, `mergeSortCases`, `redBlackTreeSortCases`) | Verificado en los 4 algoritmos, identidad/copia y pasos de heap. |
| Secuencia con duplicados `[4, 10, 3, 5, 1, 4]` | Sí | `tests/efficient_sort_test.cpp:26` (4 suites de casos + heap) | Verifica conservación de frecuencias (`std::is_permutation`). |
| Todos iguales `[5, 5, 5]` | Sí | `tests/efficient_sort_test.cpp:27` (4 suites de casos + heap) | Cubre multiplicidad pura sin nodos extra. |
| Ascendente `[1, 2, 3, 4, 5]` | Sí | `tests/efficient_sort_test.cpp:28` (4 suites de casos + heap) | Cubre entrada ya ordenada. |
| Secuencia ordenada inversamente `[9, 8, 7, 6, 5, 4]` | Sí | `tests/efficient_sort_test.cpp:29` (4 suites de casos + heap) | Cubre inversión completa. |
| Secuencia de tamaño impar y par (`[3, 1, 2]` y `[4, 2, 1, 3]`) | Sí | `tests/efficient_sort_test.cpp:30-31` (4 suites de casos + heap) | En heap ejercita nodos con solo hijo izquierdo e hijos completos. |
| Secuencia con negativos `[0, -5, 7, -2, 3]` | Sí | `tests/efficient_sort_test.cpp:32` (4 suites de casos + heap) | Cubre negativos, cero y positivos mezclados. |
| Dos elementos (`[2, 1]`, `[1, 2]`, `[1, 1]`) | Sí | `tests/efficient_sort_test.cpp:33-35` (4 suites de casos + heap) | Cubre los tres casos de pares mínimos. |
| Negativos repetidos `[-1, 0, -1]` | Sí | `tests/efficient_sort_test.cpp:36` (4 suites de casos + heap) | Verifica que `-1` no colisiona con indicadores de fallo. |
| Un solo elemento `[1]` y vacía `[]` | Sí | `tests/efficient_sort_test.cpp:37-38` (4 suites de casos + heap) | Verifica identidad en in-place y nueva instancia en merge/árbol. |
| Entrada ausente (`absent`) | Sí | `tests/efficient_sort_test.cpp:104,116,128,140` (`*AbsentInput`) | Verifica `nullptr` frente a presentes `{}`, `{0}` y `{-1}`. |
| Invariantes de heap tras construir y tras cada extracción | Sí | `tests/efficient_sort_test.cpp:166,188` (`heapBuildAndExtractionInvariants`, `heapStepsRejectInvalidArguments`) | Comprueba `padre >= hijos`, prefijo `<=` sufijo, sufijo ordenado y rechazo de límites inválidos. |
| Invariantes LLRB tras cada inserción completa | Sí | `tests/efficient_sort_test.cpp:249,257` (`redBlackEmptyTree`, `redBlackInvariantsAfterEachInsertion`) | Comprueba orden ABB, raíz negra, sin rojo-rojo, sin enlace rojo derecho, igual altura negra y suma de `count_`. |

---

## ⚠️ Limitaciones conocidas / Known limitations

| Limitación / Limitation | Impacto / Impact | Alternativa o plan / Workaround or plan |
|---|---|---|
| Sin límite explícito de profundidad de recursión en `llrb_insert` ni `merge_rec` | Para $n$ muy grandes, la pila crece $O(\log n)$ (LLRB garantiza altura $\le 2 \log_2(d + 1)$). | Acotado logarítmicamente; `quick_sort` ya itera sobre la partición mayor para mantener pila $O(\log n)$. |
| Agotamiento de memoria (`std::bad_alloc`) | Si el sistema operativo agota el heap al reservar `Sequence` o `RedBlackNode`, C++ lanza `std::bad_alloc`. | Comportamiento estándar de C++ fuera de la validación de entradas del contrato. |

---

## 📝 Notas de implementación / Implementation Notes

- **Propiedad y memoria / Ownership and memory:** `RedBlackTree` posee su raíz mediante `std::unique_ptr<RedBlackNode>`, y cada `RedBlackNode` posee sus hijos `left_` y `right_` con `std::unique_ptr<RedBlackNode>`. Esto garantiza liberación automática RAII sin fugas de memoria y deshabilita la copia accidental (`RedBlackTree(const RedBlackTree&) = delete`) permitiendo únicamente movimiento (`noexcept`).
- **Aritmética sin signo segura / Safe unsigned arithmetic:** Los índices utilizan `std::size_t` protegiendo explícitamente las restas y multiplicaciones (`arr->size() > 1` antes de `size() - 1`, `i > 0` antes de `i - 1` en `heap_build_impl`, `current < n / 2` en `sift_down_impl`, y `n == 0 || n > arr->size() || root >= n` en `sift_down`).
- **Sin atajos de biblioteca / No library shortcuts:** `src/efficient_sort.cpp` no utiliza `std::sort`, `std::stable_sort`, `std::make_heap` ni `std::set`; los cuatro algoritmos y `RedBlackNode` están implementados desde cero. (`std::sort` y `std::is_permutation` solo aparecen en `tests/efficient_sort_test.cpp` como oráculo de verificación.)
- **Otros lenguajes / Other languages:** Este proyecto también está implementado en otros lenguajes. Explora el repositorio principal para consultar las demás versiones. / This project is also implemented in other languages. Explore the main repository to see the other versions.

---

## 🔍 Checklist de validación / Validation checklist

- [x] **ES:** La suite nativa se ejecutó y su salida real está copiada en este README. / **EN:** The native suite ran and its real output is copied in this README.
- [x] **ES:** _Algoritmos y operaciones_ incluye explicación teórica (idea, invariantes, terminación, coste) y ejemplo razonado cuando el módulo pertenece a Core. / **EN:** _Algorithms & Operations_ includes theoretical explanation (idea, invariants, termination, cost) and a worked example for Core modules.
- [x] **ES:** No hay rutas absolutas del autor, credenciales ni salidas inventadas. / **EN:** No author absolute paths, credentials, or invented outputs.
- [x] **ES:** Los enlaces relativos resuelven dentro del repositorio y el documento es bilingüe. / **EN:** Relative links resolve inside the repository and the document is bilingual.
- [x] **ES:** Ninguna sección repite en bloque lo que ya dice la especificación. / **EN:** No section copies the specification verbatim.

---

## 📚 Referencias / References

| Tipo / Kind | Referencia / Reference |
|---|---|
| Especificación / Specification | [`08_Efficient_Sort.md`](../../../../docs/core/algorithms/08_Efficient_Sort.md) |
| Guía por familias / Family guide | [`08_Efficient_Sort.md`](../../../../docs/implementations/08_Efficient_Sort.md) |
| Primera base del lenguaje / First language reference | `data_structures_basics` — [`cpp/core/algorithms/data_structures_basics/README.md`](../data_structures_basics/README.md) |
| Segunda base del lenguaje / Second language reference | `numbers` — [`cpp/core/foundations/numbers/README.md`](../../foundations/numbers/README.md) |
| Guía de inicialización / Initialisation guide | [`00_Project_Initialization_Guide.md`](../../../../docs/core/00_Project_Initialization_Guide.md) |
| Adaptaciones idiomáticas / Idiomatic adaptations | [`AGENT_Template.md`](../../../../docs/AGENT_Template.md) |
| Validación de la documentación / Documentation validation | [`WORKFLOW.md`](../../../../docs/WORKFLOW.md) |
| Documentación oficial del lenguaje / Language official docs | [cppreference.com](https://en.cppreference.com/) |

---

*[← Volver a Algorithms Pure](../README.md) | [↑ Volver a Core](../../README.md)*

*🌐 [github.com/yorche3/programming_languages](https://github.com/yorche3/programming_languages) · [GitHub Pages](https://yorche3.github.io/programming_languages/)*
