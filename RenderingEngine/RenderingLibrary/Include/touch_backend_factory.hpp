// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "i_touch_backend.hpp"
#include "input_event.hpp"

#include <functional>
#include <memory>

namespace rendering_engine
{
/**
 * @brief Platform-specific context for touch backend creation.
 *
 * Contains opaque native handles required by individual
 * touchscreen backend implementations.
 */
struct TouchBackendContext
{
    /// @brief Native application window handle.
    void* nativeWindow = nullptr;
    /// @brief Optional native application context.
    void* nativeApplication = nullptr;
};

/**
 * @brief Callback used to deliver platform-independent
 *        touchscreen events.
 */
using TouchEventCallback = std::function<void(const TouchEvent&)>;

/**
 * @brief Creates the touchscreen backend for the current platform.
 */
class TouchBackendfactory
{
public:
    /**
     * @brief Creates a platform-specific touchscreen backend.
     *
     * @param context Native platform context.
     * @param callback Callback receiving touchscreen events.
     *
     * @return Owned touchscreen backend, or nullptr if
     *         no backend is available for the supplied context
     *         or platform.
     *
     * @note Backend initialization may throw an exception.
     */
    static std::unique_ptr<ITouchBackend> CreateTouchBackend(const TouchBackendContext& context, TouchEventCallback callback);

};

} // namespace rendering_engine