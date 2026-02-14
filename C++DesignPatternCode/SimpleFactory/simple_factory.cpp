#include <iostream>

// 人造恶魔果实父类 - 人造恶魔果实
class AbstractSmile
{
public:
    /*
        因为我们要实现的是多态
        多态是要父类指针指向子类对象
        当我们要析构这个对象时，就需要使用： delete 父类指针
        如果我们不提供父类的虚析构函数，当我们执行delete时，释放的是子类对象的父类拥有的数据，子类独有的东西不会被析构
    */
    virtual ~AbstractSmile() = default;
    virtual void transform() = 0;
    virtual void ability() = 0;
};

// 人造恶魔果实子类：人造恶魔果实· 绵羊形态
class SheepSmile : public AbstractSmile
{
public:
    ~SheepSmile() override = default;
    void transform()
    {
        std::cout << "变成人兽 -- 山羊人形态..." << std::endl;
    }
    void ability()
    {
        std::cout << "将手臂变成绵羊角的招式 -- 巨羊角" << std::endl;
    }
};

// 人造恶魔果实子类：人造恶魔果实· 狮子形态
class LionSmile : public AbstractSmile
{
public:
    ~LionSmile() override = default;
    void transform() override
    {
        std::cout << "变成人兽 -- 狮子人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "火遁· 豪火球之术..." << std::endl;
    }
};

// 人造恶魔果实子类：人造恶魔果实· 蝙蝠形态
class BatSmile : public AbstractSmile
{
public:
    ~BatSmile() override = default;
    void transform() override
    {
        std::cout << "变成人兽 -- 蝙蝠人形态..." << std::endl;
    }
    void ability() override
    {
        std::cout << "声纳引箭之万剑归宗..." << std::endl;
    }
};

// 定义工厂类
// 简单工厂模式中，工厂类只有一个
enum class Type:char{Sheep,Lion,Bat};

class AbstractFactory
{
public:
    AbstractSmile* createSmile(Type type)
    {
        AbstractSmile* ptr = nullptr;
        switch (type)
        {
        case Type::Sheep:
            ptr = new SheepSmile();
            break;
        case Type::Lion:
            ptr = new LionSmile();
            break;
        case Type::Bat:
            ptr = new BatSmile();
            break;
        default:
            std::cout<<"输入值非法！"<<std::endl;
            break;
        }
        return ptr;
    }
};

int main()
{
    AbstractFactory* factory = new AbstractFactory();
    AbstractSmile* obj = factory->createSmile(Type::Lion);
    obj->transform();
    obj->ability();

    // 释放资源
    delete obj;
    delete factory;

    return 0;
}