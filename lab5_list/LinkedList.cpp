#include "LinkedList.h"

template<typename T> LinkedList<T>::LinkedList() : head(0), tail(0), sz(0) {}

template<typename T> LinkedList<T>::LinkedList(const T* arr, int n) : head(0), tail(0), sz(0) {
    for (int i = 0; i < n; ++i) 
        push_back(arr[i]);
}

template<typename T> LinkedList<T>::LinkedList(const LinkedList& other) : head(0), tail(0), sz(0) {
    for (const_iterator ci = other.begin(); ci != other.end(); ++ci) {
        push_back(*ci);
    }
}

template<typename T> LinkedList<T>::~LinkedList() {
    clear();
}

template<typename T> LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other) {
    if (this != &other) {
        LinkedList tmp(other);
        swap(tmp);
    }
    return *this;
}

template<typename T> int LinkedList<T>::size() const {
    return sz;
}

template<typename T> bool LinkedList<T>::isEmpty() const {
    return sz == 0;
}

template<typename T> void LinkedList<T>::swap(LinkedList& other) {
    ListNode<T>* h = head;
    head = other.head;
    other.head = h;

    ListNode<T>* t = tail;
    tail = other.tail;
    other.tail = t;

    int s = sz;
    sz = other.sz;
    other.sz = s;
}

template<typename T> void LinkedList<T>::clear() {
    while (head) {
        ListNode<T>* next = head->next;
        delete head;
        head = next;
    }
    tail = 0;
    sz = 0;
}

template<typename T> typename LinkedList<T>::iterator LinkedList<T>::begin() {
    return iterator(head, this);
}

template<typename T> typename LinkedList<T>::iterator LinkedList<T>::end() {
    return iterator(0, this);
}

template<typename T> typename LinkedList<T>::const_iterator LinkedList<T>::begin() const {
    return const_iterator(head, this);
}

template<typename T> typename LinkedList<T>::const_iterator LinkedList<T>::end() const {
    return const_iterator(0, this);
}

template<typename T> typename LinkedList<T>::const_iterator LinkedList<T>::cbegin() const {
    return const_iterator(head, this);
}

template<typename T> typename LinkedList<T>::const_iterator LinkedList<T>::cend() const {
    return const_iterator(0, this);
}

template<typename T> void LinkedList<T>::push_front(const T& value) {
    ListNode<T>* node = new ListNode<T>(value, 0, head);
    if (head) head->prev = node;
    else tail = node;
    head = node;
    ++sz;
}

template<typename T> void LinkedList<T>::push_back(const T& value) {
    ListNode<T>* node = new ListNode<T>(value, tail, 0);
    if (tail) tail->next = node;
    else head = node;
    tail = node;
    ++sz;
}

template<typename T> void LinkedList<T>::pop_front() {
    if (head) erase(iterator(head, this));
}

template<typename T> void LinkedList<T>::pop_back() {
    if (tail) erase(iterator(tail, this));
}

template<typename T> void LinkedList<T>::insert(int pos, const T& value) {
    if (pos <= 0) {
        push_front(value);
        return;
    }
    if (pos >= sz) {
        push_back(value);
        return;
    }

    ListNode<T>* cur = head;
    for (int i = 0; i < pos; ++i) cur = cur->next;

    ListNode<T>* node = new ListNode<T>(value, cur->prev, cur);
    cur->prev->next = node;
    cur->prev = node;
    ++sz;
}

template<typename T> bool LinkedList<T>::insert_after(const T& key, const T& value) {
    ListNode<T>* cur = head;
    while (cur && !(cur->data == key)) cur = cur->next;
    if (!cur) return false;

    ListNode<T>* node = new ListNode<T>(value, cur, cur->next);
    if (cur->next) cur->next->prev = node;
    else tail = node;

    cur->next = node;
    ++sz;
    return true;
}

template<typename T> typename LinkedList<T>::iterator LinkedList<T>::insert(iterator pos, const T& value) {
    if (pos.node == 0) {
        push_back(value);
        return iterator(tail, this);
    }

    ListNode<T>* cur = pos.node;
    ListNode<T>* node = new ListNode<T>(value, cur->prev, cur);

    if (cur->prev) cur->prev->next = node;
    else head = node;

    cur->prev = node;
    ++sz;
    return iterator(node, this);
}

