#include <gtest/gtest.h>

#include "actor.hpp"
#include "actor_2d.hpp"
#include "i_application.hpp"
#include "scene.hpp"
#include "scene_manager.hpp"

#include <functional>
#include <memory>
#include <utility>

using namespace rendering_engine;

namespace
{

    class TestApplication final : public IApplication
    {
    public:
        void Initialize() override {}
        void Run() override {}
        void Update(float) override {}
        void Draw() override {}
        void Shutdown() override {}

        ScreenSettings GetScreenSettings() const override
        {
            return { "SceneTest", false, 800u, 600u };
        }

        FrameMetrics GetFrameMetrics() const override
        {
            return {};
        }

        InputController* GetInputController() override
        {
            return nullptr;
        }
    };

    struct ActorState
    {
        int initialized = 0;
        int updated = 0;
        int lifetimeExpired = 0;
        int shutdown = 0;
        int destroyed = 0;

        float elapsedTime = 0.0f;
    };

    template <typename T>
    class ObservedActor final : public T
    {
    public:
        explicit ObservedActor(Scene& scene)
            : T(scene)
        {
        }

        ~ObservedActor() override
        {
            ++mState->destroyed;
        }

        void Initialize() override
        {
            T::Initialize();

            ++mState->initialized;
        }

        void Update(float deltaTime) override
        {
            ++mState->updated;

            T::Update(deltaTime);

            mState->elapsedTime = this->GetTimeElapsed();

            if (mUpdateAction)
            {
                auto action = std::move(mUpdateAction);
                mUpdateAction = nullptr;

                action();
            }
        }

        void SetLifetime(float lifetime)
        {
            this->mLifetime = lifetime;
        }

        void SetUpdateAction(std::function<void()> action)
        {
            mUpdateAction = std::move(action);
        }

        std::shared_ptr<ActorState> GetState() const
        {
            return mState;
        }

    protected:
        void Shutdown() override
        {
            ++mState->shutdown;

            T::Shutdown();
        }

        void OnLifetimeIsOver() override
        {
            ++mState->lifetimeExpired;

            T::OnLifetimeIsOver();
        }

    private:
        std::shared_ptr<ActorState> mState =
            std::make_shared<ActorState>();

        std::function<void()> mUpdateAction;
    };

    using TestActor = ObservedActor<Actor>;
    using TestActor2D = ObservedActor<Actor2D>;

    class SceneTest : public ::testing::Test
    {
    protected:
        TestApplication application;
        SceneManager sceneManager{ nullptr, &application };
        Scene scene{ sceneManager };

        void TearDown() override
        {
            scene.Shutdown();
        }
    };

} // namespace

TEST_F(SceneTest, SpawnActorInvokesInitialize)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto state = actor->GetState();

    EXPECT_EQ(state->initialized, 1);
    EXPECT_EQ(state->updated, 0);
    EXPECT_EQ(state->shutdown, 0);
    EXPECT_EQ(state->destroyed, 0);
}

TEST_F(SceneTest, SpawnActor2DInvokesInitialize)
{
    auto* actor = scene.SpawnActor2D<TestActor2D>();
    auto state = actor->GetState();

    EXPECT_EQ(state->initialized, 1);
    EXPECT_EQ(state->updated, 0);
    EXPECT_EQ(state->shutdown, 0);
    EXPECT_EQ(state->destroyed, 0);
}

TEST_F(SceneTest, UpdateUpdatesExistingActors)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto* actor2D = scene.SpawnActor2D<TestActor2D>();

    auto state = actor->GetState();
    auto state2D = actor2D->GetState();

    scene.Update(0.25f);

    EXPECT_EQ(state->updated, 1);
    EXPECT_EQ(state2D->updated, 1);

    EXPECT_FLOAT_EQ(state->elapsedTime, 0.25f);
    EXPECT_FLOAT_EQ(state2D->elapsedTime, 0.25f);

    scene.Update(0.5f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_EQ(state2D->updated, 2);

    EXPECT_FLOAT_EQ(state->elapsedTime, 0.75f);
    EXPECT_FLOAT_EQ(state2D->elapsedTime, 0.75f);
}

