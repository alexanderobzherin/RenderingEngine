// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

#include "input_event.hpp"
#include "i_touch_backend.hpp"

#include <cstdint>
#include <functional>

struct _XDisplay;

namespace rendering_engine
{

/**
 * @brief Native touchscreen backend for Linux and FreeBSD
 *        using XInput2 on X11.
 *
 * Requires XInput2 version 2.2 or later.
 * Owns a separate X11 display connection.
 */
class XInput2TouchBackend final : public ITouchBackend
{
public:
    using TouchEventCallback = std::function<void(const TouchEvent&)>;
    /**
     * @brief Initializes native touchscreen event acquisition.
     *
     * @param x11WindowId Native X11 window identifier.
     * @param callback Callback receiving translated touch events.
     */
    explicit XInput2TouchBackend(std::uint64_t x11WindowId, TouchEventCallback callback);

    ~XInput2TouchBackend();

    XInput2TouchBackend(const XInput2TouchBackend&) = delete;
    XInput2TouchBackend& operator=(const XInput2TouchBackend&) = delete;

    XInput2TouchBackend(XInput2TouchBackend&&) = delete;
    XInput2TouchBackend& operator=(XInput2TouchBackend&&) = delete;

    /**
     * @brief Polls pending XInput2 events.
     *
     * For each received touch event, invokes the callback
     * supplied during construction.
     *
     * Call once per application input-processing frame.
     */
    void PollEvents() override;

private:
    // Opaque X11 Display pointer.
    // Keeps X11 headers out of this interface.
    ::_XDisplay* mDisplay = nullptr;

    int mOpcode = 0;

    TouchEventCallback mCallback;
};

} // namespace rendering_engine
