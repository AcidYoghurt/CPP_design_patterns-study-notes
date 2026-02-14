#include <iostream>

// 人造恶魔果实父类 - 人造恶魔果实
class AbstractSmile
{
public:
    virtual void transform() = 0;
    virtual void ability() = 0;

    /*
    因为我们要实现的是多态
    多态是要父类指针指向子类对象
    当我们要析构这个对象时，就需要使用： delete 父类指针
    如果我们不提供父类的虚析构函数，当我们执行delete时，释放的是子类对象的父类拥有的数据，子类独有的东西不会被析构
*/
    virtual ~AbstractSmile() = default;
};

// 人造恶魔果实子类：人造恶魔果实· 绵羊形态
class SheepSmile : public AbstractSmile
{
public:
    void transform()
    {
        std::cout << "变成人兽 -- 山羊人形态..." << std::endl;
    }
    void ability()
    {
        std::cout << "将手臂变成绵羊角的招式 -- 巨羊角" << std::endl;
    }
    ~SheepSmile() override = default;
};

// 人造恶魔果实子类：人造恶魔果实· 狮子形态
class LionSmile : public AbstractSmile
{
public:
    void transform() override
    {
        std::cout << "变成人兽 -- 狮子人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "火遁· 豪火球之术..." << std::endl;
    }
    ~LionSmile() override = default;
};

// 人造恶魔果实子类：人造恶魔果实· 蝙蝠形态
class BatSmile : public AbstractSmile
{
public:
    void transform() override
    {
        std::cout << "变成人兽 -- 蝙蝠人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "声纳引箭之万剑归宗..." << std::endl;
    }
    ~BatSmile() override = default;
};

// 工厂父类
class AbstractFactory
{
public:
    virtual AbstractSmile* createSmile() = 0;
    virtual ~AbstractFactory() = default;
};

// 工厂子类：绵羊恶魔果实工厂
class SheepFactory : public AbstractFactory
{
    AbstractSmile* createSmile() override
    {
       return new SheepSmile();
    }
    ~SheepFactory() override = default;
};

// 工厂子类：狮子恶魔果实工厂
class LionFactory : public AbstractFactory
{
    AbstractSmile* createSmile() override
    {
        return new LionSmile();
    }
    ~LionFactory() override = default;
};

// 工厂子类：蝙蝠恶魔果实工厂
class BatFactory : public AbstractFactory
{
    AbstractSmile* createSmile() override
    {
        return new BatSmile();
    }
    ~BatFactory() override = default;
};

int main()
{
    AbstractFactory* factory = new SheepFactory();
    AbstractSmile* smile = factory->createSmile();
    smile->transform();
    smile->ability();

    // 释放资源
    delete smile;
    delete factory;

    return 0;
}
