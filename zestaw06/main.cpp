#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "mydeque.hpp"

template <typename T>
std::string shown(const MyDeque<T>& Q) {
    std::ostringstream out;
    std::streambuf *old = std::cout.rdbuf(out.rdbuf());
    Q.display();
    std::cout.rdbuf(old);
    return out.str();
}

template <typename T>
std::string shown_reversed(const MyDeque<T>& Q) {
    std::ostringstream out;
    std::streambuf *old = std::cout.rdbuf(out.rdbuf());
    Q.display_reversed();
    std::cout.rdbuf(old);
    return out.str();
}

void check(MyDeque<int>& Q, const std::vector<int>& expected) {
    std::string forward, backward;
    for (std::size_t i = 0; i < expected.size(); ++i) {
        forward += std::to_string(expected[i]) + " ";
        backward = std::to_string(expected[i]) + " " + backward;
    }
    assert(shown(Q) == forward + "\n");
    assert(shown_reversed(Q) == backward + "\n");
    assert(Q.size() == expected.size());
    assert(Q.empty() == expected.empty());
    assert(Q.full() == (expected.size() == Q.max_size()));
    for (std::size_t i = 0; i < expected.size(); ++i) {
        assert(Q[i] == expected[i]);
    }
    if (!expected.empty()) {
        assert(Q.front() == expected.front());
        assert(Q.back() == expected.back());
    }
}

void test_new_deque() {
    MyDeque<int> Q(4);
    assert(Q.empty());
    assert(!Q.full());
    assert(Q.size() == 0);
    assert(Q.max_size() == 4);
    check(Q, std::vector<int>());

    MyDeque<int> D;
    assert(D.max_size() == 10);
    assert(D.empty());
}

void test_example_from_lesson() {
    MyDeque<int> Q(4);
    Q.push_back(11);
    Q.push_back(22);
    check(Q, std::vector<int>{11, 22});
    Q.push_front(33);
    check(Q, std::vector<int>{33, 11, 22});
    Q.push_front(44);
    assert(Q.full());
    check(Q, std::vector<int>{44, 33, 11, 22});
}

void test_std_deque_example() {
    MyDeque<int> Q(6);
    for (int item : {1, 3, 5}) {
        Q.push_front(item);
    }
    for (int item : {2, 4, 6}) {
        Q.push_back(item);
    }
    check(Q, std::vector<int>{5, 3, 1, 2, 4, 6});
    Q.front() = 55;
    Q.back() = 66;
    check(Q, std::vector<int>{55, 3, 1, 2, 4, 66});
    Q.clear();
    check(Q, std::vector<int>());
}

void test_pop() {
    MyDeque<int> Q(5);
    for (int i = 1; i <= 5; ++i) {
        Q.push_back(i);
    }
    Q.pop_front();
    check(Q, std::vector<int>{2, 3, 4, 5});
    Q.pop_back();
    check(Q, std::vector<int>{2, 3, 4});
    Q.pop_back();
    Q.pop_front();
    check(Q, std::vector<int>{3});
    Q.pop_front();
    check(Q, std::vector<int>());
    Q.push_front(7);
    Q.push_back(8);
    check(Q, std::vector<int>{7, 8});
}

void test_wrap_around() {
    MyDeque<int> Q(3);
    std::vector<int> expected;
    for (int i = 0; i < 20; ++i) {
        Q.push_back(i);
        expected.push_back(i);
        if (expected.size() == 3) {
            check(Q, expected);
            Q.pop_front();
            expected.erase(expected.begin());
        }
    }
    check(Q, expected);

    MyDeque<int> R(3);
    for (int i = 0; i < 20; ++i) {
        R.push_front(i);
        if (R.size() == 3) {
            check(R, std::vector<int>{i, i - 1, i - 2});
            R.pop_back();
        }
    }
    check(R, std::vector<int>{19, 18});
}

void test_clear() {
    MyDeque<int> Q(4);
    Q.push_front(1);
    Q.push_front(2);
    Q.clear();
    check(Q, std::vector<int>());
    Q.clear();
    for (int i = 0; i < 4; ++i) {
        Q.push_back(i);
    }
    check(Q, std::vector<int>{0, 1, 2, 3});
}

void test_copy() {
    MyDeque<int> Q(4);
    Q.push_back(1);
    Q.push_back(2);
    Q.push_front(0);

    MyDeque<int> K(Q);
    K.push_back(3);
    K.front() = 100;
    check(Q, std::vector<int>{0, 1, 2});
    check(K, std::vector<int>{100, 1, 2, 3});

    MyDeque<int> M(2);
    M.push_back(9);
    M = Q;
    assert(M.max_size() == 4);
    check(M, std::vector<int>{0, 1, 2});
    M.pop_front();
    M.push_back(5);
    M.push_back(6);
    check(M, std::vector<int>{1, 2, 5, 6});
    check(Q, std::vector<int>{0, 1, 2});

    M = M;
    check(M, std::vector<int>{1, 2, 5, 6});
}

