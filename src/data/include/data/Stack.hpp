//
// Created by neo on 1/23/25.
//

#pragma once

#include <iostream>
#include <stdexcept>

namespace data {

    template<typename T, size_t Capacity>
    class Stack {
       private:
        T buffer[Capacity];
        int top = -1;

       public:
        void push(const T& value) {
            if (top >= static_cast<int>(Capacity) - 1) {
                throw std::overflow_error("Stack overflow: Cannot push to a full stack.");
            }
            buffer[++top] = value;
        }

        T pop() {
            if (top < 0) {
                throw std::underflow_error("Stack underflow: Cannot pop from an empty stack.");
            }
            return buffer[top--];
        }

        T peek() const {
            if (top < 0) {
                throw std::underflow_error("Stack is empty: Cannot peek.");
            }
            return buffer[top];
        }

        [[nodiscard]] bool IsEmpty() const { return top == -1; }

        [[nodiscard]] bool IsFull() const { return top == static_cast<int>(Capacity) - 1; }

        [[nodiscard]] size_t Size() const { return static_cast<size_t>(top + 1); }
    };

}  // namespace data
