#pragma once
#include <string>
using namespace std;

// 声明抽象的动作类
class AbstractAction;

// 抽象的成员类
class AbstractMember
{
public:
    AbstractMember(string name) : m_name(name){}
    virtual ~AbstractMember() {}

    // 得到当前成员的名字
    string getName()
    {
        return m_name;
    }
    // 当前成员对象接受了行为/动作类的访问
    virtual void accept(AbstractAction* action) = 0;
protected:
    string m_name;
};

// 男性成员
class MaleMember : public AbstractMember
{
public:
    using AbstractMember::AbstractMember;
    void accept(AbstractAction* action) override;
};

// 女性成员
class FemaleMember : public AbstractMember
{
public:
    using AbstractMember::AbstractMember;
    void accept(AbstractAction* action) override;
};