void test_move() {
    MyDeque<int> Q(4);
    Q.push_back(1);
    Q.push_front(0);

    MyDeque<int> K(std::move(Q));
    check(K, std::vector<int>{0, 1});
    assert(K.max_size() == 4);
    assert(Q.empty());
    assert(Q.max_size() == 0);

    MyDeque<int> M(2);
    M.push_back(9);
    M = std::move(K);
    check(M, std::vector<int>{0, 1});
    assert(K.empty());
    assert(K.max_size() == 0);
    M.push_back(2);
    M.push_back(3);
    check(M, std::vector<int>{0, 1, 2, 3});

    MyDeque<int> E(3);
    E = std::move(M);
    check(E, std::vector<int>{0, 1, 2, 3});
}

void test_move_only_elements() {
    MyDeque<std::unique_ptr<int> > Q(3);
    Q.push_back(std::unique_ptr<int>(new int(2)));
    Q.push_front(std::unique_ptr<int>(new int(1)));
    Q.push_back(std::unique_ptr<int>(new int(3)));
    assert(Q.full());
    assert(*Q.front() == 1);
    assert(*Q[1] == 2);
    assert(*Q.back() == 3);
    Q.pop_front();
    Q.pop_back();
    assert(*Q.front() == 2);
}

void test_indexes() {
    MyDeque<int> Q(8);
    Q.push_front(20);
    Q.push_front(10);
    Q.push_back(30);
    check(Q, std::vector<int>{10, 20, 30});
    Q.insert(1, 15);
    check(Q, std::vector<int>{10, 15, 20, 30});
    Q.insert(0, 0);
    Q.insert(Q.size(), 40);
    check(Q, std::vector<int>{0, 10, 15, 20, 30, 40});
    int item = 25;
    Q.insert(4, item);
    check(Q, std::vector<int>{0, 10, 15, 20, 25, 30, 40});

    Q[3] = 21;
    const MyDeque<int>& C = Q;
    assert(C[3] == 21);
    assert(C.index(0) == 0);
    assert(C.index(25) == 4);
    assert(C.index(40) == 6);
    assert(C.index(99) == -1);

    Q.erase(0);
    check(Q, std::vector<int>{10, 15, 21, 25, 30, 40});
    Q.erase(2);
    check(Q, std::vector<int>{10, 15, 25, 30, 40});
    Q.erase(Q.size() - 1);
    check(Q, std::vector<int>{10, 15, 25, 30});
    Q.push_front(5);
    Q.push_back(35);
    check(Q, std::vector<int>{5, 10, 15, 25, 30, 35});

    MyDeque<int> one(1);
    one.insert(0, 7);
    assert(one.full());
    check(one, std::vector<int>{7});
    one.erase(0);
    check(one, std::vector<int>());
}

void test_strings() {
    MyDeque<std::string> Q(4);
    std::string word = "ma";
    Q.push_back(word);
    Q.push_front(std::string("ala"));
    Q.push_back("kota");
    assert(shown(Q) == "ala ma kota \n");
    assert(shown_reversed(Q) == "kota ma ala \n");
    assert(word == "ma");
    assert(Q.index("ma") == 1);
    assert(Q.index("psa") == -1);
    Q.insert(2, std::string("czarnego"));
    assert(shown(Q) == "ala ma czarnego kota \n");
    assert(Q.full());
}

void test_many_elements() {
    MyDeque<int> Q(100000);
    for (int i = 0; i < 100000; ++i) {
        Q.push_back(i);
    }
    assert(Q.full());
    for (int i = 0; i < 50000; ++i) {
        Q.pop_front();
    }
    for (int i = 0; i < 50000; ++i) {
        Q.push_back(100000 + i);
    }
    assert(Q.full());
    assert(Q.front() == 50000);
    assert(Q.back() == 149999);
    assert(Q[49999] == 99999);
    assert(Q[50000] == 100000);
}

int main() {
    test_new_deque();
    test_example_from_lesson();
    test_std_deque_example();
    test_pop();
    test_wrap_around();
    test_clear();
    test_copy();
    test_move();
    test_move_only_elements();
    test_indexes();
    test_strings();
    test_many_elements();

    MyDeque<int> Q(5);
    for (int i = 1; i <= 3; ++i) {
        Q.push_back(i);
    }
    Q.push_front(0);
    Q.display();
    Q.display_reversed();

    std::cout << "Wszystkie testy zakończone pomyślnie." << std::endl;
    return 0;
}
