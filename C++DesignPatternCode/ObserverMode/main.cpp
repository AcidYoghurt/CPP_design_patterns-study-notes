#include "ObserverMode/NewsAgency.h"
#include "ObserverMode/Observer.h"

int main()
{
    // 发布者（新闻社）
    Morgans* ms = new Morgans;      // 摩根斯的新闻社
    Gossip* gossip = new Gossip;    // 八卦新闻社

    // 订阅者
    Dragon* dragon = new Dragon("蒙奇·D·龙", ms);              // 订阅 摩根斯的新闻社
    Shanks* shanks = new Shanks("香克斯", ms);                 // 订阅 摩根斯的新闻社
    Bartolomeo* barto = new Bartolomeo("巴托洛米奥", gossip);   // 订阅 八卦新闻社

    // 发布者发布消息
    ms->notify("蒙奇·D·路飞成为新世界的新的四皇之一, 赏金30亿贝里!!!");
    cout << "======================================" << endl;
    gossip->notify("女帝汉库克想要嫁给路飞, 给路飞生猴子, 哈哈哈...");

    delete ms;
    delete gossip;
    delete dragon;
    delete shanks;
    delete barto;

    return 0;
}
