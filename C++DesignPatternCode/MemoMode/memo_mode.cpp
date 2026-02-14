#include <iostream>
#include <map>
#include <string>
#include <vector>

// 历史备忘录类
class History
{
public:
    History(std::string msg) : m_msg(msg) {}

    std::string getHistory()
    {
        return m_msg;
    }
private:
    std::string m_msg;
};

// 鬼子
class Japanese
{
public:
    // 代表鬼子在我国犯下了某一个罪行，参数对应的就是相关的描述
    void setState(std::string msg)
    {
        m_msg = msg;
    }

    // 得到鬼子犯下的罪行的相关信息
    std::string getState()
    {
        return m_msg;
    }

    void beiDaddyDa()
    {
        std::cout << "脚盆鸡被兔子狠狠地揍了又揍, 终于承认了它们之前不承认的这些罪行: " << std::endl;
    }

    // 将鬼子的罪行封装成一个历史对象，并通过返回值传出
    History* saveHistory()
    {
        return new History(m_msg);
    }

    // 从一个历史对象中，读出相关的历史信息
    void getStateFromHistory(History* history)
    {
        m_msg = history->getHistory();
    }
private:
    std::string m_msg;
};

// 记录者
class Recorder
{
public:
    // 添加历史信息，并保存
    void addHistory(int index, History* history)
    {
        m_history.insert(std::make_pair(index, history));
    }

    // 从备份信息中得到想要的历史信息
    History* getHistory(int index)
    {
        if (m_history.find(index) != m_history.end())
        {
            return m_history[index];
        }
        return nullptr;
    }
private:
    // 记录 历史信息 的数据结构
    std::map<int, History*> m_history;
};

int main()
{
    // 事件的内容
    std::vector<std::string> msg{
        "不承认偷了中国的中医!!!",
        "不承认发动了侵华战争!!!",
        "不承认南京大屠杀!!!!",
        "不承认琉球群岛和钓鱼岛是中国的领土!!!",
        "不承认731部队的细菌和人体试验!!!",
        "不承认对我国妇女做出畜生行为!!!",
        "不承认从中国掠夺的数以亿计的资源和数以万计的文物!!!",
        "我干的龌龊事儿罄竹难书, 就是不承认......"
    };
    Japanese* japanese = new Japanese;
    Recorder* recorder = new Recorder;
    // 把小日本的罪行记录下来
    for (int i = 0; i < msg.size(); ++i)
    {
        // 事件主体 发生 【事件】
        japanese->setState(msg.at(i));      // 鬼子在我国犯下了某一个罪行
        History* history = japanese->saveHistory(); // 将鬼子的罪行封装成一个历史对象

        // 事件记录者 备份 事件的内容
        recorder->addHistory(i, history);
    }
    // 小日本被中国爸爸打
    japanese->beiDaddyDa();
    for (int i = 0; i < msg.size(); ++i)
    {
        japanese->getStateFromHistory(recorder->getHistory(i));
        std::cout << "  -- " << japanese->getState() << std::endl;
    }

    return 0;
}

