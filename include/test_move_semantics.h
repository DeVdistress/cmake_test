#pragma once
// Please see https://ru.stackoverflow.com/questions/490753

#include <vector>
#include <string_view>
#include <iostream>
#include <cstring> // memcpy
#include <cstddef> // size_t

class TestMoveSemantic
{
public:
    TestMoveSemantic()
    {
        std::cout << "( default constructor ) was executed" << std::endl;
    }

    TestMoveSemantic(std::string_view buff) : buffSize(buff.size())
    {
        pBuff = new char[buffSize];
        std::memcpy(pBuff, buff.data(), buffSize);
        std::cout << "( constructor ) was executed" << std::endl;
    }

    ~TestMoveSemantic()
    { 
        destroy();
        std::cout << "( destructor ) was executed" << std::endl;
    }

    TestMoveSemantic(const TestMoveSemantic& other)
        : pBuff(nullptr)
        , buffSize(other.buffSize)
    {
        pBuff = new char[buffSize];
        std::memcpy(pBuff, other.pBuff, buffSize);
        std::cout << "( copy constructor ) was executed" << std::endl;
    }

    TestMoveSemantic& operator=(const TestMoveSemantic& other)
    {
        if (this != &other)
        {
            destroy();
            buffSize = other.buffSize;
            pBuff = new char[buffSize];
            std::memcpy(pBuff, other.pBuff, buffSize);
            std::cout << "( copy assignment operator ) was executed" << std::endl;
        }
        return *this;
    }

    TestMoveSemantic(TestMoveSemantic&& tmp) noexcept
        : pBuff(tmp.pBuff)
        , buffSize(tmp.buffSize)
    {
        tmp.pBuff = nullptr;
        tmp.buffSize = 0;
        std::cout << "( move constructor ) was executed" << std::endl;
    }

    TestMoveSemantic& operator=(TestMoveSemantic&& tmp) noexcept
    {
        if (this != &tmp)
        {
            destroy();
            buffSize = tmp.buffSize;
            pBuff = tmp.pBuff;
    
            tmp.pBuff = nullptr;
            tmp.buffSize = 0;
            std::cout << "( move assignment operator ) was executed" << std::endl;
        }
        return *this;
    }

    static TestMoveSemantic factory(std::string_view buff)
    {
        TestMoveSemantic retBuff(buff);
        std::cout << "( factory ) was executed" << std::endl;
        return retBuff;
    }

private:
    void destroy()
    {
        if (pBuff)
            delete[] pBuff, pBuff = nullptr;
        std::cout << "( destroy ) was executed" << std::endl;
    }

    char *pBuff = nullptr;
    size_t buffSize = 0;
};
