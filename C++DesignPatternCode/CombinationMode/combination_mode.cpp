#include <iostream>
#include <list>
#include <string>
#include <vector>

// 抽象节点
// 草帽大船团中有若干个番队，这个抽象类对应的就是以船为单位的一个团队（一艘船就是一个节点）
class AbstractTeam
{
public:
    // 构造函数，设置当前船队的名字
    AbstractTeam(std::string name) :m_name(name) {}

    // 虚析构函数
    virtual ~AbstractTeam() {}

    // 获取当前船队的名字
    std::string getName()
    {
        return m_name;
    }

    // 设置父节点
    void setParent(AbstractTeam* node)
    {
        m_parent = node;
    }

    // 得到父节点
    AbstractTeam* getParent()
    {
        return m_parent;
    }

    // 给当前船队添加一个子船队节点
    virtual void add(AbstractTeam* node) {}

    // 给当前船队删除一个子船队节点
    virtual void remove(AbstractTeam* node) {}

    // 判断当前船队是否有子节点
    virtual bool hasChild()
    {
        return false;
    }

    // 当前船队和敌人战斗
    virtual void fight() = 0;

    // 显示当前船队的信息
    virtual void display() = 0;

protected:
    std::string m_name;
    AbstractTeam* m_parent = nullptr;
};

// 叶子节点
// 叶子节点对应的番队由于没有子节点，所以在其对应的类中就不需要重写父类的add(AbstractTeam* node)和remove(AbstractTeam* node)方法
class LeafTeam : public AbstractTeam
{
public:
    // 使用父类的构造函数
    using AbstractTeam::AbstractTeam;

    // 重写析构函数
    ~LeafTeam() override
    {
        std::cout << "我是" << m_parent->getName() << "下属的" << m_name  << ", 战斗已经结束, 拜拜..." << std::endl;
    }

    // 当前船队和敌人战斗
    void fight() override
    {
        std::cout << m_parent->getName() + m_name + "与黑胡子的船员进行近距离肉搏战..." << std::endl;
    }

    // 显示当前船队的信息
    void display() override
    {
        std::cout << "我是" << m_parent->getName() << "下属的" << m_name << std::endl;
    }
};

// 管理者节点，拥有子节点
class ManagerTeam : public AbstractTeam
{
public:
    // 使用父类的构造函数
    using AbstractTeam::AbstractTeam;

    // 重写析构函数
    ~ManagerTeam() override
    {
        for (auto child : m_children)
        {
            delete child;
        }
        std::cout << "我是【" << m_name << "】战斗结束, 拜拜..." << std::endl;
    }

    // 当前船队和敌人战斗
    void fight() override
    {
        std::cout << m_name + "和黑胡子的恶魔果实能力者战斗!!!" << std::endl;
    }

    // 添加子节点（把当前番队的子节点存储到list中）
    void add(AbstractTeam* node) override
    {
        auto it = std::find(m_children.begin(),m_children.end(),node);
        if (it!=m_children.end())
            std::cout << "该节点已是该父节点的子节点！跳过添加";
        else
        {
            node->setParent(this);
            m_children.push_back(node);
        }
    }

    // 移除子节点（把某一个子节点从当前番队的list中删除）
    void remove(AbstractTeam* node) override
    {
        auto it = std::find(m_children.begin(),m_children.end(),node);
        if (it!=m_children.end())
        {
            node->setParent(nullptr);
            m_children.remove(node);
        }
        else
            std::cout<<"找不到该子节点！跳过移除"<<std::endl;
    }

    // 判断有没有子节点
    bool hasChild() override
    {
        return !m_children.empty();
    }

    // 获取子节点列表
    std::list<AbstractTeam*> getChildren()
    {
        return m_children;
    }

    // 显示当前船队的信息（遍历list容器中的节点）
    void display() override
    {
        std::string info = std::string();
        for (const auto item : m_children)
        {
            // 判断该元素是不是最后一个
            if (item == m_children.back())
            {
                info += item->getName();
            }
            else
            {
                // 优先级: + > +=
                info += item->getName() + ", ";
            }
        }
        std::cout << m_name + "的船队是【" << info << "】" << std::endl;
    }
private:
    std::list<AbstractTeam*> m_children;
};


// 主程序部分
// 和黑胡子战斗
void fighting()
{
    // 根节点
    ManagerTeam* root = new ManagerTeam("草帽海贼团");

    // 为根节点添加子节点
    std::vector<std::string> nameList = {
        "俊美海贼团", "巴托俱乐部", "八宝水军", "艾迪欧海贼团",
        "咚塔塔海贼团", "巨兵海贼团", "约塔玛利亚大船团"
    };
    for (int i = 0; i < nameList.size(); ++i)
    {
        // 管理者节点
        ManagerTeam* child = new ManagerTeam(nameList.at(i));
        root->add(child);

        // 给最后一个番队添加子船队
        if (i == nameList.size() - 1)
        {
            for (int j = 0; j < 9; ++j)
            {
                LeafTeam* leaf = new LeafTeam("第" + std::to_string(j + 1) + "番队");
                child->add(leaf);
                leaf->fight();
                leaf->display();
            }
        }

        child->fight();
        child->display();
    }
    root->fight();
    root->display();

    std::cout << "================ 战斗结束 ================" << std::endl;
    delete root;   // 自动递归释放所有节点
}

int main()
{
    fighting();
    return 0;
}
