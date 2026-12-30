#ifndef DISTRIBUTED_SORT_H
#define DISTRIBUTED_SORT_H

#include <vector>

namespace distributed_sort {

using Sequence = std::vector<int>;

Sequence* bucket_sort(Sequence* arr);
Sequence* shell_sort(Sequence* arr);
Sequence* counting_sort(Sequence* arr);
Sequence* radix_sort(Sequence* arr);

} // namespace distributed_sort

#endif // DISTRIBUTED_SORT_H
