// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.
#pragma once

namespace rendering_engine
{
/**
 * @brief Common interface for platform-specific touch backends.
 *
 * Implementations receive native touchscreen input and
 * forward platform-independent touch events to the
 * Input Controller.
 */
class ITouchBackend
{
public:
    virtual ~ITouchBackend() = default;
    /**
     * @brief Processes pending native touchscreen events.
     *
     * Called during the application input-processing frame.
     */
    virtual void PollEvents() = 0;
};

} // namespace rendering_engine
