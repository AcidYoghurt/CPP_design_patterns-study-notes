#include "MediatorMode/Mediator.h"
#include "MediatorMode/Country.h"
using namespace std;

/*
 * 基类，抽象的中介机构
*/
// 基类的成员添加函数
void MediatorOrg::addMember(Country* country)
{
    m_countryMap.insert(make_pair(country->getName(), country));
}

/*
 * 世界政府
*/
// 在子类中重写发表声明的函数
void WorldGovt::declare(string msg, Country* country, string name)
{
    if (m_countryMap.find(name) != m_countryMap.end())
    {
        string str = msg + "【来自: " + country->getName() + "】";
        m_countryMap[name]->setMessage(str);
    }
}

/*
 * 革命军
*/
// 在子类中重写发表声明的函数
void GeMingArmy::declare(string msg, Country* country, string name)
{
    string str = msg + "【来自: " + country->getName() + "】";
    for (const auto& item : m_countryMap)
    {
        if (item.second->getName() == name)
        {
            item.second->setMessage(str);
            break;
        }
    }
}
