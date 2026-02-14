#include <iostream>
#include <list>
#include <map>

// 厨师哲普
class CookerZeff
{
public:
    void makeDSX()
    {
        std::cout << "开始烹饪地三鲜...";
    }
    void makeGBJD()
    {
        std::cout << "开始烹饪宫保鸡丁...";
    }
    void makeYXRS()
    {
        std::cout << "开始烹饪鱼香肉丝...";
    }
    void makeHSPG()
    {
        std::cout << "开始烹饪红烧排骨...";
    }
};

// 点餐的命令 - 抽象类
class AbstractCommand
{
public:
    // 在这个抽象类中关联了一个厨师对象，有了这个厨师对象就可以去执行对应的炒菜的动作了excute()
    AbstractCommand(CookerZeff* receiver) : m_cooker(receiver) {}
    virtual ~AbstractCommand() {}
    virtual void excute() = 0;      // 让厨师去炒菜
    virtual std::string name() = 0;
protected:
    CookerZeff* m_cooker = nullptr;
};

// 地三鲜的命令
class DSXCommand : public AbstractCommand
{
public:
    using AbstractCommand::AbstractCommand;
    void excute() override
    {
        m_cooker->makeDSX();
    }

    std::string name() override
    {
        return "地三鲜";
    }
};

// 鱼香肉丝的命令
class YXRSCommand : public AbstractCommand
{
public:
    using AbstractCommand::AbstractCommand;
    void excute() override
    {
        m_cooker->makeYXRS();
    }

    std::string name() override
    {
        return "鱼香肉丝";
    }
};

// 红烧排骨的命令
class HSPGCommand : public AbstractCommand
{
public:
    using AbstractCommand::AbstractCommand;
    void excute() override
    {
        m_cooker->makeHSPG();
    }

    std::string name() override
    {
        return "红烧排骨";
    }
};

// 服务器路飞 - 命令的调用者
class WaiterLuffy
{
public:
    // 下单
    void setOrder(int index, AbstractCommand* cmd)
    {
        std::cout << index << "号桌点了" << cmd->name() << std::endl;
        if (cmd->name() == "鱼香肉丝")
        {
            std::cout << "没有鱼了, 做不了鱼香肉丝, 点个别的菜吧..." << std::endl;
            return;
        }
        // 没找到该顾客
        if (m_cmdList.find(index) == m_cmdList.end())
        {
            std::list<AbstractCommand*> mylist{ cmd };
            m_cmdList.insert(make_pair(index, mylist));
        }
        else
        {
            m_cmdList[index].push_back(cmd);
        }
    }
    // 取消订单
    void cancelOrder(int index, AbstractCommand* cmd)
    {
        if (m_cmdList.find(index) != m_cmdList.end())
        {
            m_cmdList[index].remove(cmd);
            std::cout << index << "号桌, 撤销了" << cmd->name() << std::endl;
        }
    }
    // 结账
    void checkOut(int index)
    {
        std::cout << "第[" << index << "]号桌的顾客点的菜是: 【";
        for (const auto& item : m_cmdList[index])
        {
            std::cout << item->name();
            if (item != m_cmdList[index].back())
            {
                std::cout << ", ";
            }
        }
        std::cout << "】" << std::endl;
    }
    // 为几号桌上菜
    void notify(int index)
    {
        for (const auto& item : m_cmdList[index])
        {
            item->excute();
            std::cout << index << "号桌" << std::endl;
        }
    }
private:
    // 存储顾客的下单信息
    std::map<int, std::list<AbstractCommand*>> m_cmdList;
};

int main()
{
    CookerZeff* cooker = new CookerZeff;
    WaiterLuffy* luffy = new WaiterLuffy;

    YXRSCommand* yxrs = new YXRSCommand(cooker);
    DSXCommand* dsx = new DSXCommand(cooker);
    HSPGCommand* hspg = new HSPGCommand(cooker);

    std::cout << "=================== 开始点餐 ===================" << std::endl;
    luffy->setOrder(1, yxrs);
    luffy->setOrder(1, dsx);
    luffy->setOrder(1, hspg);
    luffy->setOrder(2, dsx);
    luffy->setOrder(2, hspg);
    std::cout << "=================== 撤销订单 ===================" << std::endl;
    luffy->cancelOrder(1, dsx);
    std::cout << "=================== 开始烹饪 ===================" << std::endl;
    luffy->notify(1);
    luffy->notify(2);
    std::cout << "=================== 结账 ===================" << std::endl;
    luffy->checkOut(1);
    luffy->checkOut(2);

    return 0;
}