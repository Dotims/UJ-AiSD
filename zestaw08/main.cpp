#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "myqueue.hpp"

template <typename T>
std::string shown(const MyQueue<T>& Q) {
    std::ostringstream out;
    std::streambuf *old = std::cout.rdbuf(out.rdbuf());
    Q.display();
    std::cout.rdbuf(old);
    return out.str();
}

void check(MyQueue<int>& Q, const std::vector<int>& expected) {
    std::string line;
    for (std::size_t i = 0; i < expected.size(); ++i) {
        line += std::to_string(expected[i]) + " ";
    }
    assert(shown(Q) == line + "\n");
    assert(Q.size() == expected.size());
    assert(Q.empty() == expected.empty());
    assert(Q.full() == (expected.size() == Q.max_size()));
    if (!expected.empty()) {
        assert(Q.front() == expected.front());
        assert(Q.back() == expected.back());
    }
}

void test_new_queue() {
    MyQueue<int> Q(4);
    assert(Q.empty());
    assert(!Q.full());
    assert(Q.size() == 0);
    assert(Q.max_size() == 4);
    check(Q, std::vector<int>());

    MyQueue<int> D;
    assert(D.max_size() == 10);
    assert(D.empty());
}

void test_std_queue_example() {
    MyQueue<int> Q(5);
    for (int item : {1, 2, 3, 5, 7}) {
        Q.push(item);
    }
    assert(Q.front() == 1);
    assert(Q.back() == 7);
    assert(Q.size() == 5);
    assert(Q.full());
    Q.front() = 11;
    Q.back() = 77;
    assert(Q.front() == 11);
    assert(Q.back() == 77);
    check(Q, std::vector<int>{11, 2, 3, 5, 77});

    std::vector<int> taken;
    while (!Q.empty()) {
        taken.push_back(Q.front());
        Q.pop();
    }
    std::vector<int> expected {11, 2, 3, 5, 77};
    assert(taken == expected);
    check(Q, std::vector<int>());
}

void test_fifo_order() {
    MyQueue<int> Q(3);
    Q.push(1);
    check(Q, std::vector<int>{1});
    Q.push(2);
    Q.push(3);
    check(Q, std::vector<int>{1, 2, 3});
    Q.pop();
    check(Q, std::vector<int>{2, 3});
    Q.push(4);
    check(Q, std::vector<int>{2, 3, 4});
    Q.pop();
    Q.pop();
    check(Q, std::vector<int>{4});
    Q.pop();
    check(Q, std::vector<int>());
    Q.push(5);
    check(Q, std::vector<int>{5});
}

void test_wrap_around() {
    MyQueue<int> Q(3);
    std::vector<int> expected;
    for (int i = 0; i < 20; ++i) {
        Q.push(i);
        expected.push_back(i);
        check(Q, expected);
        if (expected.size() == 3) {
            Q.pop();
            expected.erase(expected.begin());
            check(Q, expected);
        }
    }
    check(Q, std::vector<int>{18, 19});
}

void test_one_element() {
    MyQueue<int> Q(1);
    for (int i = 0; i < 5; ++i) {
        Q.push(i);
        assert(Q.full());
        check(Q, std::vector<int>{i});
        Q.pop();
        check(Q, std::vector<int>());
    }
}

void test_clear() {
    MyQueue<int> Q(4);
    Q.push(1);
    Q.push(2);
    Q.pop();
    Q.push(3);
    Q.clear();
    check(Q, std::vector<int>());
    Q.clear();
    for (int i = 0; i < 4; ++i) {
        Q.push(i);
    }
    check(Q, std::vector<int>{0, 1, 2, 3});
}

void test_copy() {
    MyQueue<int> Q(4);
    for (int i = 0; i < 4; ++i) {
        Q.push(i);
    }
    Q.pop();
    Q.pop();
    Q.push(4);
    Q.push(5);
    check(Q, std::vector<int>{2, 3, 4, 5});

    MyQueue<int> K(Q);
    check(K, std::vector<int>{2, 3, 4, 5});
    K.pop();
    K.push(6);
    K.front() = 30;
    check(K, std::vector<int>{30, 4, 5, 6});
    check(Q, std::vector<int>{2, 3, 4, 5});

    MyQueue<int> M(2);
    M.push(9);
    M = Q;
    assert(M.max_size() == 4);
    check(M, std::vector<int>{2, 3, 4, 5});
    M.pop();
    M.push(7);
    check(M, std::vector<int>{3, 4, 5, 7});
    check(Q, std::vector<int>{2, 3, 4, 5});

    M = M;
    check(M, std::vector<int>{3, 4, 5, 7});
}

void test_move() {
    MyQueue<int> Q(4);
    Q.push(1);
    Q.push(2);
    Q.pop();
    Q.push(3);

    MyQueue<int> K(std::move(Q));
    check(K, std::vector<int>{2, 3});
    assert(K.max_size() == 4);
    assert(Q.empty());
    assert(Q.max_size() == 0);

    MyQueue<int> M(2);
    M.push(9);
    M = std::move(K);
    check(M, std::vector<int>{2, 3});
    assert(K.empty());
    assert(K.max_size() == 0);
    M.push(4);
    M.push(5);
    check(M, std::vector<int>{2, 3, 4, 5});

    MyQueue<int> E(3);
    E = std::move(M);
    check(E, std::vector<int>{2, 3, 4, 5});
}

void test_move_only_elements() {
    MyQueue<std::unique_ptr<int> > Q(3);
    Q.push(std::unique_ptr<int>(new int(1)));
    Q.push(std::unique_ptr<int>(new int(2)));
    std::unique_ptr<int> p(new int(3));
    Q.push(std::move(p));
    assert(p == nullptr);
    assert(Q.full());
    assert(*Q.front() == 1);
    assert(*Q.back() == 3);
    Q.pop();
    assert(*Q.front() == 2);
    Q.push(std::unique_ptr<int>(new int(4)));
    assert(*Q.back() == 4);
    assert(Q.size() == 3);
}

void test_strings() {
    MyQueue<std::string> Q(3);
    std::string word = "ma";
    Q.push(std::string("ala"));
    Q.push(word);
    Q.push("kota");
    assert(word == "ma");
    assert(shown(Q) == "ala ma kota \n");
    assert(Q.full());
    Q.pop();
    Q.push(std::move(word));
    assert(shown(Q) == "ma kota ma \n");
}

void test_many_elements() {
    MyQueue<int> Q(100000);
    for (int i = 0; i < 100000; ++i) {
        Q.push(i);
    }
    assert(Q.full());
    for (int i = 0; i < 50000; ++i) {
        assert(Q.front() == i);
        Q.pop();
    }
    for (int i = 0; i < 50000; ++i) {
        Q.push(100000 + i);
    }
    assert(Q.full());
    assert(Q.front() == 50000);
    assert(Q.back() == 149999);
    for (int i = 50000; i < 150000; ++i) {
        assert(Q.front() == i);
        Q.pop();
    }
    assert(Q.empty());
}

int main() {
    test_new_queue();
    test_std_queue_example();
    test_fifo_order();
    test_wrap_around();
    test_one_element();
    test_clear();
    test_copy();
    test_move();
    test_move_only_elements();
    test_strings();
    test_many_elements();

    MyQueue<int> Q(5);
    for (int item : {1, 2, 3, 5, 7}) {
        Q.push(item);
    }
    Q.pop();
    Q.push(11);
    Q.display();

    std::cout << "Wszystkie testy zakończone pomyślnie." << std::endl;
    return 0;
}
