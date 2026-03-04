#include <iostream>

template<  class T >
struct BiList {
  T val;
  BiList<T>* next;
  BiList<T>* prev;
  void clear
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
    new_element->prev = new BiList<T>{next, nullptr};
  }
  return new_element;
}


template< class T >
size_t size(BiList<T>* h) {
  size_t c = 0;
  while(h) {
    c+=h->val ? 1 : 0;
    h=h->next;
  }
  return c;
}

template< class T >
void clear(BiList<T>* h) {
  BiList<T>* start = h;
  h=h->next;
  while(h) {
    BiList<T>* n = h->next;
    delete h->val; delete h;
    h = n;
  }
  h = start->prev;
  while(h) {
    BiList<T>* n = h->prev;
    delete h->val; delete h;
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

