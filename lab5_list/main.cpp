#include "LinkedList.h"

void printList(const char* name, const LinkedList<int>& list) {
    std::cout << name << " = " << list << std::endl;
}

int main() {
    std::cout << std::boolalpha;

    LinkedList<int> a;
    std::cout << "a.isEmpty(): " << a.isEmpty() << std::endl;
    std::cout << "a.size(): " << a.size() << std::endl;

    a.push_back(3);
    a.push_front(1);
    a.push_back(4);
    a.insert(1, 2);
    printList("after push/insert a", a);
    std::cout << "a.size(): " << a.size() << std::endl;
    std::cout << "a[0] a[1] a[2] a[3]: " << a[0] << " " << a[1] << " " << a[2] << " " << a[3] << std::endl;

    int idx1 = a.IndexOf(3);
    if (idx1 != -1) {
      std::cout << "a.find(3): " << idx1 << std::endl;
    } else {
      std::cout << "a.find(3): -1" << std::endl;
    }

    idx1 = a.IndexOf(10);
    if (idx1 != -1) {
      std::cout << "a.find(10): " << idx1 << std::endl;
    } else {
      std::cout << "a.find(10): -1" << std::endl;
    }

    std::cout << "a.insert_after(2, 25): " << a.insert_after(2, 25) << std::endl;
    printList("after insert_after", a);

    int arr[] = {5, 6, 7};
    LinkedList<int> b(arr, 3);
    printList("b from array", b);
    std::cout << "b.max(): " << b.max() << std::endl;
    std::cout << "b.min(): " << b.min() << std::endl;

    LinkedList<int> s;
    s.push_back(3);
    s.push_back(1);
    s.push_back(4);
    s.push_back(2);
    printList("before sort", s);
    s.sort();
    printList("after sort", s);

    LinkedList<int> c(a);
    std::cout << "c == a: " << (c == a) << std::endl;
    std::cout << "c != a: " << (c != a) << std::endl;

    LinkedList<int> sum;
    sum.push_back(10);
    LinkedList<int> d = a + sum;
    printList("a + sum", d);
    std::cout << "d.size(): " << d.size() << std::endl;

    d += b;
    printList("d += b", d);
    std::cout << "d.size(): " << d.size() << std::endl;

    d.erase(25);
    printList("after erase(25)", d);

    d.erase_at(0);
    printList("after erase_at(0)", d);
    d.pop_back();
    printList("after pop_back", d);
    d.pop_front();
    printList("after pop_front", d);

    LinkedList<int>::iterator it = d.begin();
    while (it != d.end() && *it != 3) ++it;
    if (it != d.end()) d.erase(it);
    printList("after erase(iterator on 3)", d);

    LinkedList<int> e;
    e.push_back(1);
    e.push_back(2);
    e.push_back(3);
    e.push_back(4);
    printList("before erase range", e);
    e.erase(e.begin(), e.end());
    printList("after erase range", e);
    std::cout << "e.isEmpty(): " << e.isEmpty() << std::endl;

    LinkedList<int> g;
    g.push_back(10);
    g.push_back(20);
    LinkedList<int> h;
    h.push_back(1);
    printList("g before swap", g);
    printList("h before swap", h);
    g.swap(h);
    printList("g after swap", g);
    printList("h after swap", h);

    const LinkedList<int>& cf = s;
    int total = 0;
    for (LinkedList<int>::const_iterator ci = cf.begin(); ci != cf.end(); ++ci) {
        total += *ci;
    }
    std::cout << "sum via const_iterator: " << total << std::endl;

    int total2 = 0;
    for (LinkedList<int>::iterator mi = s.begin(); mi != s.end(); ++mi) {
        total2 += *mi;
    }
    std::cout << "sum via iterator: " << total2 << std::endl;

    std::cout << "h via operator<<: " << h << std::endl;

    LinkedList<int> fromConsole;
    std::cout << "enter: count then elements: ";
    std::cin >> fromConsole;
    std::cout << "operator>> result: " << fromConsole << std::endl;

    return 0;
}