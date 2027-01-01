// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

/**
 * @file app_time.hpp
 * @brief Provides time tracking for the application runtime.
 *
 * @details
 * AppTime measures and stores total and per-frame elapsed time using
 * `std::chrono::steady_clock`. It is typically used by the main
 * game loop to calculate delta times and track total uptime.
 *
 * Example:
 * @code
 * AppTime time;
 * time.SetCurrentTime(std::chrono::high_resolution_clock::now());
 * float delta = time.ElapsedAppTimeMilliseconds();
 * @endcode
 */
#pragma once

#include <chrono>

namespace rendering_engine
{
/**
 * @brief Native duration type of the monotonic application clock.
 *
 * Preserves the clock's native timing resolution without
 * truncating elapsed time to integer milliseconds.
 */
using Duration = std::chrono::steady_clock::duration;

/**
 * @class AppTime
 * @brief Manages current, total, and elapsed time for the application.
 *
 * Stores high-resolution timestamps and durations for frame updates.
 * Provides both millisecond and chrono-based accessors.
 */
class AppTime
{
public:
	/// Constructs a new AppTime instance with zeroed timers.
	AppTime();
	/// Returns the current high-resolution time point.
	const std::chrono::steady_clock::time_point& CurrentTime() const;
	/// Sets the current high-resolution time point
	void SetCurrentTime(const std::chrono::steady_clock::time_point& currentTime);
	/// Returns total accumulated application time since start.
	const Duration& TotalAppTime() const;
	/// Returns total application time in milliseconds.
	float TotalAppTimeMilliseconds() const;
	/// Sets total accumulated application time.
	void SetTotalAppTime(const Duration& totalAppTime);
	/// Returns elapsed frame time in seconds.
	float ElapsedAppTimeSeconds() const;
	/// Returns elapsed frame time in milliseconds.
	float ElapsedAppTimeMilliseconds() const;
	/// Returns elapsed time since the last frame.
	const Duration& ElapsedAppTime() const;
	/// Sets elapsed time since the last frame.
	void SetElapsedAppTime(const Duration& elapsedAppTime);

private:
	std::chrono::steady_clock::time_point mCurrentTime;
	Duration mTotalAppTime;
	Duration mElapsedAppTime;
};

} //rendering_engine