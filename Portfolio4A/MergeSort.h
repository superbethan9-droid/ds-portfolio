#ifndef MERGESORT_H
#define MERGESORT_H
#include <vector>
#include <cstddef>


//merges the two sorted sections into 1 sorted section
template <typename T>
void merge(std::vector<T>& data, std::size_t left,
	   std::size_t mid, std::size_t right) {
  std::vector<T> temp;
  std::size_t i=left;
  std::size_t j=mid+1;
  while (i <= mid&& j<= right) {
    if (data[j] < data[i]) {
      temp.push_back(data[j++]);
    } else {
      temp.push_back(data[i++]);
    }
  }
  //copy remaining elements from the left section
  while (i<= mid) {
    temp.push_back(data[i++]);
  }

  //copy remaining elements from the right section
  while (j<= right) {
    temp.push_back(data[j++]);
  }
  //copy the sorted elemts back into the original vector
  for (std::size_t k =0; k<temp.size(); ++k) {
    data[left +k] = temp[k];
  }
}

//recursively divides the vector into smaller sections
template <typename T>
void mergeSortHelper(std::vector<T>& data,
		     std::size_t left, std::size_t right) {
  if (left >= right) {
    return;
  }
  std::size_t mid=left + (right-left)/2;
  mergeSortHelper(data, left, mid);
  mergeSortHelper(data, mid + 1, right);
  merge(data, left, mid, right);
}

//sorts a vector using merge sort
template <typename T>
void mergeSort(std::vector<T>& data) {
  if (data.size() < 2) {
    return;
  }
  mergeSortHelper(data, 0, data.size() -1);
}

#endif
