#pragma once
#include <vector>
#include <map>
#include <string>


struct cpu_mesh;

class AnimationStockage {


private:

	std::map<std::string, std::vector<cpu_mesh*>> m_meshChest;
	

	AnimationStockage() {
		loadAllMesh();
	}
	~AnimationStockage();

	void loadAllMesh();



public:
	const std::vector<cpu_mesh*>& getAnim(const std::string& _animationName);

	static AnimationStockage& getInstance() {
		static AnimationStockage instance;
		return instance;
	}
};