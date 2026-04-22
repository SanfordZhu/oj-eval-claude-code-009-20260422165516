#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

#include <cstddef>
#include <iterator>

namespace sjtu {

template <typename T>
class vector {
private:
    T *data_ = nullptr;
    size_t size_ = 0;
    size_t cap_ = 0;

    static T *allocate(size_t n) {
        if (n == 0) return nullptr;
        void *buf = ::operator new(n * sizeof(T));
        return static_cast<T *>(buf);
    }
    static void deallocate(T *p, size_t n) {
        if (!p) return;
        (void)n;
        ::operator delete(p);
    }
    void destroy_range(size_t l, size_t r) {
        for (size_t i = l; i < r; ++i) data_[i].~T();
    }
    void reallocate(size_t new_cap) {
        T *new_data = allocate(new_cap);
        for (size_t i = 0; i < size_; ++i) new (new_data + i) T(data_[i]);
        destroy_range(0, size_);
        deallocate(data_, cap_);
        data_ = new_data;
        cap_ = new_cap;
    }

public:
    class const_iterator;
    class iterator {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T *;
        using reference = T &;
        using iterator_category = std::output_iterator_tag;

    private:
        const vector<T> *owner = nullptr;
        size_t idx = 0;

    public:
        iterator() = default;
        iterator(const vector<T> *o, size_t i) : owner(o), idx(i) {}

        iterator operator+(const int &n) const { return iterator(owner, idx + static_cast<size_t>(n)); }
        iterator operator-(const int &n) const { return iterator(owner, idx - static_cast<size_t>(n)); }
        int operator-(const iterator &rhs) const {
            if (owner != rhs.owner) throw invalid_iterator();
            return static_cast<int>(idx) - static_cast<int>(rhs.idx);
        }
        iterator &operator+=(const int &n) { idx += static_cast<size_t>(n); return *this; }
        iterator &operator-=(const int &n) { idx -= static_cast<size_t>(n); return *this; }
        iterator operator++(int) { iterator tmp(*this); ++idx; return tmp; }
        iterator &operator++() { ++idx; return *this; }
        iterator operator--(int) { iterator tmp(*this); --idx; return tmp; }
        iterator &operator--() { --idx; return *this; }
        T &operator*() const { return const_cast<T &>(owner->at(idx)); }
        bool operator==(const iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
        bool operator==(const const_iterator &rhs) const { return rhs == *this; }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(rhs == *this); }
        friend class vector<T>;
    };

    class const_iterator {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = const T *;
        using reference = const T &;
        using iterator_category = std::output_iterator_tag;

    private:
        const vector<T> *owner = nullptr;
        size_t idx = 0;

    public:
        const_iterator() = default;
        const_iterator(const vector<T> *o, size_t i) : owner(o), idx(i) {}
        const_iterator(const iterator &it) : owner(it.owner), idx(it.idx) {}

        const_iterator operator+(const int &n) const { return const_iterator(owner, idx + static_cast<size_t>(n)); }
        const_iterator operator-(const int &n) const { return const_iterator(owner, idx - static_cast<size_t>(n)); }
        int operator-(const const_iterator &rhs) const {
            if (owner != rhs.owner) throw invalid_iterator();
            return static_cast<int>(idx) - static_cast<int>(rhs.idx);
        }
        const_iterator &operator+=(const int &n) { idx += static_cast<size_t>(n); return *this; }
        const_iterator &operator-=(const int &n) { idx -= static_cast<size_t>(n); return *this; }
        const_iterator operator++(int) { const_iterator tmp(*this); ++idx; return tmp; }
        const_iterator &operator++() { ++idx; return *this; }
        const_iterator operator--(int) { const_iterator tmp(*this); --idx; return tmp; }
        const_iterator &operator--() { --idx; return *this; }
        const T &operator*() const { return owner->at(idx); }
        bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
        bool operator==(const iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        friend class vector<T>;
    };

    vector() = default;

    vector(const vector &other) : data_(allocate(other.cap_)), size_(other.size_), cap_(other.cap_) {
        for (size_t i = 0; i < size_; ++i) new (data_ + i) T(other.data_[i]);
    }

    ~vector() {
        destroy_range(0, size_);
        deallocate(data_, cap_);
    }

    vector &operator=(const vector &other) {
        if (this == &other) return *this;
        T *new_data = allocate(other.cap_);
        for (size_t i = 0; i < other.size_; ++i) new (new_data + i) T(other.data_[i]);
        destroy_range(0, size_);
        deallocate(data_, cap_);
        data_ = new_data;
        size_ = other.size_;
        cap_ = other.cap_;
        return *this;
    }

    T &at(const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    const T &at(const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }

    T &operator[](const size_t &pos) { return at(pos); }
    const T &operator[](const size_t &pos) const { return at(pos); }

    const T &front() const {
        if (size_ == 0) throw container_is_empty();
        return data_[0];
    }

    const T &back() const {
        if (size_ == 0) throw container_is_empty();
        return data_[size_ - 1];
    }

    iterator begin() { return iterator(this, 0); }
    const_iterator begin() const { return const_iterator(this, 0); }
    const_iterator cbegin() const { return const_iterator(this, 0); }

    iterator end() { return iterator(this, size_); }
    const_iterator end() const { return const_iterator(this, size_); }
    const_iterator cend() const { return const_iterator(this, size_); }

    bool empty() const { return size_ == 0; }
    size_t size() const { return size_; }

    void clear() {
        destroy_range(0, size_);
        size_ = 0;
    }

    iterator insert(iterator pos, const T &value) {
        if (pos.owner != this) throw invalid_iterator();
        return insert(pos.idx, value);
    }

    iterator insert(const size_t &ind, const T &value) {
        if (ind > size_) throw index_out_of_bound();
        if (cap_ == 0) reallocate(1);
        else if (size_ == cap_) reallocate(cap_ << 1);
        for (size_t i = size_; i > ind; --i) {
            new (data_ + i) T(data_[i - 1]);
            data_[i - 1].~T();
        }
        new (data_ + ind) T(value);
        ++size_;
        return iterator(this, ind);
    }

    iterator erase(iterator pos) {
        if (pos.owner != this) throw invalid_iterator();
        return erase(pos.idx);
    }

    iterator erase(const size_t &ind) {
        if (ind >= size_) throw index_out_of_bound();
        data_[ind].~T();
        for (size_t i = ind; i + 1 < size_; ++i) {
            new (data_ + i) T(data_[i + 1]);
            data_[i + 1].~T();
        }
        --size_;
        return iterator(this, ind < size_ ? ind : size_);
    }

    void push_back(const T &value) {
        if (cap_ == 0) reallocate(1);
        else if (size_ == cap_) reallocate(cap_ << 1);
        new (data_ + size_) T(value);
        ++size_;
    }

    void pop_back() {
        if (size_ == 0) throw container_is_empty();
        data_[size_ - 1].~T();
        --size_;
    }
};

}  // namespace sjtu

#endif
