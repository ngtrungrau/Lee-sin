#pragma once
#include <chrono>

class DeltaTime
{
private:
	DeltaTime()
	{
		start = std::chrono::high_resolution_clock::now();
	}
	~DeltaTime() = default;
	std::chrono::time_point<std::chrono::high_resolution_clock> start,end;
	std::chrono::duration<float> duration{ 0.0f };
public:
	DeltaTime& operator=(const DeltaTime &other) = delete;
	DeltaTime(const DeltaTime& other) = delete;
	static DeltaTime& getInstance()
	{
		static DeltaTime instance;
		return instance;
	}
	inline float Value()
	{
		end = std::chrono::high_resolution_clock::now();
		duration = end - start;
		start = end;
		float dt = duration.count();
		return (dt > 0.1f) ? 0.1f : dt; // Chặn lag spike khi debug/kéo cửa sổ
	}
};