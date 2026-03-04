#include <iostream>

template<  class T >
struct BiList {
  T val;
  BiList<T>* next;
  BiList<T>* prev;
};


template< class T >
BiList<T>* add(BiList<T>* prev, BiList<T>* next, const T& v) {
  BiList<T>* new_element = new BiList<T>{v, next, prev};
  if (prev) {
    prev->next = new_element;
  }
  if (next) {
    next->prev = new_element;
  }
  if (!prev) {
    BiList<T>* null_element = new BiList<T>{T{}, next, nullptr};
    new_element->prev = null_element;
  }
  return new_element;
}


template< class T >
size_t size(BiList<T>* h) {
  size_t c = 0;
  BiList<T>* start = h;
  while(h) {
    c+=h->val ? 1 : 0;
    h=h->next;
  }
  h = start->prev;
  while(h) {
    c+=h->val ? 1 : 0;
    h=h->prev;
  }
  return c;
}

template< class T >
void clear(BiList<T>* h) {
  BiList<T>* start = h;
  h=h->next;
  while(h) {
    BiList<T>* n = h->next;
    delete h;
    h = n;
  }
  h = start->prev;
  while(h) {
    BiList<T>* n = h->prev;
    delete h;
    h = n;
  }
}

template< class T >
void erase(BiList<T>* h) {
  if (h->next && h->prev) {
    h->prev->next = h->next; h->next->prev = h-> prev;
  }
  if (h->next && !h->prev) {
    h->next->prev = nullptr;
  }
  if (h->prev && !h->next) {
    h->prev->next = nullptr;
  }
  delete h;
}

template< class T, class F >
F traverse(F f, BiList<T>* h, BiList<T>* t) {
  for (; h != t; h = h->next) {
    f(h->val);
  }
  return f;
}

int main() {
  int* mass = new int[100];
  for(size_t i=0;i<100;i++) {
    mass[i] = i;
  }
  BiList<int>* nil = nullptr;
  BiList<int>* h = add(nil, nil, mass[0]);
  for (size_t i=1;i<100;i++) {
    BiList<int>* n = add(h, nil, mass[i]);
    h=n;
  }
  clear(h);
  delete[] mass;
}
