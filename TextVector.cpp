#include "Vector.hpp"  // 引入你的 Vector 类头文件
#include <iostream>
#include <string>
#include <cassert>   // 用于断言测试（验证逻辑正确性）

// 自定义测试类（验证复杂类型的构造/析构/移动语义）
class TestClass {
private:
    int _id;
    std::string _name;
public:
    // 构造函数
    TestClass(int id = 0, const std::string& name = "") : _id(id), _name(name) {
        std::cout << "TestClass 构造：id = " << _id << std::endl;
    }

    // 拷贝构造
    TestClass(const TestClass& other) : _id(other._id), _name(other._name) {
        std::cout << "TestClass 拷贝构造：id = " << _id << std::endl;
    }

    // 移动构造
    TestClass(TestClass&& other) noexcept : _id(other._id), _name(std::move(other._name)) {
        other._id = -1; // 标记为已移动
        std::cout << "TestClass 移动构造：id = " << _id << std::endl;
    }

    // 析构函数
    ~TestClass() {
        std::cout << "TestClass 析构：id = " << _id << std::endl;
    }

    // 赋值运算符（简化）
    TestClass& operator=(const TestClass& other) {
        if (this != &other) {
            _id = other._id;
            _name = other._name;
        }
        return *this;
    }

    // 重载 > 运算符（适配 sort 函数）
    bool operator>(const TestClass& other) const {
        return _id > other._id;
    }

    // 辅助函数：获取 id（用于测试）
    int get_id() const { return _id; }
};

// 测试函数：分模块测试 Vector 功能
void test_vector_basic() {
    std::cout << "==================== 1. 基础功能测试（int 类型） ====================" << std::endl;
    
    // 1. 默认构造
    Vector<int> vec1;
    assert(vec1.size() == 0 && vec1.capacity() == 0 && vec1.empty() == true);
    std::cout << "默认构造：size = " << vec1.size() << ", capacity = " << vec1.capacity() << std::endl;

    // 2. push_back 扩容测试（匹配 Vector 类的扩容逻辑：0→16）
    vec1.push_back(10);
    vec1.push_back(20);
    vec1.push_back(30);
    // 修正断言：capacity 是 16 而不是 4
    assert(vec1.size() == 3 && vec1.capacity() == 16);
    std::cout << "push_back 后：size = " << vec1.size() << ", capacity = " << vec1.capacity() << std::endl;

    // 3. 元素访问测试（[] 和 at）
    assert(vec1[0] == 10 && vec1[1] == 20 && vec1[2] == 30);
    assert(vec1.at(2) == 30);
    std::cout << "元素访问：vec1[0] = " << vec1[0] << ", vec1.at(2) = " << vec1.at(2) << std::endl;

    // 4. 越界测试（at 会抛异常，[] 不抛）
    try {
        vec1.at(3); // 索引 3 越界（size=3，有效索引 0-2）
    } catch (const std::out_of_range& e) {
        std::cout << "at 越界捕获异常：" << e.what() << std::endl;
    }

    // 5. pop_back 测试
    vec1.pop_back();
    assert(vec1.size() == 2 && vec1.capacity() == 16);
    std::cout << "pop_back 后：size = " << vec1.size() << ", capacity = " << vec1.capacity() << std::endl;

    // 6. reserve 手动扩容测试
    vec1.reserve(10);
    // reserve(10) 小于当前 capacity(16)，所以 capacity 不变
    assert(vec1.size() == 2 && vec1.capacity() == 16);
    std::cout << "reserve(10) 后：size = " << vec1.size() << ", capacity = " << vec1.capacity() << std::endl;

    // 补充：reserve 更大的值测试
    vec1.reserve(20);
    assert(vec1.size() == 2 && vec1.capacity() == 20);
    std::cout << "reserve(20) 后：size = " << vec1.size() << ", capacity = " << vec1.capacity() << std::endl;

    std::cout << std::endl;
}

