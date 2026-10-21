#include "AnimationStockage.h"
#include "pch.h"
#include <filesystem>

namespace fs = std::filesystem;


AnimationStockage::~AnimationStockage()
{
    for (auto& [name, frames] : m_meshChest) {
        for (cpu_mesh* mesh : frames)
            delete mesh;
    }
}

void AnimationStockage::loadAllMesh()
{
    const fs::path animDir{"../../assets/anims/"};

    if (!fs::exists(animDir) || !fs::is_directory(animDir)) {
        return;
    }

    for (const auto& entry : fs::directory_iterator(animDir)) {

        if (entry.is_directory() == false) continue;

        // l'ordre de directory_iterator n'est pas garanti : on trie les frames par nom (000.obj, 001.obj...)
        std::vector<fs::path> framePaths;
        for (const auto& frame : fs::directory_iterator(entry.path())) {
            if (frame.is_regular_file() && frame.path().extension() == ".obj")
                framePaths.push_back(frame.path());
        }
        std::sort(framePaths.begin(), framePaths.end());

        std::vector<cpu_mesh*>& frames = m_meshChest[entry.path().filename().string()];
        frames.reserve(framePaths.size());
        for (const fs::path& path : framePaths) {
            frames.push_back(new cpu_mesh());
            frames.back()->LoadObj(path.string().c_str());
        }
    }

}

const std::vector<cpu_mesh*>& AnimationStockage::getAnim(const std::string& _animationName)
{
    static const std::vector<cpu_mesh*> empty;

    auto it = m_meshChest.find(_animationName);
    if (it != m_meshChest.end()) {
        return it->second;
    }
    return empty;
}
