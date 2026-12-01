#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "rpn.hpp"

void test_examples_from_lesson() {
    std::vector<std::string> input1 {"2", "3", "+", "6", "*"};
    assert(rpn(input1) == 30);
    std::vector<std::string> input2 {"6", "2", "/"};
    assert(rpn(input2) == 3);
    std::vector<std::string> input3 {"+4", "-2", "-"};
    assert(rpn(input3) == 6);
    std::vector<std::string> input4 {"-6", "+2", "/"};
    assert(rpn(input4) == -3);
}

void test_single_number() {
    std::vector<std::string> input1 {"42"};
    assert(rpn(input1) == 42);
    std::vector<std::string> input2 {"-7"};
    assert(rpn(input2) == -7);
    std::vector<std::string> input3 {"0"};
    assert(rpn(input3) == 0);
}

void test_operators() {
    std::vector<std::string> input1 {"10", "3", "+"};
    assert(rpn(input1) == 13);
    std::vector<std::string> input2 {"10", "3", "-"};
    assert(rpn(input2) == 7);
    std::vector<std::string> input3 {"10", "3", "*"};
    assert(rpn(input3) == 30);
    std::vector<std::string> input4 {"10", "3", "/"};
    assert(rpn(input4) == 3);
}

void test_order_of_arguments() {
    std::vector<std::string> input1 {"3", "10", "-"};
    assert(rpn(input1) == -7);
    std::vector<std::string> input2 {"3", "10", "/"};
    assert(rpn(input2) == 0);
    std::vector<std::string> input3 {"-7", "2", "/"};
    assert(rpn(input3) == -3);
    std::vector<std::string> input4 {"7", "-2", "-"};
    assert(rpn(input4) == 9);
}

void test_long_expressions() {
    std::vector<std::string> input1
        {"5", "1", "2", "+", "4", "*", "+", "3", "-"};
    assert(rpn(input1) == 14);
    std::vector<std::string> input2
        {"2", "7", "+", "3", "/", "14", "3", "-", "4", "*", "+", "2", "/"};
    assert(rpn(input2) == 23);
    std::vector<std::string> input3
        {"1", "2", "3", "4", "5", "*", "*", "*", "*"};
    assert(rpn(input3) == 120);
    std::vector<std::string> input4
        {"100", "20", "5", "/", "-", "-3", "*"};
    assert(rpn(input4) == -288);
}

void test_many_numbers() {
    std::vector<std::string> input {"0"};
    for (int i = 1; i <= 1000; ++i) {
        input.push_back(std::to_string(i));
        input.push_back("+");
    }
    assert(rpn(input) == 500500);
}

int main() {
    test_examples_from_lesson();
    test_single_number();
    test_operators();
    test_order_of_arguments();
    test_long_expressions();
    test_many_numbers();

    std::vector<std::string> input {"2", "3", "+", "6", "*"};
    std::cout << "2 3 + 6 * = " << rpn(input) << std::endl;

    std::cout << "Wszystkie testy zakończone pomyślnie." << std::endl;
    return 0;
}
