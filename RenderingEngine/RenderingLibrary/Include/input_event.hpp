// This file is part of the Rendering Engine project.
// Author: Alexander Obzherin <alexanderobzherin@gmail.com>
// Copyright (c) 2021-2027 Alexander Obzherin
// Distributed under the terms of the zlib License. See LICENSE.md for details.

#pragma once

#include "input_key.hpp"

#include <variant>
#include <glm/glm.hpp>
#include <cstdint>

namespace rendering_engine
{
/**
 * @brief Identifies a mouse button.
 */
enum class MouseButton
{
    Left,
    Right,
    Middle
};
/**
 * @brief Describes an input button or key action.
 *
 * Repeat represents a repeated press while a key is held down.
 */
enum class InputAction
{
    Press,
    Release,
    Repeat
};
/**
 * @brief Describes a keyboard input event.
 */
struct KeyEvent
{
    Key key;
    InputAction action;
};
/**
 * @brief Describes a mouse button event.
 *
 * The cursor coordinates are relative to the application window.
 */
struct MouseButtonEvent
{
    MouseButton button;
    InputAction action;

    double x = 0.0;
    double y = 0.0;
};
/**
 * @brief Describes a mouse cursor movement event.
 *
 * Coordinates are relative to the application window.
 */
struct MouseMoveEvent
{
    double x;
    double y;
};
/**
 * @brief Describes a mouse wheel scrolling event.
 *
 * Horizontal and vertical offsets indicate scrolling direction
 * and magnitude.
 */
struct MouseScrollEvent
{
    double xOffset;
    double yOffset;
};

/**
 * @brief Identifies a touch contact during its lifetime.
 */
using TouchId = std::uint64_t;

/**
 * @brief Describes the lifecycle phase of a touch contact.
 */
enum class TouchPhase
{
    Started,
    Moved,
    Ended,
    Cancelled
};

/**
 * @brief Describes a touchscreen contact event.
 *
 * The touch ID remains stable while the contact is active.
 * Coordinates are relative to the application window,
 * with the origin at the top-left corner.
 */
struct TouchEvent
{
    TouchId id;
    TouchPhase phase;
    glm::vec2 position;
};

/**
 * @brief Variant containing one of the supported input event types.
 *
 * Allows applications to process different input events
 * through a common interface.
 */
using InputEvent = std::variant<
    KeyEvent,
    MouseButtonEvent,
    MouseMoveEvent,
    MouseScrollEvent,
    TouchEvent
>;

/**
 * @brief Identifies the source of a pointer interaction.
 */
enum class PointerType
{
    Mouse,
    Touch
};

/**
 * @brief Describes the phase of a pointer interaction.
 */
enum class PointerAction
{
    Press,
    Move,
    Release,
    Cancel
};

/**
 * @brief Device-independent pointer event.
 *
 * Coordinates are expressed in screen space.
 * The pointer ID identifies an individual mouse or touch contact.
 */
struct PointerEvent2D
{
    PointerType type;
    std::uint64_t pointerId;
    PointerAction action;
    glm::vec2 screenPosition;
};

} // namespace rendering_engine