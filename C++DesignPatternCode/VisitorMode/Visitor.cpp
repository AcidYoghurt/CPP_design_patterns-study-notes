#include <cstdlib>
#include <iostream>
#include <list>
#include <vector>

#include "include/Member.h"
#include "include/Visitor.h"
using namespace std;

void MaleMember::accept(AbstractAction* action)
{
    action->maleDoing(this);
}

void FemaleMember::accept(AbstractAction* action)
{
    action->femalDoing(this);
}

void Anger::maleDoing(MaleMember* male)
{
    cout << "我是草帽海贼团的" << male->getName() << endl;
    fight();
}

void Anger::femalDoing(FemaleMember* female)
{
    cout << "我是草帽海贼团的" << female->getName() << endl;
    warning();
}

void Anger::warning()
{
    cout << "大家块逃，我快顶不住了, 不要管我!!!" << endl;
}

void Anger::fight()
{
    cout << "只要还活着就得跟这家伙血战到底!!!" << endl;
}

void Horror::maleDoing(MaleMember* male)
{
    cout << "我是草帽海贼团的" << male->getName() << endl;
    thinking();
}

void Horror::femalDoing(FemaleMember* female)
{
    cout << "我是草帽海贼团的" << female->getName() << endl;
    help();
}

void Horror::help()
{
    cout << "这个大熊太厉害, 太可怕了, 快救救我。。。" << endl;
}

void Horror::thinking()
{
    cout << "得辅助同伴们一块攻击这个家伙, 不然根本打不过呀!!!" << endl;
}


CaoMaoTeam::CaoMaoTeam()
{
    m_actions.push_back(new Anger);     // 状态0，愤怒
    m_actions.push_back(new Horror);    // 状态1，恐惧
}

void CaoMaoTeam::add(AbstractMember* member)
{
    m_members.push_back(member);
}

void CaoMaoTeam::remove(AbstractMember* member)
{
    m_members.remove(member);
}

void CaoMaoTeam::display()
{
    for (const auto& item : m_members)
    {
        int index = rand() % 2; // 两个状态随机取一个
        item->accept(m_actions[index]);
    }
}

CaoMaoTeam::~CaoMaoTeam()
{
    for (const auto& item : m_members)
    {
        delete item;
    }
    for (const auto& item : m_actions)
    {
        delete item;
    }
}
