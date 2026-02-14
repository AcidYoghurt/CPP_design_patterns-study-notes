#include <iostream>
#include <vector>

#include "IteratorMode/MyList.h"
#include "IteratorMode/Iterator.h"

int main()
{
    std::vector<std::string> nameList{
        "烬", "奎因", "杰克", "福兹·弗", "X·德雷克",
        "黑色玛利亚", "笹木", "润媞", "佩吉万",
        "一美", "二牙", "三鬼", "四鬼", "五鬼",
        "六鬼", "七鬼", "八茶", "九忍","十鬼"
    };
    MyList mylist;
    for (int i = 0; i < nameList.size(); ++i)
    {
        mylist.pushBack(nameList.at(i));
    }
    // 遍历
    Iterator* it = mylist.getIterator(true);
    std::cout << "检阅开始, 凯多: 同志们辛苦啦~~~~~" << std::endl;
    for (auto begin = it->first(); !it->isDone(); it->next())
    {
        std::cout << "   " << it->current()->name << "say: 为老大服务!!! " << std::endl;
    }
    std::cout << std::endl;
    delete it;
    return 0;
}
