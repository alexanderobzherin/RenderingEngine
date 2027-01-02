#include "start_level.hpp"
#include "camera.hpp"
#include "camera_2d.hpp"
#include "scene_manager.hpp"
#include "spawn_drawables.hpp"
#include "static_mesh.hpp"
#include "quad_2d.hpp"
#include "circle_actor.hpp"
#include "rectangle_actor.hpp"
#include "moving_rectangle_actor.hpp"
#include "logger.hpp"
#include "input_controller.hpp"
#include "text_block_2d.hpp"
#include "i_application.hpp"

#include <numeric>
#include <iostream>
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <variant>

using namespace rendering_engine;

namespace application
{

StartLevel::StartLevel(SceneManager& sceneManager)
	:
	Scene(sceneManager)
{}

StartLevel::~StartLevel() = default;

void StartLevel::Initialize()
{
    Scene::Initialize();

    SetBackgroundColor(glm::vec3(0.02f, 0.03f, 0.06f));
    UpdateSimulationBounds();

    LOG_INFO(
        "BenchmarkCollision2D initialized. "
        "Please do not interact with or resize the application.");
}
void StartLevel::Update(float deltaTime)
{
    if (!std::isfinite(deltaTime) || deltaTime < 0.0f)
    {
        ReportInvalidPhysicalState("StartLevel: invalid delta time.");
        return;
    }

    // Collect metrics for the previously completed frame.
    CollectFrameSample();
    UpdateSimulationBounds();
    UpdateBenchmark();

    // Refresh phase notification only when necessary.
    if (bDisplayRefreshPending &&
        mSimulationHalfExtent.x > 0.0f &&
        mSimulationHalfExtent.y > 0.0f)
    {
        DisplayBenchmarkPhase(mBenchmarkPhase);
        bDisplayRefreshPending = false;
    }

    Scene::Update(deltaTime);

    if (mBenchmarkPhase == BenchmarkPhase::Measuring && !bMeasurementStartPending)
    {
        CollectBenchmarkSample();
    }

    SpawnPendingCircles();
}
void StartLevel::RequestCircleSpawn(float radius)
{
    mPendingSpawns.push_back(radius);
}
float StartLevel::GetCircleSpawnRadius() const
{
    return mCircleSpawnRadius;
}
const glm::vec2& StartLevel::GetSimulationHalfExtent() const
{
	return mSimulationHalfExtent;
}
glm::vec2 StartLevel::LimitLinearVelocity(const glm::vec2& velocity, const char* invalidStateReason)
{
    if (!std::isfinite(velocity.x) || !std::isfinite(velocity.y))
    {
        ReportInvalidPhysicalState(invalidStateReason);
        return glm::vec2(0.0f);
    }

    const double x = static_cast<double>(velocity.x);
    const double y = static_cast<double>(velocity.y);

    const double speedSquared = x * x + y * y;

    constexpr double maxSpeedSquared = static_cast<double>(sMaxLinearSpeed) * static_cast<double>(sMaxLinearSpeed);

    if (speedSquared > maxSpeedSquared)
    {
        ++mVelocityLimitCount;

        const double factor = sMaxLinearSpeed / std::sqrt(speedSquared);

        return glm::vec2(static_cast<float>(x * factor), static_cast<float>(y * factor));
    }

    return velocity;
}
void StartLevel::ReportInvalidPhysicalState(const char* reason)
{
    if (!bInvalidPhysicalStateDetected)
    {
        bInvalidPhysicalStateDetected = true;

        LOG_ERROR(
            std::string("Invalid simulation state detected: ") +
            reason);
    }

    if (mBenchmarkPhase != BenchmarkPhase::Finished)
    {
        AbortBenchmark(reason);
    }
}
void StartLevel::UpdateSimulationBounds()
{
	const auto screenSettings = GetScreenSettings();

	mSimulationHalfExtent = glm::vec2(
		static_cast<float>(screenSettings.width),
		static_cast<float>(screenSettings.height))
		* 0.5f;
}
void StartLevel::SpawnPendingCircles()
{
    while (!mPendingSpawns.empty())
    {
        const float radius = mPendingSpawns.back();

        if (mSimulationHalfExtent.x < radius ||
            mSimulationHalfExtent.y < radius)
        {
            return;
        }

        SpawnCircle(radius);
        mPendingSpawns.pop_back();
    }
}
void StartLevel::SpawnStaticRectangles()
{
    constexpr std::size_t columns = 4;
    constexpr std::size_t rows = 3;

    static_assert(columns * rows == sStaticRectangleCount);

    for (std::size_t row = 0; row < rows; ++row)
    {
        for (std::size_t column = 0; column < columns; ++column)
        {
            const float normalizedX = -0.65f + 1.30f * static_cast<float>(column) / static_cast<float>(columns - 1);
            const float normalizedY = -0.55f + 1.10f * static_cast<float>(row) / static_cast<float>(rows - 1);
            
            auto* rectangle = SpawnActor2D<RectangleActor>();
            rectangle->SetPosition(glm::vec2(
                normalizedX * mSimulationHalfExtent.x,
                normalizedY * mSimulationHalfExtent.y));
        }
    }
}
void StartLevel::SpawnMovingRectangle()
{
    // Radius of the rectangle's enclosing circle.
    const float radius = 0.5f * std::hypot(MovingRectangleActor::sWidth, MovingRectangleActor::sHeight);
    const glm::vec2 limit = mSimulationHalfExtent - glm::vec2(radius);

    std::uniform_real_distribution<float> randomX(-limit.x, limit.x);
    std::uniform_real_distribution<float> randomY(-limit.y, limit.y);
    std::uniform_real_distribution<float> randomAngle(0.0f, glm::two_pi<float>());
    std::uniform_real_distribution<float> randomAngularVelocity( -glm::half_pi<float>(), glm::half_pi<float>());

    const float direction = randomAngle(mRandomGenerator);
    auto* rectangle = SpawnActor2D<MovingRectangleActor>();

    rectangle->SetPosition(glm::vec2(randomX(mRandomGenerator), randomY(mRandomGenerator)));
    rectangle->SetRotation(glm::degrees(randomAngle(mRandomGenerator)));
    rectangle->SetVelocity(glm::vec2(std::cos(direction), std::sin(direction)) * sRectangleSpeed);
    rectangle->SetAngularVelocity(randomAngularVelocity(mRandomGenerator));
}
void StartLevel::StartBenchmarkStage()
{
    mFrameTimeSamples.clear();
    mFrameTimeSamples.reserve(10000);

    bMeasuredFramePending = false;
    bMeasurementStartPending = false;

    const auto& stage = sBenchmarkStages[mBenchmarkStageIndex];

    std::size_t previousCircleCount = 0;
    std::size_t previousRectangleCount = 0;

    if (mBenchmarkStageIndex > 0)
    {
        const auto& previousStage = sBenchmarkStages[mBenchmarkStageIndex - 1];
        previousCircleCount = previousStage.circleCount;
        previousRectangleCount = previousStage.movingRectangleCount;
    }
    else
    {
        SpawnStaticRectangles();
    }

    for (std::size_t i = previousCircleCount; i < stage.circleCount; ++i)
    {
        SpawnCircle(stage.circleRadius);
    }

    for (std::size_t i = previousRectangleCount; i < stage.movingRectangleCount; ++i)
    {
        SpawnMovingRectangle();
    }

    if (mBenchmarkPhase == BenchmarkPhase::Finished)
    {
        return;
    }

    mBenchmarkTotals = CollisionStatistics2D{};

    mCollisionTimeSamples.clear();
    mCollisionTimeSamples.reserve(10000);

    std::ostringstream message;
    message
        << "BenchmarkCollision2D: stage "
        << mBenchmarkStageIndex + 1
        << "/" << sBenchmarkStages.size()
        << ", circles: " << stage.circleCount
        << ", new circle radius: " << stage.circleRadius
        << ", static rectangles: " << sStaticRectangleCount
        << ", moving rectangles: " << stage.movingRectangleCount
        << ". Warm-up started.";

    LOG_INFO(message.str());

    SetBenchmarkPhase(BenchmarkPhase::Warmup);
    mBenchmarkPhaseStart = BenchmarkClock::now();
}
void StartLevel::SpawnCircle(float radius)
{
    const glm::vec2 limit = mSimulationHalfExtent - glm::vec2(radius);
    std::uniform_real_distribution<float> randomX(-limit.x, limit.x);
    std::uniform_real_distribution<float> randomY(-limit.y, limit.y);
    std::uniform_real_distribution<float> randomAngle(0.0f, glm::two_pi<float>());

    const glm::vec2 position(randomX(mRandomGenerator), randomY(mRandomGenerator));
    const float angle = randomAngle(mRandomGenerator);
    const glm::vec2 velocity = glm::vec2(std::cos(angle), std::sin(angle)) * sCircleSpeed;

    // CircleActor::Initialize() consumes this radius.
    mCircleSpawnRadius = radius;

    auto* circle = SpawnActor2D<CircleActor>();

    circle->SetPosition(position);
    circle->SetVelocity(velocity);
}
void StartLevel::UpdateBenchmark()
{
    if (mBenchmarkPhase == BenchmarkPhase::Finished)
    {
        return;
    }

    using Seconds = std::chrono::duration<double>;

    // Obtain simulation dimensions before the first stage.
    if (mBenchmarkPhase == BenchmarkPhase::Waiting && mBenchmarkStageIndex == 0)
    {
        if (mSimulationHalfExtent.x <= 0.0f || mSimulationHalfExtent.y <= 0.0f)
        {
            return;
        }

        // Ensure enough room for the static environment.
        if (mSimulationHalfExtent.x < 160.0f || mSimulationHalfExtent.y < 160.0f)
        {
            AbortBenchmark("Simulation area is too small.");
            return;
        }

        mBenchmarkHalfExtent = mSimulationHalfExtent;
    }

    // Preserve the same simulation area for every stage.
    if (mSimulationHalfExtent != mBenchmarkHalfExtent)
    {
        AbortBenchmark("Simulation area changed.");
        return;
    }

    // User interaction invalidates the benchmark scenario.
    if (auto* input = GetInputController())
    {
        for (const auto& event : input->GetEvents())
        {
            if (std::holds_alternative<MouseButtonEvent>(event) ||
                std::holds_alternative<TouchEvent>(event))
            {
                AbortBenchmark("User interaction detected.");
                return;
            }
        }
    }

    if (mBenchmarkPhase == BenchmarkPhase::Waiting)
    {
        StartBenchmarkStage();
        return;
    }

    // Verify population during both warm-up and measurement.
    const auto& stage = sBenchmarkStages[mBenchmarkStageIndex];
    const auto& collisionWorld = GetCollisionWorld2D();

    if (collisionWorld.GetStaticCount() != sStaticRectangleCount ||
        collisionWorld.GetMovableCount() != stage.circleCount + stage.movingRectangleCount)
    {
        AbortBenchmark("Unexpected geometry population.");
        return;
    }

    if (mBenchmarkPhase == BenchmarkPhase::Measuring && bMeasurementStartPending)
    {
        bMeasurementStartPending = false;
        mVelocityLimitCount = 0;
        GetCollisionWorld2D().SetStatisticsEnabled(true);
        mBenchmarkPhaseStart = BenchmarkClock::now();

        return;
    }

    const auto currentTime = BenchmarkClock::now();
    const double elapsedSeconds = Seconds(currentTime - mBenchmarkPhaseStart).count();

    if (mBenchmarkPhase == BenchmarkPhase::Warmup && elapsedSeconds >= sWarmupSeconds)
    {
        LOG_INFO(
            "BenchmarkCollision2D: warm-up completed. "
            "Starting measurement.");

        bMeasurementStartPending = true;
        SetBenchmarkPhase(BenchmarkPhase::Measuring);
        return;
    }

    if (mBenchmarkPhase == BenchmarkPhase::Measuring &&
        elapsedSeconds >= sMeasurementSeconds)
    {
        ReportBenchmarkResults(elapsedSeconds);

        if (mBenchmarkPhase == BenchmarkPhase::Finished)
        {
            return;
        }

        if (mBenchmarkStageIndex + 1 < sBenchmarkStages.size())
        {
            ++mBenchmarkStageIndex;

            SetBenchmarkPhase(BenchmarkPhase::Waiting);
        }
        else
        {
            SetBenchmarkPhase(BenchmarkPhase::Finished);

            LOG_INFO(
                "BenchmarkCollision2D: all stages completed. "
                "Interactive operation may now resume.");
        }
    }
}
void StartLevel::CollectBenchmarkSample()
{
    bMeasuredFramePending = true;

    const auto& statistics = GetCollisionWorld2D().GetLastStatistics();
    const auto& stage = sBenchmarkStages[mBenchmarkStageIndex];

    if (statistics.staticGeometryCount != sStaticRectangleCount ||
        statistics.movableGeometryCount != stage.circleCount + stage.movingRectangleCount)
    {
        AbortBenchmark("Unexpected geometry population.");
        return;
    }

    mBenchmarkTotals.staticGeometryCount = statistics.staticGeometryCount;
    mBenchmarkTotals.movableGeometryCount = statistics.movableGeometryCount;
    mBenchmarkTotals.candidatePairCount += statistics.candidatePairCount;
    mBenchmarkTotals.collisionTestCount += statistics.collisionTestCount;
    mBenchmarkTotals.overlappingPairCount += statistics.overlappingPairCount;
    mBenchmarkTotals.collisionBeginCount += statistics.collisionBeginCount;
    mBenchmarkTotals.collisionEndCount += statistics.collisionEndCount;
    mBenchmarkTotals.spatialUpdateMilliseconds += statistics.spatialUpdateMilliseconds;
    mBenchmarkTotals.detectionMilliseconds += statistics.detectionMilliseconds;
    mBenchmarkTotals.notificationMilliseconds += statistics.notificationMilliseconds;
    mBenchmarkTotals.totalMilliseconds += statistics.totalMilliseconds;
    mCollisionTimeSamples.push_back(statistics.totalMilliseconds);
}
void StartLevel::ReportBenchmarkResults(double elapsedSeconds)
{
    // Stop instrumentation before formatting and reporting.
    GetCollisionWorld2D().SetStatisticsEnabled(false);

    if (mCollisionTimeSamples.empty())
    {
        AbortBenchmark("No samples collected.");
        return;
    }

    if (mFrameTimeSamples.empty() || mFrameTimeSamples.size() != mCollisionTimeSamples.size())
    {
        AbortBenchmark("Incomplete frame timing samples.");
        return;
    }

    std::sort(mFrameTimeSamples.begin(), mFrameTimeSamples.end());
    const double totalFrameTime = std::accumulate(mFrameTimeSamples.begin(), mFrameTimeSamples.end(), 0.0);
    const std::size_t frameSampleCount = mFrameTimeSamples.size();
    const double minimumFPS = 1000.0 / mFrameTimeSamples.back();
    const double maximumFPS = 1000.0 / mFrameTimeSamples.front();
    const double averageFPS = 1000.0 * static_cast<double>(frameSampleCount) / totalFrameTime;
    const auto frameP95Index = static_cast<std::size_t>(std::ceil(0.95 * static_cast<double>(frameSampleCount))) - 1U;
    const double frameTimeP95 = mFrameTimeSamples[frameP95Index];
    const auto& stage = sBenchmarkStages[mBenchmarkStageIndex];

    std::sort(mCollisionTimeSamples.begin(), mCollisionTimeSamples.end());

    const std::size_t sampleCount = mCollisionTimeSamples.size();
    const double samples = static_cast<double>(sampleCount);

    // Nearest-rank percentile.
    const auto percentile = [this, sampleCount, samples](double fraction)
    {
        const auto index = static_cast<std::size_t>(std::ceil(fraction * samples)) - 1U;
        return mCollisionTimeSamples[std::min(index, sampleCount - 1U)];
    };

    std::ostringstream report;

    report << std::fixed << std::setprecision(6);

    report
        << "\n"
        << "================================================\n"
        << "           COLLISION 2D BENCHMARK RESULTS\n"
        << "================================================\n"

        << "Algorithm: Brute force\n"
        << "Random seed: 42\n"
        << "Warm-up duration (s): " << sWarmupSeconds << "\n"
        << "Measurement duration (s): " << elapsedSeconds << "\n"

        << "Simulation width: "
        << mBenchmarkHalfExtent.x * 2.0f << "\n"

        << "Simulation height: "
        << mBenchmarkHalfExtent.y * 2.0f << "\n"

        << "Collision passes: " << sampleCount << "\n"

        << "Average passes per second: "
        << samples / elapsedSeconds << "\n"

        << "Benchmark stage: "
        << mBenchmarkStageIndex + 1
        << "/" << sBenchmarkStages.size() << "\n"

        << "Circle count: "
        << stage.circleCount << "\n"

        << "New circle radius: "
        << stage.circleRadius << "\n"

        << "Moving rectangle count: "
        << stage.movingRectangleCount << "\n"

        << "\n"
        << "--- Geometry population ---\n"

        << "Static geometries: "
        << mBenchmarkTotals.staticGeometryCount << "\n"

        << "Movable geometries: "
        << mBenchmarkTotals.movableGeometryCount << "\n"

        << "\n"
        << "--- Application frame statistics ---\n"

        << "Frame samples: "
        << frameSampleCount << "\n"

        << "Minimum FPS: "
        << minimumFPS << "\n"

        << "Average FPS: "
        << averageFPS << "\n"

        << "Maximum FPS: "
        << maximumFPS << "\n"

        << "Mean frame duration (ms): "
        << totalFrameTime /
        static_cast<double>(frameSampleCount)
        << "\n"

        << "P95 frame duration (ms): "
        << frameTimeP95 << "\n"

        << "\n"
        << "--- Collision operations ---\n"

        << "Total candidate pairs: "
        << mBenchmarkTotals.candidatePairCount << "\n"

        << "Total collision tests: "
        << mBenchmarkTotals.collisionTestCount << "\n"

        << "Average tests per pass: "
        << mBenchmarkTotals.collisionTestCount / samples << "\n"

        << "Total overlapping pair observations: "
        << mBenchmarkTotals.overlappingPairCount << "\n"

        << "Collision begin events (pairs): "
        << mBenchmarkTotals.collisionBeginCount << "\n"

        << "Collision end events (pairs): "
        << mBenchmarkTotals.collisionEndCount << "\n"

        << "\n"
        << "--- Average stage timings (ms/pass) ---\n"

        << "Spatial update: "
        << mBenchmarkTotals.spatialUpdateMilliseconds / samples
        << "\n"

        << "Collision detection: "
        << mBenchmarkTotals.detectionMilliseconds / samples
        << "\n"

        << "Collision notifications: "
        << mBenchmarkTotals.notificationMilliseconds / samples
        << "\n"

        << "Total: "
        << mBenchmarkTotals.totalMilliseconds / samples
        << "\n"

        << "\n"
        << "--- Total collision processing distribution (ms) ---\n"

        << "Minimum: " << mCollisionTimeSamples.front() << "\n"

        << "Mean: "
        << mBenchmarkTotals.totalMilliseconds / samples << "\n"

        << "P50: " << percentile(0.50) << "\n"
        << "P95: " << percentile(0.95) << "\n"
        << "P99: " << percentile(0.99) << "\n"

        << "Maximum: " << mCollisionTimeSamples.back() << "\n"

        << "\n"
        << "--- Simulation stability ---\n"

        << "Maximum permitted linear speed: "
        << sMaxLinearSpeed << "\n"

        << "Velocity limit activations: "
        << mVelocityLimitCount << "\n"

        << "Invalid physical state detected: "
        << (bInvalidPhysicalStateDetected ? "Yes" : "No")
        << "\n"

        << "================================================";

    const std::string reportText = report.str();

    LOG_INFO(reportText);

    std::cout << reportText << std::endl;
}
void StartLevel::AbortBenchmark(const char* reason)
{
    GetCollisionWorld2D().SetStatisticsEnabled(false);

    bMeasuredFramePending = false;
    bMeasurementStartPending = false;

    bBenchmarkAborted = true;
    mBenchmarkAbortReason = reason;

    SetBenchmarkPhase(BenchmarkPhase::Finished);

    const std::string message = std::string("Collision2D benchmark aborted: ") + reason;

    LOG_WARNING(message);

    std::cout << message << std::endl;
}
void StartLevel::CollectFrameSample()
{
    if (!bMeasuredFramePending)
    {
        return;
    }

    bMeasuredFramePending = false;

    const auto* application = GetSceneManager().GetApplication();

    if (!application)
    {
        AbortBenchmark("Application is unavailable.");
        return;
    }

    const auto frameMetrics = application->GetFrameMetrics();

    const double fps = static_cast<double>(frameMetrics.fpsRaw);

    if (!std::isfinite(fps) || fps <= 0.0)
    {
        AbortBenchmark("Invalid frame metrics.");
        return;
    }

    mFrameTimeSamples.push_back(1000.0 / fps);
}
void StartLevel::DisplayBenchmarkPhase(BenchmarkPhase phase)
{
    std::ostringstream text;
    glm::vec4 color(1.0f);
    const auto geometryCount = GetCollisionWorld2D().GetTotalCount();

    switch (phase)
    {
        case BenchmarkPhase::Waiting:
        {
            color = glm::vec4(0.9f, 0.9f, 0.9f, 1.0f);
            text << "Preparing benchmark stage " << mBenchmarkStageIndex + 1 << "/" << sBenchmarkStages.size();
            break;
        }
        case BenchmarkPhase::Warmup:
        {
            color = glm::vec4(1.0f, 0.8f, 0.4f, 1.0f);
            text << "WARM-UP - Stage "
                << mBenchmarkStageIndex + 1
                << "/" << sBenchmarkStages.size()
                << "\nCollidable geometries: "
                << geometryCount
                << "\nPlease do not interact with the application.";
            break;
        }
        case BenchmarkPhase::Measuring:
        {
            color = glm::vec4(0.65f, 0.9f, 1.0f, 1.0f);
            text << "MEASURING - Stage "
                << mBenchmarkStageIndex + 1
                << "/" << sBenchmarkStages.size()
                << "\nCollidable geometries: "
                << geometryCount
                << "\nPlease do not interact with the application.";
            break;
        }
        case BenchmarkPhase::Finished:
        {
            if (bBenchmarkAborted)
            {
                color = glm::vec4(1.0f, 0.4f, 0.4f, 1.0f);
                text << "BENCHMARK ABORTED"
                    << "\n" << mBenchmarkAbortReason
                    << "\nRestart application to repeat benchmark.";
            }
            else
            {
                color = glm::vec4(0.55f, 1.0f, 0.55f, 1.0f);
                text << "BENCHMARK COMPLETED"
                    << "\nAll " << sBenchmarkStages.size()
                    << " stages completed successfully."
                    << "\nResults available in console and runtime log.";
            }
            break;
        }
    }

    if (!mDisplayText)
    {
        TextBlock2D::Properties tbProp;

        tbProp.fontName = "RobotoMono-Medium";
        tbProp.fontSize = 16U;
        tbProp.outlineThicknessPx = 1.0f;

        mDisplayText = Spawn<TextBlock2D>(tbProp);

        mDisplayText->SetRenderLayer(RenderLayer2D::Overlay);
        mDisplayText->SetRenderOrder(10);
    }

    mDisplayText->SetText(text.str());
    mDisplayText->SetTextColor(color);
    mDisplayText->SetOutlineColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
    mDisplayText->SetPosition(glm::vec2(-mSimulationHalfExtent.x + 24.0f, -mSimulationHalfExtent.y + 40.0f));
}
void StartLevel::SetBenchmarkPhase(BenchmarkPhase phase)
{
    mBenchmarkPhase = phase;
    bDisplayRefreshPending = true;
}
}