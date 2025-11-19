#pragma once
#include <unordered_map>
#include <vector>
#include <string>

class SymbolTable
{
private:
    // 用栈结构存储作用域，每个作用域是一个哈希表
    std::vector<std::unordered_map<std::string, int>> scopes;

public:
    SymbolTable()
    {
        // 初始化全局作用域
        scopes.emplace_back();
    }

    // 进入新作用域（如块语句）
    void enterScope()
    {
        scopes.emplace_back();
    }

    // 退出当前作用域
    void exitScope()
    {
        if (scopes.size() > 1)
        { // 至少保留全局作用域
            scopes.pop_back();
        }
    }

    // 添加变量（当前作用域）
    void addSymbol(const std::string &name, int value)
    {
        scopes.back()[name] = value;
    }

    // 查找变量（从当前作用域向外查找）
    bool findSymbol(const std::string &name, int &value)
    {
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it)
        {
            auto found = it->find(name);
            if (found != it->end())
            {
                value = found->second;
                return true;
            }
        }
        return false;
    }
};