#pragma once
#include <string>

// 定义一个链表节点
struct Node
{
    Node(std::string n) : name(n) {}
    std::string name;
    Node* next = nullptr;
    Node* prev = nullptr;
};
