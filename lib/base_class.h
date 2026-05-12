#pragma once
#include<optional>
#include<cstdint>
#include<vector>
class Base {
public:
    Base() = default;
    virtual std::optional<int32_t> Read() = 0;
    virtual void Write(int32_t n) = 0;
    virtual void Right() = 0;
    virtual void RightN(int32_t n) = 0;
    virtual void Left() = 0;
    virtual void LeftN(int32_t n) = 0;
    virtual bool IsEnd() = 0;
    virtual void InStart() = 0;
    virtual void InEnd() = 0;
    virtual ~Base() = default;

};