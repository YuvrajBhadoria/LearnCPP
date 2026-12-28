#include <iostream>
#include "matrix.hpp"

    Matrix::Matrix(Matrix&& other) noexcept
    : rows(other.rows),
      cols(other.cols),
      data(other.data)
    {
    other.rows = 0;
    other.cols = 0;
    other.data = nullptr;
    }

    void Matrix::init(int rows, int cols){
        this->rows = rows;
        this->cols = cols;
        this->data = new int[rows * cols];
    }

    int Matrix::get(int row, int col) const{
        return this->data[row * this->cols + col];
    }
    
    void Matrix::set(int row, int col,int value){
        this->data[row * this->cols + col] = value;
    }

    void Matrix::read(){
        for(int i =0 ; i < this->rows ; i++){
            for(int j =0 ; j< this->cols ; j++){
                int value;
                std::cin >> value; 
                set(i,j,value);
            }
        }
    }

    long long Matrix::sum() const {
        long long total = 0;
        for(int i = 0; i < this->rows; i++){
            for(int j = 0; j < this->cols; j++){
                total += get(i,j);
            }
        }
        return total;
    }

    Matrix Matrix::transpose() const {
        Matrix transposedMatrix;
        transposedMatrix.init(this->cols, this->rows);
        
        for(int i = 0; i < this->rows; i++){
            for(int j = 0; j < this->cols; j++){
                transposedMatrix.set(j, i, this->get(i, j));
            }
        }

        
        return transposedMatrix;
    }

    void Matrix::print() const{
        for(int i = 0; i < this->rows; i++){
            for(int j = 0; j < this->cols; j++){
                std::cout << get(i,j) << " ";
            }
            std::cout << std::endl;
        }
    }


    void Matrix::shutdown(){
        delete[] data;
        rows = 0;
        cols = 0;
        data = nullptr;
        return;
    }

