#pragma once

#include <memory>

template <typename T>
class CSingleton
{
public:
	static T* GetInstance();

protected:
	static std::unique_ptr<T> m_instance;

	CSingleton();
};

template <typename T>
std::unique_ptr<T> CSingleton<T>::m_instance = nullptr;

template <typename T>
T* CSingleton<T>::GetInstance()
{
	if (m_instance == nullptr)
	{
		m_instance = std::unique_ptr<T>(new T());
	}
	return m_instance.get();
}

template <typename T>
CSingleton<T>::CSingleton() {}
