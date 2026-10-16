#pragma once



class Scene {
	

public:
	virtual void OnStart() = 0;
	virtual void OnUpdate() = 0;
	virtual void OnExit() = 0;
	virtual void OnRender(int pass) = 0;
};

class SceneManager {
private:

	Scene* m_currentScene = nullptr;

public:

	template<typename T>
	void setScene() {

		static_assert(std::is_base_of<Scene, T>::value, "T musu be derived from Scene !");
		if (m_currentScene != nullptr) {
			m_currentScene->OnExit();
		}
		m_currentScene = new T();
		m_currentScene->OnStart();
	}

	Scene* getScene() const { return m_currentScene; }


	void OnUpdate() {
		if (m_currentScene != nullptr) m_currentScene->OnUpdate();
	}

	void OnRender(int pass) {
		if (m_currentScene != nullptr) m_currentScene->OnRender(pass);
	}

	void OnExit() {
		if (m_currentScene != nullptr) m_currentScene->OnExit();
	}
	
};