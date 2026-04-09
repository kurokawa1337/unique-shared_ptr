#include <iostream>
#include <string>

class TestClass {
private:
    std::string name;
public:
    TestClass(const std::string& n) : name(n) {
        std::cout << "[+] Створено об'єкт: " << name << std::endl;
    }
    ~TestClass() {
        std::cout << "[-] Знищено об'єкт: " << name << std::endl;
    }
    void doSomething() {
        std::cout << "    Об'єкт '" << name << "' виконує дію." << std::endl;
    }
};

template <typename T>
class UniquePtr {
private:
    T* ptr;

public:
    explicit UniquePtr(T* p = nullptr) : ptr(p) {}

    ~UniquePtr() {
        delete ptr;
    }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept : ptr(other.ptr) {
        other.ptr = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }

    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }

    T* get() const { return ptr; }
    
    T* release() {
        T* temp = ptr;
        ptr = nullptr;
        return temp;
    }

    void reset(T* p = nullptr) {
        delete ptr;
        ptr = p;
    }
};

template <typename T>
class SharedPtr {
private:
    T* ptr;
    size_t* ref_count;

    void cleanup() {
        if (ref_count) {
            (*ref_count)--;
            if (*ref_count == 0) {
                delete ptr;
                delete ref_count;
            }
        }
    }

public:
    explicit SharedPtr(T* p = nullptr) : ptr(p), ref_count(nullptr) {
        if (p) {
            ref_count = new size_t(1);
        }
    }

    ~SharedPtr() {
        cleanup();
    }

    SharedPtr(const SharedPtr& other) : ptr(other.ptr), ref_count(other.ref_count) {
        if (ref_count) {
            (*ref_count)++;
        }
    }

    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            cleanup();
            ptr = other.ptr;
            ref_count = other.ref_count;
            if (ref_count) {
                (*ref_count)++;
            }
        }
        return *this;
    }

    SharedPtr(SharedPtr&& other) noexcept : ptr(other.ptr), ref_count(other.ref_count) {
        other.ptr = nullptr;
        other.ref_count = nullptr;
    }

    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            cleanup();
            ptr = other.ptr;
            ref_count = other.ref_count;
            other.ptr = nullptr;
            other.ref_count = nullptr;
        }
        return *this;
    }

    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }

    T* get() const { return ptr; }
    size_t use_count() const { return ref_count ? *ref_count : 0; }

    void reset(T* p = nullptr) {
        cleanup();
        ptr = p;
        ref_count = p ? new size_t(1) : nullptr;
    }
};

int main() {
    std::cout << "--- Тестування UniquePtr ---" << std::endl;
    {
        UniquePtr<TestClass> uPtr1(new TestClass("Unique1"));
        uPtr1->doSomething();

        UniquePtr<TestClass> uPtr3 = std::move(uPtr1);
        std::cout << "Після переміщення (uPtr1 -> uPtr3):" << std::endl;
        if (!uPtr1.get()) std::cout << "    uPtr1 тепер порожній." << std::endl;
        uPtr3->doSomething();
    }
    std::cout << std::endl;

    std::cout << "--- Тестування SharedPtr ---" << std::endl;
    {
        SharedPtr<TestClass> sPtr1(new TestClass("Shared1"));
        std::cout << "Лічильник посилань sPtr1: " << sPtr1.use_count() << std::endl;

        {
            SharedPtr<TestClass> sPtr2 = sPtr1;
            std::cout << "Створено sPtr2 (копія sPtr1)." << std::endl;
            std::cout << "Лічильник посилань sPtr1: " << sPtr1.use_count() << std::endl;
            sPtr2->doSomething();
        }
        
        std::cout << "sPtr2 вийшов за область видимості." << std::endl;
        std::cout << "Лічильник посилань sPtr1: " << sPtr1.use_count() << std::endl;
    }

    return 0;
}