#ifndef SRC_HPP
#define SRC_HPP
#include <iostream>

struct Permutation { // 置换
    int* mapping; // 我觉得这里存啥你应该知道
    size_t size; // 上面那个数组的长度

    Permutation(size_t size) : size(size) {
        mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            mapping[i] = i;
        }
    }

    Permutation(const int* mapping, size_t size) : size(size) {
        this->mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            this->mapping[i] = mapping[i];
        }
    }

    Permutation(const Permutation& other) : size(other.size) {
        mapping = new int[size];
        for (size_t i = 0; i < size; ++i) {
            mapping[i] = other.mapping[i];
        }
    }

    Permutation& operator=(const Permutation& other) {
        if (this != &other) {
            int* new_mapping = new int[other.size];
            for (size_t i = 0; i < other.size; ++i) {
                new_mapping[i] = other.mapping[i];
            }
            delete[] mapping;
            mapping = new_mapping;
            size = other.size;
        }
        return *this;
    }

    ~Permutation() {
        delete[] mapping;
    }

    void apply(int* permutation) const {
        if (size == 0) return;
        int* temp = new int[size];
        for (size_t i = 0; i < size; ++i) {
            temp[i] = permutation[mapping[i]];
        }
        for (size_t i = 0; i < size; ++i) {
            permutation[i] = temp[i];
        }
        delete[] temp;
    }

    Permutation operator*(const Permutation& other) const {
        Permutation res(size);
        for (size_t i = 0; i < size; ++i) {
            res.mapping[i] = mapping[other.mapping[i]];
        }
        return res;
    }

    Permutation inverse() const {
        Permutation res(size);
        for (size_t i = 0; i < size; ++i) {
            res.mapping[mapping[i]] = i;
        }
        return res;
    }

    friend std::ostream& operator<<(std::ostream& os, const Permutation& p) {
        os << "[";
        for (size_t i = 0; i < p.size; ++i) {
            os << p.mapping[i];
            if (i < p.size - 1) {
                os << " ";
            }
        }
        os << "]";
        return os;
    }
};

struct Transposition { // 对换
    int a, b;

    Transposition() : a(0), b(0) {}

    Transposition(int a, int b) : a(a), b(b) {}

    void apply(int* permutation, size_t size) const {
        if (a >= 0 && (size_t)a < size && b >= 0 && (size_t)b < size) {
            int temp = permutation[a];
            permutation[a] = permutation[b];
            permutation[b] = temp;
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Transposition& t) {
        os << "{" << t.a << " " << t.b << "}";
        return os;
    }

    Permutation toPermutation(size_t size) const {
        Permutation p(size);
        if (a >= 0 && (size_t)a < size && b >= 0 && (size_t)b < size) {
            p.mapping[a] = b;
            p.mapping[b] = a;
        }
        return p;
    }
};

struct Cycle { // 轮换
    int* elements;
    size_t size;

    Cycle(const int* elements, size_t size) : size(size) {
        this->elements = new int[size];
        for (size_t i = 0; i < size; ++i) {
            this->elements[i] = elements[i];
        }
    }

    Cycle(const Cycle& other) : size(other.size) {
        elements = new int[size];
        for (size_t i = 0; i < size; ++i) {
            elements[i] = other.elements[i];
        }
    }

    Cycle& operator=(const Cycle& other) {
        if (this != &other) {
            int* new_elements = new int[other.size];
            for (size_t i = 0; i < other.size; ++i) {
                new_elements[i] = other.elements[i];
            }
            delete[] elements;
            elements = new_elements;
            size = other.size;
        }
        return *this;
    }

    ~Cycle() {
        delete[] elements;
    }

    void apply(int* permutation, size_t size) const {
        if (this->size <= 1) return;
        int first_val = permutation[elements[0]];
        for (size_t i = 0; i < this->size - 1; ++i) {
            permutation[elements[i]] = permutation[elements[i+1]];
        }
        permutation[elements[this->size - 1]] = first_val;
    }

    friend std::ostream& operator<<(std::ostream& os, const Cycle& c) {
        os << "{";
        for (size_t i = 0; i < c.size; ++i) {
            os << c.elements[i];
            if (i < c.size - 1) {
                os << " ";
            }
        }
        os << "}";
        return os;
    }

    Permutation toPermutation(size_t size) const {
        Permutation p(size);
        for (size_t i = 0; i < this->size; ++i) {
            p.mapping[elements[i]] = elements[(i + 1) % this->size];
        }
        return p;
    }
};

#endif
