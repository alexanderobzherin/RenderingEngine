// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "scene.hpp"

#include <memory>
#include <random>
#include <cstddef>
#include <chrono>
#include <vector>

using namespace rendering_engine;

namespace rendering_engine
{
class SceneManager;
}

namespace application
{

class StartLevel : public Scene
{
public:
	StartLevel(SceneManager& sceneManager);
	~StartLevel() override;

	void Initialize() override;
	void Update(float deltaTime) override;

    void RequestCircleSpawn();
    const glm::vec2& GetSimulationHalfExtent() const;

    glm::vec2 LimitLinearVelocity(const glm::vec2& velocity, const char* invalidStateReason);
    void ReportInvalidPhysicalState(const char* reason);

private:
    void UpdateSimulationBounds();
    void SpawnPendingCircles();
    void SpawnCircle();

    void UpdateBenchmark();
    void CollectBenchmarkSample();
    void ReportBenchmarkResults(double elapsedSeconds);
    void AbortBenchmark(const char* reason);

private:
    glm::vec2 mSimulationHalfExtent{ 0.0f };
    std::mt19937 mRandomGenerator{ 42U };
    std::size_t mPendingSpawns = 0;
    static constexpr std::size_t sCircleCount = 1024;
    static constexpr float sCircleSpeed = 100.0f;

    using BenchmarkClock = std::chrono::steady_clock;
    enum class BenchmarkPhase
    {
        Waiting,
        Warmup,
        Measuring,
        Finished
    };

    BenchmarkPhase mBenchmarkPhase = BenchmarkPhase::Waiting;
    BenchmarkClock::time_point mBenchmarkPhaseStart;

    static constexpr double sWarmupSeconds = 5.0;
    static constexpr double sMeasurementSeconds = 60.0;

    glm::vec2 mBenchmarkHalfExtent{ 0.0f };

    CollisionStatistics2D mBenchmarkTotals;

    std::vector<double> mCollisionTimeSamples;

    static constexpr float sMaxLinearSpeed = 200.0f;

    std::size_t mVelocityLimitCount = 0;
    bool bInvalidPhysicalStateDetected = false;
};

} //application