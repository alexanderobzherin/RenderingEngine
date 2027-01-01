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

	auto* rectangleActor1 = SpawnActor2D<RectangleActor>();
	rectangleActor1->SetPosition({-100.0f, 0.0f});
	auto* rectangleActor2 = SpawnActor2D<RectangleActor>();
	rectangleActor2->SetPosition({100.0f, 0.0f });

	SetBackgroundColor(glm::vec3(0.02f, 0.03f, 0.06f));
	UpdateSimulationBounds();

	mPendingSpawns = sCircleCount;

	SpawnPendingCircles();

	std::uniform_real_distribution<float> randomAngle(0.0f, glm::two_pi<float>());
	std::uniform_real_distribution<float> randomAngularVelocity(-glm::half_pi<float>(), glm::half_pi<float>());

	const float direction = randomAngle(mRandomGenerator);

	auto* rectangle = SpawnActor2D<MovingRectangleActor>();
	rectangle->SetPosition({ 0.0f, 0.0f });
	rectangle->SetRotation(glm::degrees(randomAngle(mRandomGenerator)));
	rectangle->SetVelocity(glm::vec2(std::cos(direction), std::sin(direction)) * 80.0f);
	rectangle->SetAngularVelocity(randomAngularVelocity(mRandomGenerator));
}
void StartLevel::Update(float deltaTime)
{
    if (!std::isfinite(deltaTime) || deltaTime < 0.0f)
    {
        ReportInvalidPhysicalState("StartLevel: invalid delta time.");
        return;
    }
	UpdateSimulationBounds();

	UpdateBenchmark();

	Scene::Update(deltaTime);

	if (mBenchmarkPhase == BenchmarkPhase::Measuring)
	{
		CollectBenchmarkSample();
	}

	SpawnPendingCircles();
}
void StartLevel::RequestCircleSpawn()
{
	++mPendingSpawns;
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
	if (mSimulationHalfExtent.x < CircleActor::sRadius ||
		mSimulationHalfExtent.y < CircleActor::sRadius)
	{
		return;
	}

	while (mPendingSpawns > 0)
	{
		SpawnCircle();
		--mPendingSpawns;
	}
}
void StartLevel::SpawnCircle()
{
	const glm::vec2 limit = mSimulationHalfExtent - glm::vec2(CircleActor::sRadius);

	std::uniform_real_distribution<float> randomX(-limit.x, limit.x);
	std::uniform_real_distribution<float> randomY(-limit.y, limit.y);
	std::uniform_real_distribution<float> randomAngle(0.0f, glm::two_pi<float>());

	const glm::vec2 position(randomX(mRandomGenerator), randomY(mRandomGenerator));
	const float angle = randomAngle(mRandomGenerator);
	const glm::vec2 velocity = glm::vec2(std::cos(angle), std::sin(angle)) * sCircleSpeed;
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

    if (mBenchmarkPhase == BenchmarkPhase::Waiting)
    {
        mBenchmarkHalfExtent = mSimulationHalfExtent;

        mBenchmarkTotals = CollisionStatistics2D{};

        mCollisionTimeSamples.clear();
        mCollisionTimeSamples.reserve(10000);

        LOG_INFO(
            "Collision2D benchmark: warm-up started. "
            "Please do not interact with or resize the application.");

        mBenchmarkPhase = BenchmarkPhase::Warmup;
        mBenchmarkPhaseStart = BenchmarkClock::now();
    }

    const auto currentTime = BenchmarkClock::now();
    const double elapsedSeconds = Seconds(currentTime - mBenchmarkPhaseStart).count();

    if (mBenchmarkPhase == BenchmarkPhase::Measuring && elapsedSeconds >= sMeasurementSeconds)
    {
        ReportBenchmarkResults(elapsedSeconds);
        return;
    }

    // Changes to the simulation area invalidate the workload.
    if (mSimulationHalfExtent != mBenchmarkHalfExtent)
    {
        AbortBenchmark("Simulation area changed.");
        return;
    }

    // User interactions can alter velocities, lifetimes
    // and the population of physical geometries.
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

    if (mBenchmarkPhase == BenchmarkPhase::Warmup && elapsedSeconds >= sWarmupSeconds)
    {
        LOG_INFO(
            "Collision2D benchmark: warm-up complete. "
            "Starting 60-second measurement.");

        GetCollisionWorld2D().SetStatisticsEnabled(true);

        mVelocityLimitCount = 0;
        mBenchmarkPhase = BenchmarkPhase::Measuring;
        mBenchmarkPhaseStart = BenchmarkClock::now();
    }
}
void StartLevel::CollectBenchmarkSample()
{
    const auto& statistics = GetCollisionWorld2D().GetLastStatistics();

    if (!mCollisionTimeSamples.empty())
    {
        if (statistics.staticGeometryCount != mBenchmarkTotals.staticGeometryCount ||
            statistics.movableGeometryCount != mBenchmarkTotals.movableGeometryCount)
        {
            AbortBenchmark("Geometry population changed.");
            return;
        }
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

    mBenchmarkPhase = BenchmarkPhase::Finished;

    if (mCollisionTimeSamples.empty())
    {
        LOG_WARNING("Collision2D benchmark: no samples collected.");
        return;
    }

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

        << "\n"
        << "--- Geometry population ---\n"

        << "Static geometries: "
        << mBenchmarkTotals.staticGeometryCount << "\n"

        << "Movable geometries: "
        << mBenchmarkTotals.movableGeometryCount << "\n"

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

    LOG_INFO(report.str());

    LOG_INFO(
        "Collision2D benchmark completed. "
        "Interactive operation may now resume.");
}
void StartLevel::AbortBenchmark(const char* reason)
{
    GetCollisionWorld2D().SetStatisticsEnabled(false);

    mBenchmarkPhase = BenchmarkPhase::Finished;

    LOG_WARNING(
        std::string("Collision2D benchmark aborted: ") +
        reason);
}
}