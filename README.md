# SPARSE-MATRIX-ARITHMETIC-ENGINE

A matrix is a collection of elements arranged in rows and columns and is widely used in
mathematical calculations, computer science, engineering, and data processing. However, in
some matrices, most of the elements are zero. Such matrices are known as Sparse Matrices.
Storing all the elements of a sparse matrix requires more memory, even though a large
portion of the stored values are zero.
To overcome this problem, the 3-Tuple Representation is used, where only the non-zero
elements of the matrix are stored along with their corresponding row and column positions.
This helps reduce unnecessary memory usage and makes the storage of large matrices more
efficient.
This project, Sparse Matrix Arithmetic Engine, is implemented using the C programming
language and makes use of dynamically allocated arrays to store sparse matrices. It performs
three important matrix operations: addition, transpose, and multiplication directly on the
compressed 3-Tuple representation without converting the matrices back into their original
form.
The program also uses functions to carry out each operation separately, making the
implementation easier to understand and manage. By using this approach, the project
demonstrates how sparse matrix representation can help save memory and perform matrix
operations more efficiently, especially when dealing with large matrices containing mostly
zero elements.

AIM:
The aim of this project is to develop a Sparse Matrix Arithmetic Engine using 3-Tuple
Representation in C, which helps in storing and performing operations on matrices that
contain a large number of zero elements in a more efficient way. Instead of storing every
element, the program stores only the non-zero elements along with their row and column
positions using dynamically allocated arrays. It also aims to perform matrix addition,
transpose, and multiplication directly on the compressed representation, reducing
unnecessary memory usage and making matrix operations simpler and more efficient
The main objectives are:
• To understand and implement the 3-Tuple representation of sparse matrices.
• To reduce memory usage by storing only non-zero elements.
• To use dynamic memory allocation for efficient storage and memory management.
• To perform matrix addition, transpose, and multiplication using the compressed
format.
• To handle and display the results of matrix operations efficiently.
• To avoid unnecessary storage and computations involving zero elements.
