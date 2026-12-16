/*
 * Program: Representing a Sparse Matrix using Arrays (C++)
 *
 * What I understand about a sparse matrix:
 *   A sparse matrix is a matrix in which most of the elements are zero.
 *   Storing all the zeros in a normal 2D array wastes memory, so instead
 *   I store only the NON-ZERO elements.
 *
 * Method used: Triplet (3-column) representation
 *   I use a 2D array called "sparse" with 3 columns:
 *       column 0 -> row index of the element
 *       column 1 -> column index of the element
 *       column 2 -> value of the element
 *
 *   Row 0 of this array is a HEADER row that stores:
 *       sparse[0][0] = total number of rows in the original matrix
 *       sparse[0][1] = total number of columns in the original matrix
 *       sparse[0][2] = total number of non-zero elements
 *
 *   Row 1 onwards stores one non-zero element per row, in row-major order.
 *
 * Example: the matrix
 *       0 0 3
 *       4 0 0
 *       0 5 0
 *   becomes
 *       3 3 3     <- header (3 rows, 3 columns, 3 non-zero values)
 *       0 2 3
 *       1 0 4
 *       2 1 5
 *
 * A matrix is normally called sparse when the number of non-zero elements
 * is less than half of the total number of elements.
 */

#include <iostream>
using namespace std;

#define MAX 10                      // maximum rows and columns allowed
#define MAX_TERMS (MAX * MAX + 1)   // worst case: every element non-zero + header

/* Convert a normal matrix into its triplet form.
 * I go through every element and, whenever I find a non-zero value, I store
 * its row, column and value in the next free row of the sparse array. */
void convertToSparse(int matrix[MAX][MAX], int rows, int cols,
                     int sparse[MAX_TERMS][3]) {
    int k = 1;                      // row 0 is reserved for the header

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = matrix[i][j];
                k++;
            }
        }
    }

    // fill in the header row now that I know how many non-zero values there are
    sparse[0][0] = rows;
    sparse[0][1] = cols;
    sparse[0][2] = k - 1;
}

/* Print the matrix in its normal form (with zeros) */
void displayMatrix(int matrix[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

/* Print the sparse (triplet) representation */
void displaySparse(int sparse[MAX_TERMS][3]) {
    int terms = sparse[0][2];       // number of non-zero elements

    cout << "Row\tCol\tValue" << endl;
    cout << sparse[0][0] << "\t" << sparse[0][1] << "\t" << sparse[0][2]
         << "\t<- header (rows, columns, non-zero count)" << endl;

    for (int i = 1; i <= terms; i++) {
        cout << sparse[i][0] << "\t" << sparse[i][1] << "\t"
             << sparse[i][2] << endl;
    }
}

int main() {
    int matrix[MAX][MAX];           // the original matrix
    int sparse[MAX_TERMS][3];       // the triplet representation
    int rows, cols;

    cout << "Enter number of rows (max " << MAX << "): ";
    cin >> rows;
    cout << "Enter number of columns (max " << MAX << "): ";
    cin >> cols;

    // validate the size so I do not go outside the array
    if (rows < 1 || rows > MAX || cols < 1 || cols > MAX) {
        cout << "Invalid size. Rows and columns must be between 1 and "
             << MAX << "." << endl;
        return 1;
    }

    cout << "Enter the " << rows * cols << " elements of the matrix:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    cout << "\nOriginal matrix:" << endl;
    displayMatrix(matrix, rows, cols);

    convertToSparse(matrix, rows, cols, sparse);

    cout << "\nSparse matrix (triplet representation):" << endl;
    displaySparse(sparse);

    // compare the memory used by the two representations
    int nonZero = sparse[0][2];
    int normalSize = rows * cols;               // elements stored normally
    int sparseSize = (nonZero + 1) * 3;         // elements stored in triplet form

    cout << "\nNon-zero elements : " << nonZero << " out of " << normalSize << endl;
    cout << "Normal storage    : " << normalSize << " integers" << endl;
    cout << "Sparse storage    : " << sparseSize << " integers" << endl;

    if (nonZero < normalSize / 2.0) {
        cout << "This matrix is sparse, so the triplet form saves space." << endl;
    } else {
        cout << "This matrix is NOT sparse, so the triplet form does not save space." << endl;
    }

    return 0;
}