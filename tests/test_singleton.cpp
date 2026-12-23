#include <cstdio>
#include <iostream>
#include <ostream>
#include <thread>
#include <vector>

#include <pans/singleton.hpp>

// int main()
// {
//     pans::Singleton::Instance().log("Hello Meyers Singleton.");
//     return 0;
// }

// class A
// {
// public:
//     void log(const std::string& msg)
//     {
//         std::cout << "[LOG]: " << msg << std::endl;
//     }
// private:
//     A() = default;
//     ~A() = default;

//     A(const A&) = delete;
//     A(A&&) = delete;
//     A& operator=(const A&) = delete;
//     A& operator=(A&&) = delete;

//     friend class pans::Singleton<A>;
// };

// using SA = pans::Singleton<A>;

// int main()
// {
//     SA::Instance().log("hello, meyers singleton.");
//     return 0;
// }

class A : public pans::Singleton<A>
{
    friend class pans::Singleton<A>;

public:
    void log(const std::string& msg)
    {
        std::cout << "[LOG]: " << msg << " data=" << m_data << std::endl;
    }
private:
    A()
    {
        std::puts("A::A() -- only once");
        m_data++;
    }
    ~A()
    {
        std::puts("A::~A() -- only once");
    }

private:
    int m_data{0};
};

int main()
{
    std::vector<std::thread> threads;
    threads.reserve(20);
    for(int i = 0; i < 20; ++i)
    {
        threads.emplace_back([](){
            A::Instance().log("hello, meyers singleton.");
        });
    }

    for(auto& thread : threads)
    {
        thread.join();
    }

    return 0;
}