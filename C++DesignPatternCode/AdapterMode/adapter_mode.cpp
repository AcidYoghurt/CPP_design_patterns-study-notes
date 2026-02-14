#include <iostream>
#include <ostream>
#include <string>

// 外国人抽象类
class Foreigner
{
public:
    // 忏悔函数
    // 不同国家的西方罪人需要使用不同的语言向大熊猫忏悔
    virtual std::string confession() = 0;

    // 获取结果函数
    // 当 适配器 翻译了熊猫的语言之后，需要通过void setResult(string msg)函数将信息传递给 外国人对象。
    void setResult(std::string msg)
    {
        std::cout << msg << std::endl;
    }
    virtual ~Foreigner() {}
};

// 美国人
class American : public Foreigner
{
public:
    std::string confession() override
    {
        return std::string("我是畜生, 我有罪!!!");
    }
};

// 法国人
class French : public Foreigner
{
public:
    std::string confession()
    {
        return std::string("我是强盗, 我该死!!!");
    }
};

// 大熊猫
class Panda
{
public:
    // 接收忏悔信息函数
    void recvMessage(std::string msg)
    {
        std::cout << msg << std::endl;
    }

    // 告诉西方人是否原谅他们
    std::string sendMessage()
    {
        return std::string("强盗、凶手、罪人是不可能被宽恕和原谅的！");
    }
};

// 抽象适配器类
class AbstractChopper
{
public:
    AbstractChopper(Panda* panda, Foreigner* foreigner) : m_panda(panda), m_foreigner(foreigner) {} // 依赖注入
    virtual void translateToPanda() = 0;
    virtual void translateToHuman() = 0;
    virtual ~AbstractChopper() {}
protected:
    Panda* m_panda = nullptr;
    Foreigner* m_foreigner = nullptr;
};

// 英语适配器，负责翻译：英语 <==> 熊猫语
class EnglishChopper : public AbstractChopper
{
public:
    // 继承构造函数（C++11之后的一个语法）
    using AbstractChopper::AbstractChopper;
    // 翻译：英语 ==> 熊猫语
    void translateToPanda() override
    {
        // 接收美国人消息（忏悔）
        std::string msg = m_foreigner->confession();
        // 翻译并将信息传递给熊猫对象
        m_panda->recvMessage("美国人说: " + msg);
    }
    // 翻译：熊猫语 ==> 英语
    void translateToHuman() override
    {
        // 接收熊猫的信息
        std::string msg = m_panda->sendMessage();
        // 翻译并将熊猫的话转发给美国人
        m_foreigner->setResult("熊猫说: 美国佬, " + msg);
    }
};

// 法语适配器，负责翻译：法语 <==> 熊猫语
class FrenchChopper : public AbstractChopper
{
public:
    // 继承构造函数（C++11之后的一个语法）
    using AbstractChopper::AbstractChopper;
    // 翻译：法语 ==> 熊猫语
    void translateToPanda() override
    {
        // 接收法国人消息（忏悔）
        std::string msg = m_foreigner->confession();
        // 翻译并将信息传递给熊猫对象
        m_panda->recvMessage("法国人说: " + msg);
    }
    // 翻译：熊猫语 ==> 法语
    void translateToHuman() override
    {
        // 接收熊猫的信息
        std::string msg = m_panda->sendMessage();
        // 翻译并将熊猫的话转发给法国人
        m_foreigner->setResult("熊猫说: 法国佬, " + msg);
    }
};

int main()
{
    // 构建一个熊猫对象
    Panda* panda = new Panda();

    // 美国人 <==> 熊猫
    Foreigner* human = new American;
    EnglishChopper* american_adaptation = new EnglishChopper(panda,human);
    american_adaptation->translateToPanda();
    american_adaptation->translateToHuman();
    delete human;
    delete american_adaptation;

    // 法国人 <==> 熊猫
    human = new French;
    FrenchChopper* french_adaptation = new FrenchChopper(panda,human);
    french_adaptation->translateToPanda();
    french_adaptation->translateToHuman();
    delete human;
    delete french_adaptation;

    delete panda;

    return 0;
}