TEST_F(SceneTest, ActorSpawnedDuringUpdateIsUpdatedOnNextFrame)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto state = actor->GetState();

    std::shared_ptr<ActorState> spawnedState;

    actor->SetUpdateAction([&]()
        {
            auto* spawnedActor = scene.SpawnActor<TestActor>();
            spawnedState = spawnedActor->GetState();
        });

    scene.Update(0.25f);

    ASSERT_NE(spawnedState, nullptr);

    EXPECT_EQ(state->updated, 1);
    EXPECT_EQ(spawnedState->initialized, 1);
    EXPECT_EQ(spawnedState->updated, 0);
    EXPECT_FLOAT_EQ(spawnedState->elapsedTime, 0.0f);

    scene.Update(0.5f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_EQ(spawnedState->updated, 1);
    EXPECT_FLOAT_EQ(spawnedState->elapsedTime, 0.5f);
}

TEST_F(SceneTest, Actor2DSpawnedDuringUpdateIsUpdatedOnNextFrame)
{
    auto* actor = scene.SpawnActor2D<TestActor2D>();
    auto state = actor->GetState();

    std::shared_ptr<ActorState> spawnedState;

    actor->SetUpdateAction([&]()
        {
            auto* spawnedActor = scene.SpawnActor2D<TestActor2D>();
            spawnedState = spawnedActor->GetState();
        });

    scene.Update(0.25f);

    ASSERT_NE(spawnedState, nullptr);

    EXPECT_EQ(state->updated, 1);
    EXPECT_EQ(spawnedState->initialized, 1);
    EXPECT_EQ(spawnedState->updated, 0);
    EXPECT_FLOAT_EQ(spawnedState->elapsedTime, 0.0f);

    scene.Update(0.5f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_EQ(spawnedState->updated, 1);
    EXPECT_FLOAT_EQ(spawnedState->elapsedTime, 0.5f);
}

TEST_F(SceneTest, PendingDestroyActorIsNotUpdated)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto state = actor->GetState();

    actor->Destroy();

    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(state->shutdown, 0);
    EXPECT_EQ(state->destroyed, 0);

    scene.Update(0.25f);

    EXPECT_EQ(state->updated, 0);
    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);
}

TEST_F(SceneTest, PendingDestroyActor2DIsNotUpdated)
{
    auto* actor = scene.SpawnActor2D<TestActor2D>();
    auto state = actor->GetState();

    actor->Destroy();

    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(state->shutdown, 0);
    EXPECT_EQ(state->destroyed, 0);

    scene.Update(0.25f);

    EXPECT_EQ(state->updated, 0);
    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);
}

TEST_F(SceneTest, ExpiredActorIsRemovedAfterUpdate)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto state = actor->GetState();

    actor->SetLifetime(1.0f);

    scene.Update(0.75f);

    EXPECT_EQ(state->updated, 1);
    EXPECT_EQ(state->lifetimeExpired, 0);
    EXPECT_EQ(state->shutdown, 0);
    EXPECT_EQ(state->destroyed, 0);

    scene.Update(0.25f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_FLOAT_EQ(state->elapsedTime, 1.0f);
    EXPECT_EQ(state->lifetimeExpired, 1);
    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);

    scene.Update(0.5f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_EQ(state->lifetimeExpired, 1);
    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);
}

