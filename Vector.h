#pragma once
#include <iostream>

template <typename T>
class Vector {
private:
    T* data;
    size_t sz;
    size_t capacity;

    void resize(size_t newCapacity) {
        T* newData = new T[newCapacity];
        for (size_t i = 0; i < sz; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    Vector() : data(nullptr), sz(0), capacity(0) {}

    Vector(size_t initialSize) : data(nullptr), sz(initialSize), capacity(initialSize) {
        if (initialSize > 0) {
            data = new T[initialSize];
            for (size_t i = 0; i < initialSize; ++i)
                data[i] = T();  // Default initialize
        }
    }

    ~Vector() {
        delete[] data;
    }

    Vector(const Vector& other) : sz(other.sz), capacity(other.capacity) {
        data = new T[capacity];
        for (size_t i = 0; i < sz; ++i)
            data[i] = other.data[i];
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            sz = other.sz;
            capacity = other.capacity;
            data = new T[capacity];
            for (size_t i = 0; i < sz; ++i)
                data[i] = other.data[i];
        }
        return *this;
    }

    void push_back(const T& value) {
        if (sz == capacity)
            resize(capacity == 0 ? 1 : capacity * 2);
        data[sz++] = value;
    }

    T& operator[](size_t index) {
        // TEMPORARILY REMOVE THROW FOR DEBUGGING
        // if (index >= sz) throw std::out_of_range("Index out of range");
        if (index >= sz) {
            std::cerr << "WARNING: Vector access out of bounds! index="
                      << index << ", size=" << sz << std::endl;
            static T dummy;
            return dummy;
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        // TEMPORARILY REMOVE THROW FOR DEBUGGING
        // if (index >= sz) throw std::out_of_range("Index out of range");
        if (index >= sz) {
            std::cerr << "WARNING: Vector access out of bounds (const)! index="
                      << index << ", size=" << sz << std::endl;
            static T dummy;
            return dummy;
        }
        return data[index];
    }

    size_t size() const { return sz; }

    bool empty() const { return sz == 0; }

    void clear() { sz = 0; }
};
