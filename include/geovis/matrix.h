#ifndef __matrix
#define __matrix

#include <vector>

template <class T>
class basic_matrix: public std::vector< std::vector<T> > {
 public:
  basic_matrix(int cols_i,int rows_i);
  int cols() const;
  int rows() const;
 private:
  int m_rows;
  int m_cols;
};


template <class T>
basic_matrix<T>::basic_matrix(int cols_i,int rows_i) {
	m_rows= rows_i;
	m_cols= cols_i;
	resize(m_rows);
	for(int i=0;i<m_rows;i++)
	  operator[](i).resize(m_cols);
}

template <class T>
int basic_matrix<T>::cols() const {
  return m_cols;
}

template <class T>
int basic_matrix<T>::rows() const {
  return m_rows;
}

#endif