void test_vector_copy() {
    std::cout << "==================== 2. 拷贝构造/赋值测试 ====================" << std::endl;
    
    // 1. 拷贝构造
    Vector<int> vec2;
    vec2.push_back(100);
    vec2.push_back(200);
    Vector<int> vec3(vec2); // 拷贝构造
    // 拷贝构造会继承 capacity，这里 capacity 是 16
    assert(vec3.size() == 2 && vec3.capacity() == 16 && vec3[0] == 100);
    std::cout << "拷贝构造：vec3.size() = " << vec3.size() << ", vec3[0] = " << vec3[0] << std::endl;

    // 2. 赋值运算符
    Vector<int> vec4;
    vec4 = vec2;
    assert(vec4.size() == 2 && vec4[1] == 200 && vec4.capacity() == 16);
    std::cout << "赋值运算符：vec4.size() = " << vec4.size() << ", vec4[1] = " << vec4[1] << std::endl;

    std::cout << std::endl;
}

void test_vector_insert_erase() {
    std::cout << "==================== 3. insert/erase 测试 ====================" << std::endl;
    
    Vector<int> vec5;
    vec5.push_back(1);
    vec5.push_back(3);
    vec5.push_back(4);

    // 测试 insert：在索引 1 插入 2
    vec5.insert(1, 2);
    assert(vec5.size() == 4 && vec5[1] == 2);
    std::cout << "insert 后：vec5[1] = " << vec5[1] << ", size = " << vec5.size() << std::endl;

    // 测试 erase：删除索引 3 的元素（值为 4）
    vec5.erase(3);
    assert(vec5.size() == 3 && vec5[2] == 3);
    std::cout << "erase 后：vec5[2] = " << vec5[2] << ", size = " << vec5.size() << std::endl;

    // 测试 insert 越界（抛异常）
    try {
        vec5.insert(10, 5);
    } catch (const std::out_of_range& e) {
        std::cout << "insert 越界捕获异常：" << e.what() << std::endl;
    }

    std::cout << std::endl;
}

void test_vector_complex_type() {
    std::cout << "==================== 4. 复杂类型（TestClass）测试 ====================" << std::endl;
    
    Vector<TestClass> vec6;
    vec6.push_back(TestClass(1, "test1"));
    vec6.push_back(TestClass(2, "test2"));
    std::cout << "vec6.size() = " << vec6.size() << ", capacity = " << vec6.capacity() << std::endl;

    // 验证元素正确性
    assert(vec6[0].get_id() == 1 && vec6[1].get_id() == 2);
    std::cout << "vec6[0].id = " << vec6[0].get_id() << ", vec6[1].id = " << vec6[1].get_id() << std::endl;

    // 扩容触发移动构造
    vec6.reserve(4);
    std::cout << "reserve(4) 后：vec6.size() = " << vec6.size() << std::endl;

    std::cout << std::endl;
}

void test_vector_sort() {
    std::cout << "==================== 5. sort 排序测试 ====================" << std::endl;
    
    Vector<int> vec7;
    vec7.push_back(5);
    vec7.push_back(2);
    vec7.push_back(8);
    vec7.push_back(1);

    // 排序（你的 sort 是降序）
    vec7.sort(vec7.begin(), vec7.end());
    assert(vec7[0] == 8 && vec7[1] == 5 && vec7[2] == 2 && vec7[3] == 1);
    std::cout << "排序后（降序）：";
    for (size_t i = 0; i < vec7.size(); ++i) {
        std::cout << vec7[i] << " ";
    }
    std::cout << std::endl;

    std::cout << std::endl;
}

int main() {
    // 执行所有测试
    test_vector_basic();
    test_vector_copy();
    test_vector_insert_erase();
    test_vector_complex_type();
    test_vector_sort();

    std::cout << "==================== 所有测试通过！ ====================" << std::endl;
    return 0;
}