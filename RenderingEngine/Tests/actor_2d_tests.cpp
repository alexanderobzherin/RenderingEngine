#include <gtest/gtest.h>

#include "actor_2d.hpp"
#include "scene.hpp"
#include "scene_manager.hpp"

using namespace rendering_engine;

namespace
{

    class TestActor2D final : public Actor2D
    {
    public:
        explicit TestActor2D(Scene& scene)
            : Actor2D(scene)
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

    class Actor2DTest : public ::testing::Test
    {
    protected:
        SceneManager sceneManager{ nullptr, nullptr };
        Scene scene{ sceneManager };

        TestActor2D* actor = nullptr;

        void SetUp() override
        {
            actor = scene.SpawnActor2D<TestActor2D>();
        }

        void TearDown() override
        {
            scene.Shutdown();
            actor = nullptr;
        }
    };

} // namespace

TEST_F(Actor2DTest, InitialState)
{
    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.0f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, UpdateAccumulatesElapsedTime)
{
    actor->Update(0.25f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.25f);

    actor->Update(0.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.75f);

    actor->Update(0.25f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 1.0f);
}

TEST_F(Actor2DTest, DefaultLifetimeDoesNotExpire)
{
    actor->Update(100.0f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 100.0f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, ZeroLifetimeDoesNotExpire)
{
    actor->SetLifetime(0.0f);

    actor->Update(100.0f);

    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, NegativeLifetimeDoesNotExpire)
{
    actor->SetLifetime(-1.0f);

    actor->Update(100.0f);

    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, RemainsAliveBeforeLifetimeExpires)
{
    actor->SetLifetime(1.0f);

    actor->Update(0.25f);
    actor->Update(0.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.75f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, ExpiresAtLifetimeBoundary)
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

TEST_F(Actor2DTest, ExpiresWhenLifetimeIsExceeded)
{
    actor->SetLifetime(1.0f);

    actor->Update(1.5f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 1.5f);
    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 1);
}

TEST_F(Actor2DTest, ZeroDeltaTimeDoesNotAdvanceLifetime)
{
    actor->SetLifetime(1.0f);

    actor->Update(0.5f);
    actor->Update(0.0f);

    EXPECT_FLOAT_EQ(actor->GetTimeElapsed(), 0.5f);
    EXPECT_FALSE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, LifetimeAdvancesWhenUpdateOnTickIsDisabled)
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

TEST_F(Actor2DTest, DestroyMarksActorAsPendingDestroy)
{
    EXPECT_FALSE(actor->IsPendingDestroy());

    actor->Destroy();

    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}

TEST_F(Actor2DTest, RepeatedDestroyIsSafe)
{
    actor->Destroy();
    actor->Destroy();

    EXPECT_TRUE(actor->IsPendingDestroy());
    EXPECT_EQ(actor->GetLifetimeExpirationCount(), 0);
}