TEST_F(SceneTest, ExpiredActor2DIsRemovedAfterUpdate)
{
    auto* actor = scene.SpawnActor2D<TestActor2D>();
    auto state = actor->GetState();

    actor->SetLifetime(1.0f);

    scene.Update(0.75f);

    EXPECT_EQ(state->updated, 1);
    EXPECT_EQ(state->lifetimeExpired, 0);
    EXPECT_EQ(state->shutdown, 0);
    EXPECT_EQ(state->destroyed, 0);

    scene.Update(0.25f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_FLOAT_EQ(state->elapsedTime, 1.0f);
    EXPECT_EQ(state->lifetimeExpired, 1);
    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);

    scene.Update(0.5f);

    EXPECT_EQ(state->updated, 2);
    EXPECT_EQ(state->lifetimeExpired, 1);
    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);
}

TEST_F(SceneTest, ActorDestroyedDuringUpdateIsNotUpdated)
{
    auto* first = scene.SpawnActor<TestActor>();
    auto* second = scene.SpawnActor<TestActor>();

    auto firstState = first->GetState();
    auto secondState = second->GetState();

    first->SetUpdateAction([second]()
        {
            second->Destroy();
        });

    scene.Update(0.25f);

    EXPECT_EQ(firstState->updated, 1);
    EXPECT_EQ(firstState->destroyed, 0);

    EXPECT_EQ(secondState->updated, 0);
    EXPECT_EQ(secondState->shutdown, 1);
    EXPECT_EQ(secondState->destroyed, 1);
}

TEST_F(SceneTest, Actor2DDestroyedDuringUpdateIsNotUpdated)
{
    auto* first = scene.SpawnActor2D<TestActor2D>();
    auto* second = scene.SpawnActor2D<TestActor2D>();

    auto firstState = first->GetState();
    auto secondState = second->GetState();

    first->SetUpdateAction([second]()
        {
            second->Destroy();
        });

    scene.Update(0.25f);

    EXPECT_EQ(firstState->updated, 1);
    EXPECT_EQ(firstState->destroyed, 0);

    EXPECT_EQ(secondState->updated, 0);
    EXPECT_EQ(secondState->shutdown, 1);
    EXPECT_EQ(secondState->destroyed, 1);
}

TEST_F(SceneTest, ShutdownDestroysRemainingActors)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto* actor2D = scene.SpawnActor2D<TestActor2D>();

    auto state = actor->GetState();
    auto state2D = actor2D->GetState();

    scene.Shutdown();

    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);

    EXPECT_EQ(state2D->shutdown, 1);
    EXPECT_EQ(state2D->destroyed, 1);
}

TEST_F(SceneTest, ShutdownProcessesPendingDestruction)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto* actor2D = scene.SpawnActor2D<TestActor2D>();

    auto state = actor->GetState();
    auto state2D = actor2D->GetState();

    actor->Destroy();
    actor2D->Destroy();

    EXPECT_EQ(state->destroyed, 0);
    EXPECT_EQ(state2D->destroyed, 0);

    scene.Shutdown();

    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);

    EXPECT_EQ(state2D->shutdown, 1);
    EXPECT_EQ(state2D->destroyed, 1);
}

TEST_F(SceneTest, RepeatedShutdownIsSafe)
{
    auto* actor = scene.SpawnActor<TestActor>();
    auto* actor2D = scene.SpawnActor2D<TestActor2D>();

    auto state = actor->GetState();
    auto state2D = actor2D->GetState();

    scene.Shutdown();
    scene.Shutdown();

    EXPECT_EQ(state->shutdown, 1);
    EXPECT_EQ(state->destroyed, 1);

    EXPECT_EQ(state2D->shutdown, 1);
    EXPECT_EQ(state2D->destroyed, 1);
}

TEST_F(SceneTest, GetScreenSettingsReturnsApplicationSettings)
{
    const auto expected = application.GetScreenSettings();
    const auto actual = scene.GetScreenSettings();

    EXPECT_EQ(actual.name, expected.name);
    EXPECT_EQ(actual.isFullScreen, expected.isFullScreen);
    EXPECT_EQ(actual.width, expected.width);
    EXPECT_EQ(actual.height, expected.height);
}