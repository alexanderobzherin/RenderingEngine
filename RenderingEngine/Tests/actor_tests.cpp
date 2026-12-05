#include <gtest/gtest.h>

#include "actor.hpp"
#include "scene.hpp"
#include "scene_manager.hpp"

using namespace rendering_engine;

namespace
{

    class TestActor final : public Actor
    {
    public:
        explicit TestActor(Scene& scene)
            : Actor(scene)
        {
        }

        void SetLifetime(float lifetime)
        {
            mLifetime = lifetime;
        }

        void SetUpdateOnTick(bool enabled)
        {
            bUpdateOnTick = enabled;
        }

        int GetLifetimeExpirationCount() const
        {
            return mLifetimeExpirationCount;
        }

    protected:
        void OnLifetimeIsOver() override
        {
            ++mLifetimeExpirationCount;
        }

    private:
        int mLifetimeExpirationCount = 0;
    };

    class ActorTest : public ::testing::Test
    {
    protected:
        SceneManager sceneManager{ nullptr, nullptr };
        Scene scene{ sceneManager };

        TestActor* actor = nullptr;

        void SetUp() override
        {
            actor = scene.SpawnActor<TestActor>();
        }

        void TearDown() override
        {
            scene.Shutdown();
            actor = nullptr;
        }
    };

} // namespace

TEST_F(ActorTest, InitialState)
{
    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.0f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, UpdateAccumulatesElapsedTime)
{
    actor->Update(0.25f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.25f);

    actor->Update(0.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.75f);

    actor->Update(0.25f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 1.0f);
}

TEST_F(ActorTest, DefaultLifetimeDoesNotExpire)
{
    actor->Update(100.0f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 100.0f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, ZeroLifetimeDoesNotExpire)
{
    actor->SetLifetime(0.0f);

    actor->Update(100.0f);

    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, NegativeLifetimeDoesNotExpire)
{
    actor->SetLifetime(-1.0f);

    actor->Update(100.0f);

    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, RemainsAliveBeforeLifetimeExpires)
{
    actor->SetLifetime(1.0f);

    actor->Update(0.25f);
    actor->Update(0.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.75f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, ExpiresAtLifetimeBoundary)
{
    actor->SetLifetime(1.0f);

    actor->Update(0.75f);

    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);

    actor->Update(0.25f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 1.0f);
    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 1);
}

TEST_F(ActorTest, ExpiresWhenLifetimeIsExceeded)
{
    actor->SetLifetime(1.0f);

    actor->Update(1.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 1.5f);
    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 1);
}

TEST_F(ActorTest, ZeroDeltaTimeDoesNotAdvanceLifetime)
{
    actor->SetLifetime(1.0f);

    actor->Update(0.5f);
    actor->Update(0.0f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.5f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, LifetimeAdvancesWhenUpdateOnTickIsDisabled)
{
    actor->SetUpdateOnTick(false);
    actor->SetLifetime(1.0f);

    actor->Update(0.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.5f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);

    actor->Update(0.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 1.0f);
    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 1);
}

TEST_F(ActorTest, DestroyMarksActorAsPendingDestroy)
{
    EXPECT_FALSE(actor->IsPendingDestroy());

    actor->Destroy();

    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(ActorTest, RepeatedDestroyIsSafe)
{
    actor->Destroy();
    actor->Destroy();

    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}