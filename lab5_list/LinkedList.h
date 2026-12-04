#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>

template<typename T>
struct ListNode {
    T data;
    ListNode* prev;
    ListNode* next;

    ListNode(const T& value, ListNode* p = 0, ListNode* n = 0)
        : data(value), prev(p), next(n) {}
};

template<typename T>
class LinkedList {
public:
    class iterator {
    public:
        ListNode<T>* node;
        LinkedList<T>* owner;

        iterator(ListNode<T>* n = 0, LinkedList<T>* o = 0)
            : node(n), owner(o) {}

        T& operator*() { return node->data; }
        T* operator->() { return &node->data; }

        iterator& operator++() {
            if (node) node = node->next;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        iterator& operator--() {
            if (node == 0) node = owner->tail;
            else node = node->prev;
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            return node == other.node && owner == other.owner;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        bool operator==(decltype(nullptr)) const { return node == 0; }
        bool operator!=(decltype(nullptr)) const { return node != 0; }
    };

    class const_iterator {
    public:
        const ListNode<T>* node;
        const LinkedList<T>* owner;

        const_iterator(const ListNode<T>* n = 0, const LinkedList<T>* o = 0)
            : node(n), owner(o) {}

        const_iterator(const iterator& other)
            : node(other.node), owner(other.owner) {}

        const T& operator*() const { return node->data; }
        const T* operator->() const { return &node->data; }

        const_iterator& operator++() {
            if (node) node = node->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        const_iterator& operator--() {
            if (node == 0) node = owner->tail;
            else node = node->prev;
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const const_iterator& other) const {
            return node == other.node && owner == other.owner;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }

        bool operator==(const iterator& other) const {
            return node == other.node && owner == other.owner;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        bool operator==(decltype(nullptr)) const { return node == 0; }
        bool operator!=(decltype(nullptr)) const { return node != 0; }
    };

private:
    ListNode<T>* head;
    ListNode<T>* tail;
    int sz;

    ListNode<T>* mergeSortRec(ListNode<T>* node);
    ListNode<T>* mergeRec(ListNode<T>* a, ListNode<T>* b);

public:
    LinkedList();
    LinkedList(const T* arr, int n);
    LinkedList(const LinkedList& other);
    ~LinkedList();

    LinkedList& operator=(const LinkedList& other);

    int size() const;
    bool isEmpty() const;
    void swap(LinkedList& other);
    void clear();

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;
    int IndexOf(const T& value) const;

    void push_front(const T& value);
    void push_back(const T& value);
    void pop_front();
    void pop_back();

    void insert(int pos, const T& value);
    bool insert_after(const T& key, const T& value);
    iterator insert(iterator pos, const T& value);

    bool erase_at(int pos);
    bool erase(const T& key);
    iterator erase(iterator pos);
    iterator erase(iterator first, iterator last);

    iterator find(const T& key);
    const_iterator find(const T& key) const;

    T& operator[](int index);
    const T& operator[](int index) const;

    T max() const;
    T min() const;
    void sort();

    bool operator==(const LinkedList& other) const;
    bool operator!=(const LinkedList& other) const;

    LinkedList& operator+=(const LinkedList& other);
    LinkedList operator+(const LinkedList& other) const;
    friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
        for (const_iterator ci = list.begin(); ci != list.end(); ++ci) {
            os << ' ' << *ci;
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, LinkedList& list) {
        int n;
        if (!(is >> n)) return is;
        list.clear();
        for (int i = 0; i < n; ++i) {
            T value;
            if (!(is >> value)) break;
            list.push_back(value);
        }
        return is;
    }
};

#include "LinkedList.cpp"

#endif