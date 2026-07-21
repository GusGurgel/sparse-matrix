#include "sparse_matrix.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

void test_initialization() {
    SparseMatrix<int> mat(5, 10);
    assert(mat.rowSize() == 5);
    assert(mat.colSize() == 10);
}

void test_insert_and_get() {
    SparseMatrix<int> mat(3, 3);

    mat.insert(1, 1, 10);
    mat.insert(3, 3, 30);
    mat.insert(1, 3, 13);

    assert(mat.get(1, 1) == 10);
    assert(mat.get(3, 3) == 30);
    assert(mat.get(1, 3) == 13);

    assert(mat.get(2, 2) == 0);
    assert(mat.get(3, 1) == 0);
}

void test_update_and_delete() {
    SparseMatrix<int> mat(3, 3);
    mat.setShowDeleteNode(false);

    mat.insert(2, 2, 50);
    assert(mat.get(2, 2) == 50);

    mat.insert(2, 2, 100);
    assert(mat.get(2, 2) == 100);

    mat.insert(2, 2, 0);
    assert(mat.get(2, 2) == 0);
}

void test_exceptions() {
    bool caught;

    caught = false;
    try {
        SparseMatrix<int> mat(0, 5);
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught);

    SparseMatrix<int> mat(3, 3);
    caught = false;
    try {
        mat.insert(4, 1, 10);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);

    caught = false;
    try {
        mat.get(1, 4);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    assert(caught);
}

void test_template_types() {
    SparseMatrix<std::string> mat(2, 2);

    mat.insert(1, 1, "A");
    mat.insert(2, 2, "B");

    assert(mat.get(1, 1) == "A");
    assert(mat.get(2, 2) == "B");
    assert(mat.get(1, 2) == "");
}

int main() {
    test_initialization();
    test_insert_and_get();
    test_update_and_delete();
    test_exceptions();
    test_template_types();

    std::cout << "All tests ran successfully." << std::endl;
    return 0;
}
