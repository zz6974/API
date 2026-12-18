#include "CCResources.h"

namespace CTL {
    CTL::Rcc resources[1] = {
        {
            "",
            {}
        }
    };

    void CTL::Resources::Init() {
        std::unique_lock<std::mutex> lock(Resources::get_lock());
        const auto m_resources = Resources::getResources();
        for (const auto &r : resources) {
            m_resources->insert(std::pair<std::string, std::vector<unsigned char>>(r.path, r.data));
        }
    }
}