template<typename T> bool LinkedList<T>::erase_at(int pos) {
    if (pos < 0 || pos >= sz) return false;

    ListNode<T>* cur = head;
    for (int i = 0; i < pos; ++i) cur = cur->next;

    erase(iterator(cur, this));
    return true;
}

template<typename T> bool LinkedList<T>::erase(const T& key) {
    for (ListNode<T>* cur = head; cur; cur = cur->next) {
        if (cur->data == key) {
            erase(iterator(cur, this));
            return true;
        }
    }
    return false;
}

template<typename T> typename LinkedList<T>::iterator LinkedList<T>::erase(iterator pos) {
    if (pos.node == 0 || pos.owner != this) return end();

    ListNode<T>* cur = pos.node;
    ListNode<T>* next = cur->next;

    if (cur->prev) cur->prev->next = cur->next;
    else head = cur->next;

    if (cur->next) cur->next->prev = cur->prev;
    else tail = cur->prev;

    delete cur;
    --sz;
    return iterator(next, this);
}

template<typename T> typename LinkedList<T>::iterator LinkedList<T>::erase(iterator first, iterator last) {
    while (first != last) first = erase(first);
    return first;
}

template<typename T> typename LinkedList<T>::iterator LinkedList<T>::find(const T& key) {
    for (ListNode<T>* cur = head; cur; cur = cur->next) {
        if (cur->data == key) return iterator(cur, this);
    }
    return iterator(0, this);
}

template<typename T> typename LinkedList<T>::const_iterator LinkedList<T>::find(const T& key) const {
    for (const ListNode<T>* cur = head; cur; cur = cur->next) {
        if (cur->data == key) return const_iterator(cur, this);
    }
    return const_iterator(0, this);
}

template<typename T> T& LinkedList<T>::operator[](int index) {
    ListNode<T>* cur = head;
    for (int i = 0; i < index && cur; ++i) cur = cur->next;
    if (!cur) cur = head;
    return cur->data;
}

template<typename T> const T& LinkedList<T>::operator[](int index) const {
    const ListNode<T>* cur = head;
    for (int i = 0; i < index && cur; ++i) cur = cur->next;
    if (!cur) cur = head;
    return cur->data;
}

template<typename T> T LinkedList<T>::max() const {
    if (isEmpty()) return T();
    const_iterator ci = begin();
    T result = *ci;
    ++ci;
    for (; ci != end(); ++ci) {
        if (result < *ci) result = *ci;
    }
    return result;
}

template<typename T> T LinkedList<T>::min() const {
    if (isEmpty()) return T();
    const_iterator ci = begin();
    T result = *ci;
    ++ci;
    for (; ci != end(); ++ci) {
        if (*ci < result) result = *ci;
    }
    return result;
}

template<typename T> void LinkedList<T>::sort() {
    if (sz < 2) return;

    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (ListNode<T>* cur = head; cur && cur->next; cur = cur->next) {
            if (cur->next->data < cur->data) {
                T tmp = cur->data;
                cur->data = cur->next->data;
                cur->next->data = tmp;
                swapped = true;
            }
        }
    }
}

template<typename T> bool LinkedList<T>::operator==(const LinkedList& other) const {
    if (sz != other.sz) return false;

    const_iterator a = begin();
    const_iterator b = other.begin();
    while (a != end()) {
        if (!(*a == *b)) return false;
        ++a;
        ++b;
    }
    return true;
}

template<typename T> bool LinkedList<T>::operator!=(const LinkedList& other) const {
    return !(*this == other);
}

template<typename T> LinkedList<T>& LinkedList<T>::operator+=(const LinkedList& other) {
    LinkedList tmp(other);
    for (const_iterator ci = tmp.begin(); ci != tmp.end(); ++ci) {
        push_back(*ci);
    }
    return *this;
}

template<typename T> LinkedList<T> LinkedList<T>::operator+(const LinkedList& other) const {
    LinkedList result(*this);
    result += other;
    return result;
}

#endif