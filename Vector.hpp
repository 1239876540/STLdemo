#ifndef VECTOR_HPP  // 第一步：检查宏是否未定义
#define VECTOR_HPP  // 第二步：定义宏，锁定

#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <utility>
#include <iterator>
#include <string>

template <typename T>

class Vector
{
private:
    size_t _capacity = 0;
    size_t _size = 0;
    T* _data = nullptr;

public:
    
    explicit Vector(size_t num = 0){
        if (num > 0){
            reserve(num);
        }
        _size = num;
    }

    
    Vector(const Vector& other){
        reserve(other._capacity);
        for(size_t i = 0; i < other._size; ++i){
            new(_data + i) T(other._data[i]);
            
        }
        _size = other._size;
    }

    Vector(Vector&& other) noexcept: 
    _capacity(other._capacity), _size(other._size),   _data(other._data){
        other._data = nullptr;
        other._size = 0;
        other._capacity = 0;
    }

    ~Vector(){
        for(size_t i = 0; i < _size; ++i){
            _data[i].~T();
        }
        ::operator delete(_data);
        _data = nullptr;
    }

    template <typename U>
    void push_back(U&& a) {
        if(_size >= _capacity){
            size_t new_cap = (_capacity == 0) ? 16 : _capacity *  3 / 2;
            reserve(new_cap);
        }
        new(_data + _size) T(std::forward<U>(a));
        ++_size;
    }

    size_t size() const{
        return _size;
    }

    size_t capacity() const{
        return _capacity;
    }

    void pop_back(){
        if (empty()) {
            throw std::out_of_range("Vector为空，无法执行pop_back");
        }
        _size--;
    }

    T& operator[](size_t i){
        return _data[i];
    }
    
    
    Vector& operator=(const Vector& other) {
        if (this == &other) { // 防止自赋值
            return *this;
        }

        Vector temp(other);
        std::swap(this->_capacity, temp._capacity);
        std::swap(this->_size, temp._size);
        std::swap(this->_data, temp._data);
        
        return *this;
    }
    const T& operator[](size_t i) const{
        return _data[i];
    }

    T& at(size_t i) {
        if (i >= _size) {
            throw std::out_of_range(
                "Vector::at 下标越界：索引 = " + std::to_string(i) + 
                "，有效范围 = [0, " + std::to_string(_size - 1) + "]"
            );
        }
        return _data[i];
    }

    const T& at(size_t i) const {
        if (i >= _size) {
            throw std::out_of_range(
                "Vector::at 下标越界：索引 = " + std::to_string(i) + 
                "，有效范围 = [0, " + std::to_string(_size - 1) + "]"
            );
        }
        return _data[i];
    }

    void reserve(size_t n){
         if (n <= _capacity) {
            return;
        }
        T* new_data = static_cast<T*>(::operator new(n * sizeof(T)));

        if (_data != nullptr){
            for(size_t i = 0; i < _size; ++i){
                new (new_data + i) T(std::move(_data[i]));
                _data[i].~T();
            }
            ::operator delete(_data);
        }
        _data = new_data;
        _capacity = n;
    }

    template <typename U>
    void insert(size_t index, U&& a) {
        // 1. 越界检查（保持你的原有逻辑）
        if (index > _size) {
            std::cerr << "错误！插入位置越界！" << std::endl;
            return;
        }

        // 2. 扩容检查（逻辑不变）
        if (_size >= _capacity) {
            size_t new_cap = (_capacity == 0) ? 16 : _capacity * 3 / 2;
            reserve(new_cap);
        }

        // 3. 移动元素：从最后一个元素开始，向后挪一位（修复循环逻辑）
        // 循环从 _size 开始，到 index+1 结束，避免 i=index 时处理
        for (size_t i = _size; i > index; --i) {
            // 只有 i-1 < _size 时，_data[i-1] 是已构造的元素，移动后析构
            new(_data + i) T(std::move(_data[i - 1])); // 先构造新位置
            _data[i - 1].~T();                         // 析构原位置（已移动，安全）
        }

        // 4. 在 index 位置构造新元素
        new(_data + index) T(std::forward<U>(a));
        
        // 5. 更新元素个数
        ++_size;
    }

