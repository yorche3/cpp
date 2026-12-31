# Algorithms Pure — C++

Implementación de la fase [Algorithms Pure](https://yorche3.github.io/programming_languages/ROADMAP/#fase-1--algoritmos-puros--algorithms-pure-) en **C++**, utilizando **Bazelisk** (Bazel) y **Google Test** para las pruebas unitarias.

---

## 📂 Módulos / Modules

| Módulo | Estado | Descripción / Description |
|--------|--------|---------------------------|
| [`naive_sort/`](naive_sort/) | ✅ | **Ordenamiento elemental** ($O(n^2)$): `selection_sort`, `bubble_sort`, `insertion_sort`. / **Elementary sorting** ($O(n^2)$): `selection_sort`, `bubble_sort`, `insertion_sort`. |
| [`data_structures_basics/`](data_structures_basics/) | ✅ | **Estructuras de datos básicas**: `Node`, `LinkedList`, `Stack`, `Queue`. / **Basic data structures**: `Node`, `LinkedList`, `Stack`, `Queue`. |
| [`data_structures_advanced/`](data_structures_advanced/) | ✅ | **Estructuras de datos avanzadas**: `BinaryTree` (ABB), `Graph` (Grafo dirigido). / **Advanced data structures**: `BinaryTree` (BST), `Graph` (Directed graph). |
| [`efficient_sort/`](efficient_sort/) | ✅ | **Ordenamiento eficiente** ($O(n \log n)$): `quick_sort`, `merge_sort`, `heap_sort`, `red_black_tree_sort`. / **Efficient sorting** ($O(n \log n)$): `quick_sort`, `merge_sort`, `heap_sort`, `red_black_tree_sort`. |
| [`distributed_sort/`](distributed_sort/) | ✅ | **Ordenamiento distribuido** (enteros no negativos): `counting_sort`, `radix_sort`, `bucket_sort`, `shell_sort`. / **Distributed sorting** (non-negative integers): `counting_sort`, `radix_sort`, `bucket_sort`, `shell_sort`. |

---

## 🚀 Compilación y ejecución / Build & Run

Cada módulo contiene sus propios targets de Bazel. Por ejemplo / Each module has its own Bazel targets. For example:

```bash
# Naive Sort
cd cpp/core/algorithms/naive_sort
bazelisk test //...

# Data Structures Basics
cd cpp/core/algorithms/data_structures_basics
bazelisk test //...

# Data Structures Advanced
cd cpp/core/algorithms/data_structures_advanced
bazelisk test //...

# Efficient Sort
cd cpp/core/algorithms/efficient_sort
bazelisk test //...

# Distributed Sort
cd cpp/core/algorithms/distributed_sort
bazelisk test //...
```

---

## 📝 Notas de implementación / Implementation Notes

**ES:** Las funciones trabajan sobre `std::vector<int>` por valor y devuelven una copia ordenada. No se usa `std::sort`; la iteración es explícita y los intercambios usan `std::swap`. `bubble_sort` incluye la salida temprana con la bandera `swapped`.

**EN:** The functions work on `std::vector<int>` by value and return a sorted copy. `std::sort` is not used; iteration is explicit and swaps use `std::swap`. `bubble_sort` includes the early exit with the `swapped` flag.

**ES:** Este proyecto también está implementado en otros lenguajes. Explora el repositorio principal para consultar las demás versiones.

**EN:** This project is also implemented in other languages. Explore the main repository to see the other versions.

---

*[← Volver a Core](../README.md)*

*🌐 [github.com/yorche3/programming_languages](https://github.com/yorche3/programming_languages) · [GitHub Pages](https://yorche3.github.io/programming_languages/)*
