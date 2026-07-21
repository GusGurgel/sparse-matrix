/**
 * @file SparseMatrix.h
 * @brief Sparse Matrix single header implementation
 * @author Gustavo Gurgel
 */

#ifndef SPARSE_MATRIX_H
#define SPARSE_MATRIX_H

#include <iostream>
#include <stdexcept>

/**
 * @brief Structure that represents a matrix node.
 */
template <typename T> struct Node {
  Node *right; /**< Pointer to the right element */
  Node *down;  /**< Pointer to the element below */

  int row; /**< Row index */
  int col; /**< Column index */

  T value; /**< Value contained in the node */
};

template <typename T> class SparseMatrix {
private:
  /**
   * @brief Pointer to the head node (Row: 0 / Column: 0)
   */
  Node<T> *head{nullptr};

  int row_size;
  int col_size;

  /**
   * @brief Boolean flag determining if the destructor should display the amount
   * of deleted nodes
   */
  bool showDeleteNode{false};

public:
  /**
   * @brief Class constructor. Validates the given values.
   * @param r Number of rows.
   * @param c Number of columns.
   * @throws std::invalid_argument If the matrix dimensions are invalid.
   */
  SparseMatrix(int r, int c) {
    if (r < 1 || c < 1) {
      throw std::invalid_argument("invalid matrix size");
    }

    row_size = r;
    col_size = c;

    // Creation of the main Node (0,0)
    head = new Node<T>{nullptr, nullptr, 0, 0, T{}};
    Node<T> *current = head;

    // Create sentinels in row 0
    for (int i{1}; i < col_size + 1; i++) {
      current->right = new Node<T>{nullptr, nullptr, 0, i, T{}};
      current = current->right;
      // Circularity for empty columns
      current->down = current;
      // The last sentinel points to head to maintain circularity
      if (i == col_size)
        current->right = head;
    }

    current = head;

    // Create sentinels in column 0
    for (int i{1}; i < row_size + 1; i++) {
      current->down = new Node<T>{nullptr, nullptr, i, 0, T{}};
      current = current->down;
      // Circularity for empty rows
      current->right = current;
      // The last sentinel points to head to maintain circularity
      if (i == row_size)
        current->down = head;
    }
  }

  ~SparseMatrix() {
    Node<T> *current_line = head;
    int cont{0};

    for (int i = 1; i <= row_size + 1; i++) {
      // Delete all elements in the row, except the first one
      while (current_line->right != current_line) {
        Node<T> *aux = current_line->right;
        current_line->right = aux->right;
        cont++;
        delete aux;
      }

      // Last element
      if (i == row_size + 1) {
        cont++;
        delete current_line;
        if (showDeleteNode)
          std::cout << "Removed: " << cont << " nodes" << std::endl;
        return;
      }

      // Save the next row
      Node<T> *aux = current_line->down;
      // Remove the first element
      cont++;
      delete current_line;
      // Move to the next row
      current_line = aux;
    }
  }

  /**
   * @brief Insertion method. Validates the given coordinates.
   * @param r Row index.
   * @param c Column index.
   * @param value Value to be inserted.
   * @throws std::out_of_range If the indices are out of the matrix bounds.
   */
  void insert(int r, int c, const T &value) {
    if (r > row_size || r < 1 || c > col_size || c < 1) {
      throw std::out_of_range("matrix index out of range");
    }

    Node<T> *back = nullptr;
    Node<T> *front = nullptr;
    Node<T> *sent = head;

    // VERTICAL CONTEXT
    while (sent->col != c) {
      sent = sent->right;
    }
    back = sent;

    while (back->down != sent && back->down->row < r) {
      back = back->down;
    }
    front = back->down;

    if (back->down->row == r) {
      if (value != T{}) {
        back->down->value = value;
        return;
      }
    } else {
      if (value == T{})
        return;
    }

    if (value != T{}) {
      back->down = new Node<T>{nullptr, front, r, c, value};
    }

    Node<T> *ref = back->down;

    if (value == T{}) {
      back->down = front->down;
    }

    sent = head;

    while (sent->row != r) {
      sent = sent->down;
    }
    back = sent;

    while (back->right != sent && back->right->col < c) {
      back = back->right;
    }
    front = back->right;

    if (value == T{}) {
      back->right = front->right;
      delete ref;
      return;
    }

    back->right = ref;
    ref->right = front;
  }

  /**
   * @brief Get method to retrieve a value from the matrix.
   * @param r Row index.
   * @param c Column index.
   * @return The value at the specified coordinates. Returns default T{} if
   * empty.
   * @throws std::out_of_range If the indices are out of the matrix bounds.
   */
  T get(int r, int c) const {
    if (r > row_size || r < 1 || c > col_size || c < 1) {
      throw std::out_of_range("matrix index out of range");
    }

    Node<T> *current = head;

    while (current->col != c) {
      current = current->right;
    }

    while (current->row < r && current->down->row != 0) {
      current = current->down;
    }

    if (current->row == r) {
      return current->value;
    } else {
      return T{};
    }
  }

  /**
   * @brief Prints the full matrix layout to standard output.
   */
  void print() const {
    for (int i{1}; i <= row_size; i++) {
      for (int y{1}; y <= col_size; y++) {
        std::cout << get(i, y);
        if (y <= col_size)
          std::cout << " ";
      }
      std::cout << std::endl;
    }
  }

  /**
   * @brief Retrieves the total number of rows.
   * @return Row count.
   */
  int rowSize() const { return row_size; }

  /**
   * @brief Retrieves the total number of columns.
   * @return Column count.
   */
  int colSize() const { return col_size; }

  /**
   * @brief Sets the visibility for the deleted nodes count output.
   * @param val Boolean state for the showDeleteNode flag.
   */
  void setShowDeleteNode(bool val) { this->showDeleteNode = val; }
};

#endif
