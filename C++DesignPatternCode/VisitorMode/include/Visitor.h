#pragma once
#include <list>
#include <vector>

// 类声明
// 没有包含这两个类对应的头文件，目的是防止头文件重复包含。
class MaleMember;
class FemaleMember;
class AbstractMember;

// 抽象的动作类
class AbstractAction
{
public:
    virtual ~AbstractAction() {}

    /*
    * 这两个Doing()函数之所以参数是成员类的子类类型，
    * 是因为男性成员和女性成员对象所拥有的函数可以是不一样的（除了从父类继承，可能在子类内部也会定义一些只属于这个子类的成员函数），
    * 这样才更方便进行函数的调用。
    */
    // 访问男人
    // 男性成员的行为函数，所以需要访问一个男性成员的对象
    virtual void maleDoing(MaleMember* male) = 0;

    // 访问女人
    // 女性成员的行为函数，所以需要访问一个女性成员的对象
    virtual void femalDoing(FemaleMember* female) = 0;
};

// 动作类的具体实现——愤怒
class Anger : public AbstractAction
{
public:
    using AbstractAction::AbstractAction;
    void maleDoing(MaleMember* male) override;
    void femalDoing(FemaleMember* female) override;
    void warning();
    void fight();
};

// 动作类的具体实现——恐惧
class Horror : public AbstractAction
{
public:
    using AbstractAction::AbstractAction;
    void maleDoing(MaleMember* male) override;
    void femalDoing(FemaleMember* female) override;
    void help();
    void thinking();
};

// 草帽团
class CaoMaoTeam
{
public:
    CaoMaoTeam();
    void add(AbstractMember* member);
    void remove(AbstractMember* member);
    void display();
    ~CaoMaoTeam();
private:
    // 存储草帽团成员
    list<AbstractMember*> m_members;

    // 存储草帽团成员的两种行为状态
    vector<AbstractAction*> m_actions;
};
