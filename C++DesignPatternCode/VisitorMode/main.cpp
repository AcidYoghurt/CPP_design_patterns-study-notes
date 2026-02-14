#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "include/Member.h"
#include "include/Visitor.h"

int main()
{
    std::vector<std::string> male_names{
        "路飞", "索隆","山治", "乔巴", "弗兰奇", "乌索普", "布鲁克"
    };
    CaoMaoTeam* caomao = new CaoMaoTeam;
    for (const auto& item : male_names)
    {
        caomao->add(new MaleMember(item));
    }

    std::vector<std::string> female_names{
        "娜美", "罗宾"
    };
    for (const auto& item : female_names)
    {
        caomao->add(new FemaleMember(item));
    }

    caomao->display();

    // 清理资源
    delete caomao;
    return 0;
}
