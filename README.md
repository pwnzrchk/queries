# Tree

A C++23 project for comparing rank and range queries on a dynamic set of
integer keys. It supports unique key insertion, counting keys in `(l, r]` or
below a given key, and finding the i-th smallest key.

## Structures

- Sorted vector ([C++ standard draft](https://eel.is/c++draft/vector.overview))
- `std::set` ([C++ standard draft](https://eel.is/c++draft/set.overview))
- Augmented AVL tree ([MIT OpenCourseWare](https://ocw.mit.edu/courses/6-006-introduction-to-algorithms-fall-2011/resources/lecture-6-avl-trees-avl-sort/))
- B-tree ([MIT OpenCourseWare](https://ocw.mit.edu/courses/6-046j-design-and-analysis-of-algorithms-spring-2015/resources/recitation-2-b-trees/))

## Benchmarks

See the [benchmark report](bench/README.md) for results and run commands.
