// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "scene.hpp"

#include <array>
#include <memory>
#include <random>
#include <cstddef>
#include <chrono>
#include <vector>
#include <string>

using namespace rendering_engine;

namespace rendering_engine
{
class SceneManager;
class TextBlock2D;
}

namespace application
{

class StartLevel : public Scene
{
enum class BenchmarkPhase
{
    Waiting,
    Warmup,
    Measuring,
    Finished
};
public:
	StartLevel(SceneManager& sceneManager);
	~StartLevel() override;

	void Initialize() override;
	void Update(float deltaTime) override;

    void RequestCircleSpawn(float radius);
    float GetCircleSpawnRadius() const;
    const glm::vec2& GetSimulationHalfExtent() const;

    glm::vec2 LimitLinearVelocity(const glm::vec2& velocity, const char* invalidStateReason);
    void ReportInvalidPhysicalState(const char* reason);

private:
    void UpdateSimulationBounds();
    void SpawnPendingCircles();
    void SpawnCircle(float radius);
    void SpawnStaticRectangles();
    void SpawnMovingRectangle();

    void StartBenchmarkStage();

    void UpdateBenchmark();
    void CollectBenchmarkSample();
    void ReportBenchmarkResults(double elapsedSeconds);
    void AbortBenchmark(const char* reason);
    void CollectFrameSample();
    void DisplayBenchmarkPhase(BenchmarkPhase phase);
    void SetBenchmarkPhase(BenchmarkPhase phase);

private:
    glm::vec2 mSimulationHalfExtent{ 0.0f };
    std::mt19937 mRandomGenerator{ 42U };

    std::vector<float> mPendingSpawns;
    float mCircleSpawnRadius = 18.0f;
    static constexpr float sCircleSpeed = 100.0f;
    static constexpr float sRectangleSpeed = 80.0f;
    static constexpr std::size_t sStaticRectangleCount = 12;

    using BenchmarkClock = std::chrono::steady_clock;


    struct BenchmarkStage
    {
        std::size_t circleCount;
        float circleRadius;
        std::size_t movingRectangleCount;
    };

    static constexpr std::array<BenchmarkStage, 6> sBenchmarkStages
    { {
        {   32, 18.0f,  1 },
        {   64, 16.0f,  2 },
        {  128, 14.0f,  4 },
        {  256, 12.0f,  8 },
        {  512, 10.0f, 16 },
        { 1024,  8.0f, 32 }
    } };

    std::size_t mBenchmarkStageIndex = 0;

    BenchmarkPhase mBenchmarkPhase = BenchmarkPhase::Waiting;
    BenchmarkClock::time_point mBenchmarkPhaseStart;

    static constexpr double sWarmupSeconds = 5.0;
    static constexpr double sMeasurementSeconds = 10.0;

    glm::vec2 mBenchmarkHalfExtent{ 0.0f };

    CollisionStatistics2D mBenchmarkTotals;

    std::vector<double> mCollisionTimeSamples;
    std::vector<double> mFrameTimeSamples;

    bool bMeasuredFramePending = false;
    bool bMeasurementStartPending = false;

    static constexpr float sMaxLinearSpeed = 200.0f;

    std::size_t mVelocityLimitCount = 0;
    bool bInvalidPhysicalStateDetected = false;

    TextBlock2D* mDisplayText = nullptr;

    bool bDisplayRefreshPending = true;
    bool bBenchmarkAborted = false;

    std::string mBenchmarkAbortReason;
};

} //application