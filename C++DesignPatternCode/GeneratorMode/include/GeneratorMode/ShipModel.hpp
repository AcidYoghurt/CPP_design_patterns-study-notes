#pragma once

#include <map>
#include <string>
#include <vector>

// 船模型
// 桑尼号
class SunnyShip
{
public:
    // 添加零件函数
    void addParts(std::string name);
    // 展示组件函数
    void showParts();
private:
    std::vector<std::string> m_parts;
};

// 梅利号
class MerryShip
{
public:
    // 组装函数
    void assemble(std::string name, std::string parts);
    // 展示组件函数
    void showParts();
private:
    std::map<std::string, std::string> m_patrs;
};