   void erase(size_t index) {
    if (empty()) {
        throw std::out_of_range("Vector::erase：容器为空，无法删除元素");
    }
    if (index >= _size) {
        throw std::out_of_range(
            "Vector删除越界，越界位置" + std::to_string(index)
        );
    }

    // 1. 析构要删除的元素（先析构，再移动，避免重复析构）
    _data[index].~T();

    // 2. 移动后续元素覆盖（修复：先移动，再析构原位置，而非先析构目标位置）
    for (size_t i = index; i < _size - 1; ++i) {
        new(_data + i) T(std::move(_data[i + 1])); // 移动构造覆盖
        _data[i + 1].~T();                         // 析构原位置元素
    }

    // 3. 无需额外析构最后一个元素（已在循环中处理）
    --_size;
    }
    
    void clear() {
        if (empty()) {return;}
        for(size_t i = 0; i < _size; ++i){
            _data[i].~T();
        }
        _size = 0;
    }

    bool empty() const{
        return _size == 0;
    }
    /*
    
    
    
        封装迭代器



    */

    //封装迭代器
    class iterator {
        public :
            using iterator_category = std::random_access_iterator_tag; 
            using value_type = T;
            using pointer = T*;
            using reference = T&;
            using difference_type = std::ptrdiff_t;                   // 两个迭代器的差值类型

            //构造函数
            explicit iterator(pointer ptr) : m_ptr(ptr){
            }

            reference operator*() const{    return *m_ptr; }
            
            pointer operator->() const{     return m_ptr;   }

            reference operator[](difference_type n) const{ return m_ptr[n];  }

            iterator& operator++(){
                ++m_ptr;
                return *this;
            }
            
            iterator operator++(int){
                iterator temp = *this;
                ++m_ptr;
                return temp;
            }

            iterator& operator--(){
                --m_ptr;
                return *this;
            }
            
            iterator operator--(int){
                iterator temp = *this;
                --m_ptr;
                return temp;
            }

            iterator operator+(difference_type n) const{
                return iterator(m_ptr + n);
            }

            iterator operator-(difference_type n) const{
                return iterator(m_ptr - n);
            }

            difference_type operator-(iterator& other) const{
                return m_ptr - other.m_ptr;
            }

            bool operator==(const iterator& other) const{
                return m_ptr == other.m_ptr;
            }
            bool operator!=(const iterator& other) const{
                return m_ptr != other.m_ptr;
            }
            bool operator<(const iterator& other) const{
                return m_ptr < other.m_ptr;
            }
            bool operator>(const iterator& other) const{
                return m_ptr > other.m_ptr;
            }

        private:
            pointer m_ptr{nullptr};
    };

    iterator begin(){ return iterator(_data);}
    iterator end(){ return iterator(_data + _size);}
    
    void sort(iterator begin, iterator end) {
        size_t length = end - begin; // 修正拼写错误
        if (length <= 1) return; // 空或单个元素，无需排序

        for (size_t i = 0; i < length - 1; ++i) {
            size_t max_index = i; // 记录最大值索引
            iterator current_it = begin + i; // 缓存当前迭代器，减少计算
            T max_val = *current_it; // 初始最大值为当前元素

            // 查找[i, length)区间内的最大值
            for (size_t j = i + 1; j < length; ++j) {
                iterator j_it = begin + j;
                if (*j_it > max_val) { // 改用比较运算符，适配自定义类型
                    max_val = *j_it;
                    max_index = j;
                }
            }

            if (max_index != i) {
                iterator max_it = begin + max_index;
                std::swap(*current_it, *max_it); 
            }
        }
    }
};

#endif
