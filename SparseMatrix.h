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
struct Node {
    Node *right; /**< Pointer to the right element */
    Node *down;  /**< Pointer to the element below */

    int row;     /**< Row index */
    int col;     /**< Column index */

    double value; /**< Value contained in the node */
};

/**
 * @brief Declaration and implementation of the SparseMatrix class.
 */
class SparseMatrix {
private:
    /**
     * @brief Pointer to the head node (Row: 0 / Column: 0)
     */
    Node *head{nullptr};

    /**
     * @brief Boolean flag determining if the destructor should display the amount of deleted nodes
     */
    bool showDeleteNode{false};

    int row_s; /**< Number of rows in the matrix */
    int col_s; /**< Number of columns in the matrix */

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

        row_s = r;
        col_s = c;

        // Creation of the main Node (0,0)
        head = new Node{nullptr, nullptr, 0, 0, 0};
        Node *current = head;

        // Create sentinels in row 0
        for (int i{1}; i < col_s + 1; i++) {
            current->right = new Node{nullptr, nullptr, 0, i, 0};
            current = current->right;
            // Circularity for empty columns
            current->down = current;
            // The last sentinel points to head to maintain circularity
            if (i == col_s)
                current->right = head;
        }

        current = head;

        // Create sentinels in column 0
        for (int i{1}; i < row_s + 1; i++) {
            current->down = new Node{nullptr, nullptr, i, 0, 0};
            current = current->down;
            // Circularity for empty rows
            current->right = current;
            // The last sentinel points to head to maintain circularity
            if (i == row_s)
                current->down = head;
        }
    }

    /**
     * @brief Class destructor. Frees all allocated memory.
     */
    ~SparseMatrix() {
        Node *current_line = head;
        int cont{0};

        for (int i = 1; i <= row_s + 1; i++) {
            // Delete all elements in the row, except the first one
            while (current_line->right != current_line) {
                Node *aux = current_line->right;
                current_line->right = aux->right;
                cont++;
                delete aux;
            }

            // Last element
            if (i == row_s + 1) {
                cont++;
                delete current_line;
                if (showDeleteNode)
                    std::cout << "Removed: " << cont << " nodes" << std::endl;
                return;
            }

            // Save the next row
            Node *aux = current_line->down;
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
    void insert(int r, int c, double value) {
        if (r > row_s || r < 1 || c > col_s || c < 1) {
            throw std::out_of_range("matrix index out of range");
        }

        Node *back = nullptr;
        Node *front = nullptr;
        Node *sent = head;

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
            if (value != 0) {
                back->down->value = value;
                return;
            }
        } else {
            if (value == 0)
                return;
        }

        if (value != 0) {
            back->down = new Node{nullptr, front, r, c, value};
        }

        // HORIZONTAL CONTEXT
        Node *ref = back->down;

        if (value == 0) {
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

        if (value == 0) {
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
     * @return The value at the specified coordinates. Returns 0 if empty.
     * @throws std::out_of_range If the indices are out of the matrix bounds.
     */
    double get(int r, int c) {
        if (r > row_s || r < 1 || c > col_s || c < 1) {
            throw std::out_of_range("matrix index out of range");
        }

        Node *current = head;

        while (current->col != c) {
            current = current->right;
        }

        while (current->row < r && current->down->row != 0) {
            current = current->down;
        }

        if (current->row == r) {
            return current->value;
        } else {
            return 0;
        }
    }

    /**
     * @brief Prints the full matrix layout to standard output.
     */
    void print() {
        for (int i{1}; i <= row_s; i++) {
            for (int y{1}; y <= col_s; y++) {
                std::cout << get(i, y);
                if (y <= col_s)
                    std::cout << " ";
            }
            std::cout << std::endl;
        }
    }

    /**
     * @brief Retrieves the total number of rows.
     * @return Row count.
     */
    int rowSize() {
        return row_s;
    }

    /**
     * @brief Retrieves the total number of columns.
     * @return Column count.
     */
    int colSize() {
        return col_s;
    }

    /**
     * @brief Sets the visibility for the deleted nodes count output.
     * @param val Boolean state for the showDeleteNode flag.
     */
    void setShowDeleteNode(bool val) {
        this->showDeleteNode = val;
    }
};

#endif
