#include "AnimationStockage.h"
#include "pch.h"
#include <filesystem>

namespace fs = std::filesystem;


void AnimationStockage::loadAllMesh()
{
    const fs::path animDir{"../../assets/anims/"};

    if (!fs::exists(animDir) || !fs::is_directory(animDir)) {
        return;
    }

    for (const auto& entry : fs::directory_iterator(animDir)) {
        std::string animName = entry.path().filename().string();

        if (entry.is_directory() == false) continue;


        fs::path animPath = animDir.string() + animName;
        fs::directory_iterator begin(animPath);
        fs::directory_iterator end;

        int total_elements = std::distance(begin, end);


        std::vector<cpu_mesh*>& vec = m_meshChest[animName];
        vec.reserve(total_elements);

        for (size_t i = 0; i < total_elements; i++) {

           vec.push_back( new cpu_mesh());
        }

        int count = 0;
        for (const auto& entry : fs::directory_iterator(animPath))
        {
            m_meshChest[animName][count]->LoadObj(entry.path().string().c_str());
            count++;
        }
    }

}

const std::vector<cpu_mesh*>& AnimationStockage::getAnim(const std::string& _animationName)
{
    if (m_meshChest.find(_animationName) != m_meshChest.end()) {
        return m_meshChest[_animationName];
    }
    return std::vector<cpu_mesh*>();
}
