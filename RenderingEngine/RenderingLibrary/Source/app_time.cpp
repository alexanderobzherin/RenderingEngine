#include "app_time.hpp"

namespace rendering_engine
{

AppTime::AppTime()
:
mTotalAppTime(0),
mElapsedAppTime(0)
{
}

const std::chrono::steady_clock::time_point& AppTime::CurrentTime() const
{
	return mCurrentTime;
}

void AppTime::SetCurrentTime(const std::chrono::steady_clock::time_point& currentTime)
{
	mCurrentTime = currentTime;
}

const Duration& AppTime::TotalAppTime() const
{
	return mTotalAppTime;
}

float AppTime::TotalAppTimeMilliseconds() const
{
	return std::chrono::duration<float, std::milli>(mTotalAppTime).count();
}

void AppTime::SetTotalAppTime(const Duration& totalAppTime)
{
	mTotalAppTime = totalAppTime;
}

float AppTime::ElapsedAppTimeSeconds() const
{
	return std::chrono::duration<float>(mElapsedAppTime).count();
}

float AppTime::ElapsedAppTimeMilliseconds() const
{
	return std::chrono::duration<float, std::milli>(mElapsedAppTime).count();
}

const Duration& AppTime::ElapsedAppTime() const
{
	return mElapsedAppTime;
}

void AppTime::SetElapsedAppTime(const Duration& elapsedAppTime)
{
	mElapsedAppTime = elapsedAppTime;
}

} //rendering_engine