#pragma once

template <typename T>
class CSingleton
{
public:
	static T* GetInstance();

protected:
	static T* m_instance;

	CSingleton();

public:
	void DestroyInstance();
};

template <typename T>
T* CSingleton<T>::m_instance = nullptr;

template <typename T>
T* CSingleton<T>::GetInstance()
{
	if (m_instance == nullptr)
	{
		m_instance = new T();
	}
	return m_instance;
}

template <typename T>
CSingleton<T>::CSingleton() {}

template <typename T>
void CSingleton<T>::DestroyInstance()
{
	if (m_instance != nullptr)
	{
		delete m_instance;
		m_instance = nullptr;
	}
}
