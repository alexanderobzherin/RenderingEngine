# Input Controller Guide

## Overview

The Input Controller provides access to keyboard, mouse, and touchscreen input in Rendering Engine applications.

It allows applications to query the current state of input devices, detect input transitions, process individual input events, and respond to mouse and touchscreen interactions with 2D objects.

Native touchscreen input supports multiple simultaneous contacts, each identified by an independent touch ID.

## 1. Accessing the Input Controller

`InputController` can be accessed directly from a scene:

```cpp
const auto* input = GetInputController();
```

From an actor, access it through the owning scene:

```cpp
const auto* input = GetScene().GetInputController();
```

Input states are normally queried during the application's update cycle.

**API:** [input_controller.hpp](../RenderingEngine/RenderingLibrary/Include/input_controller.hpp)

## 2. Keyboard Input

The controller provides three methods for querying individual key states:

| Method | Description |
|---|---|
| `IsKeyPressed(Key)` | True if the key was pressed during the current frame |
| `IsKeyDown(Key)` | True while the key is held down |
| `IsKeyReleased(Key)` | True if the key was released during the current frame |

Example:

```cpp
const auto* input = GetScene().GetInputController();

if (input->IsKeyPressed(Key::A))
{
    // Key A was pressed this frame
}

if (input->IsKeyDown(Key::A))
{
    // Key A is currently held down
}

if (input->IsKeyReleased(Key::A))
{
    // Key A was released this frame
}
```

The `Key` enumeration defines identifiers for supported keyboard keys.

**Example:** [PCKeyboardKeyActor::Update()](../ContentExamples/InputKeyboardMouse/Source/pc_keyboard_key_actor.cpp)

## 3. Mouse Input

### Mouse Buttons

Mouse buttons can be queried similarly to keyboard keys:

```cpp
const auto* input = GetScene().GetInputController();

if (input->IsMouseButtonPressed(MouseButton::Left))
{
    // Left button pressed
}

if (input->IsMouseButtonReleased(MouseButton::Left))
{
    // Left button released
}

if (input->IsMouseButtonDown(MouseButton::Right))
{
    // Right button is held down
}
```

### Cursor Position

Read the current cursor position:

```cpp
const double x = input->GetMouseX();
const double y = input->GetMouseY();
```

Coordinates are relative to the application window, with the origin at its top-left corner.

### Mouse Movement and Dragging

InputController provides accumulated relative mouse movement
through GetMouseDelta().

GetMouseDragDelta() provides accumulated mouse movement
occurring while a specified mouse button is held.

Both displacement values are reset at the beginning
of each input frame.

These methods can be used to implement camera navigation,
object dragging and other relative input interactions
without maintaining additional application-side drag states.

### Mouse Wheel

Read the scroll offsets accumulated during the current frame:

```cpp
const double scrollX = input->GetMouseScrollX();
const double scrollY = input->GetMouseScrollY();
```

Positive and negative vertical offsets indicate scrolling direction.

**Example:** [PCMouseActor::Update()](../ContentExamples/InputKeyboardMouse/Source/pcmouse_actor.cpp)

## 4. Touchscreen Input

The Input Controller supports native touchscreen input, including multiple simultaneous touch contacts.

Each contact is identified by a `TouchId` that remains stable throughout its active lifetime.

### Touch Contact State

| Method | Description |
|---|---|
| `IsTouchActive(id)` | True while the contact is active |
| `GetTouchPosition(id)` | Returns a pointer to the current contact position, or `nullptr` if the contact is not active |
| `GetActiveTouches()` | Returns all currently active contacts and their positions |
| `IsTouchStarted(id)` | True if the contact started during the current frame |
| `IsTouchEnded(id)` | True if the contact ended during the current frame |
| `IsTouchCancelled(id)` | True if the contact was cancelled during the current frame |

Example:

```cpp
const auto* input = GetScene().GetInputController();

if (input)
{
    for (const auto& [id, position] : input->GetActiveTouches())
    {
        if (input->IsTouchStarted(id))
        {
            // A new contact started during this frame.
        }

        // Process the current position of the active contact.
    }
}
```

Touch positions are relative to the application window, with the origin at its top-left corner.

The X-coordinate increases from left to right, and the Y-coordinate increases from top to bottom.

Active touch state persists across frames. Touch transition states are cleared at the beginning of each input frame.

### Touch Events

Individual touchscreen events are represented by `TouchEvent`:

```cpp
struct TouchEvent
{
    TouchId id;
    TouchPhase phase;
    glm::vec2 position;
};
```

The `TouchPhase` enumeration describes the contact lifecycle:

| Phase | Description |
|---|---|
| `Started` | A new touch contact begins |
| `Moved` | The position of an active contact changes |
| `Ended` | The contact ends normally |
| `Cancelled` | The contact is interrupted or cancelled |

Applications can process individual touch events through the current frame's event collection:

```cpp
const auto* input = GetScene().GetInputController();

if (input)
{
    for (const auto& event : input->GetEvents())
    {
        if (const auto* touch = std::get_if<TouchEvent>(&event))
        {
            switch (touch->phase)
            {
            case TouchPhase::Started:
                // Contact started.
                break;

            case TouchPhase::Moved:
                // Contact position changed.
                break;

            case TouchPhase::Ended:
                // Contact ended.
                break;

            case TouchPhase::Cancelled:
                // Contact cancelled.
                break;
            }
        }
    }
}
```

Use the active touch state for continuous contact tracking and the event collection when individual lifecycle transitions must be processed.

References and pointers returned by touch state queries should not be retained across input updates.

### Screen-to-World Coordinate Conversion

Touch coordinates can be converted into 2D world coordinates using the active camera:

```cpp
const auto camera = GetScene().GetActiveCamera2D();

if (camera)
{
    const glm::vec2 worldPosition = camera->ScreenToWorld(touch->position);
}
```

This allows actors and graphical effects to be positioned at physical touch locations while respecting the active camera transformation.

### Platform Support

Native touchscreen input is currently implemented through XInput2 on Linux and FreeBSD using X11.

The backend requires XInput2 version 2.2 or later.

Windows currently supports keyboard and mouse input but does not provide a native touchscreen backend.

Physical touchscreen calibration and display orientation must be configured at the operating system level. Applications should not introduce hardware-specific coordinate corrections.

**API:** [input_controller.hpp](../RenderingEngine/RenderingLibrary/Include/input_controller.hpp), [input_event.hpp](../RenderingEngine/RenderingLibrary/Include/input_event.hpp)

**Example:** [InputTouchScreen](../ContentExamples/InputTouchScreen/README.md)

**Hardware configuration:** [HMI Reference Platform](HMI/reference_platform.md)

## 5. Interactive 2D Objects

Rendering Engine supports mouse and touchscreen interaction with 2D objects through physical geometry and `InteractionRouter2D`.

This can be used to implement interactive buttons, control panels, and other graphical interface elements without requiring device-specific interaction logic.

### Enable Physical Geometry

Create a `Rectangle2D` with physical geometry enabled:

```cpp
Rectangle2D::Properties properties;

properties.size = {50.0f, 50.0f};
properties.physical.collisionEnabled = true;
properties.physical.geometryType =
    PhysicalGeometryType::Rectangle;
properties.physical.mobility = Mobility::Static;

auto* rectangle = CreateSubobject<Rectangle2D>(properties);
```

Retrieve the rectangle's physical geometry:

```cpp
auto* geometry = rectangle->GetPhysicalGeometry();
```

### Register Interaction Callbacks

Register the geometry with the scene's interaction router:

```cpp
auto onPressed = [this]()
{
    OnButtonPressed();
};

auto onReleased = [this](bool releasedInside)
{
    OnButtonReleased();
};

auto onCancelled = [this]()
{
    OnButtonReleased();
};

GetScene().GetInteractionRouter2D().RegisterTarget(
    geometry,
    {onPressed, onReleased, onCancelled}
);
```

The callbacks are invoked when a mouse or touchscreen pointer interacts with the registered geometry:

| Callback | Description |
|---|---|
| `onPressed` | Left mouse button pressed or touch contact started inside the target |
| `onReleased` | Mouse button released or touch contact ended; `releasedInside` indicates whether the pointer remains inside the target |
| `onCancelled` | Active interaction cancelled, for example when the target is unregistered |

### Pointer Capture and Multi-Touch

The interaction router maintains independent captures for mouse and touchscreen pointers.

When a pointer presses an interactive target, the target remains captured by that pointer until the interaction ends or is cancelled.

Moving outside the target does not release the capture. The release callback reports whether the final pointer position is inside the target.

Multiple touch contacts can interact with different targets simultaneously. However, each target can be captured by only one pointer at a time.

Mouse and touchscreen pointers are identified independently, even when their numeric identifiers are equal.

The interaction router handles coordinate conversion, hit-testing, and pointer capture automatically.

**API:** [interaction_router_2d.hpp](../RenderingEngine/RenderingLibrary/Include/interaction_router_2d.hpp)

**Example:** [PCKeyboardKeyActor::SetButtonShape()](../ContentExamples/InputKeyboardMouse/Source/pc_keyboard_key_actor.cpp)

## 6. Input Events

Besides querying input states, applications can access the events collected during the current frame:

```cpp
const auto* input = GetScene().GetInputController();

for (const auto& event : input->GetEvents())
{
    if (const auto* keyEvent = std::get_if<KeyEvent>(&event))
    {
        // Process keyboard event
    }
    else if (const auto* mouseEvent =
                 std::get_if<MouseButtonEvent>(&event))
    {
        // Process mouse button event
    }
}
```

Input events include keyboard actions, mouse button actions,
cursor movement, scrolling, and touchscreen contact events.

Events are available during the current update frame. Use state queries for ordinary key and button handling, and the event collection when individual input events are needed.

**API:** [input_event.hpp](../RenderingEngine/RenderingLibrary/Include/input_event.hpp)

## 7. Example Applications

### InputKeyboardMouse

The [InputKeyboardMouse example](../ContentExamples/InputKeyboardMouse/README.md) demonstrates keyboard and mouse input, including interactive 2D objects, in a complete graphical application.

Its main components are:

- [PCKeyboardActor](../ContentExamples/InputKeyboardMouse/Source/pckeyboard_actor.cpp) — creates the virtual keyboard layout.
- [PCKeyboardKeyActor](../ContentExamples/InputKeyboardMouse/Source/pc_keyboard_key_actor.cpp) — responds to physical key presses and mouse interactions.
- [PCMouseActor](../ContentExamples/InputKeyboardMouse/Source/pcmouse_actor.cpp) — visualizes mouse buttons, cursor position, and scrolling.
- [StartLevel](../ContentExamples/InputKeyboardMouse/Source/start_level.cpp) — creates and arranges the actors within the scene.

### InputTouchScreen

The [InputTouchScreen example](../ContentExamples/InputTouchScreen/README.md) demonstrates native touchscreen input, including multiple simultaneous touch contacts, screen coordinate visualization, and animated graphical effects at contact positions.

The application also supports mouse button input, allowing it to be explored on systems without a touchscreen.

Its main components are:

- [TouchScreenManager](../ContentExamples/InputTouchScreen/Source/touch_screen_manager.cpp) — processes touchscreen and mouse input events, converts screen coordinates into world coordinates, and spawns visual feedback actors.
- [TouchEffectActor](../ContentExamples/InputTouchScreen/Source/touch_effect_actor.cpp) — renders animated expanding-circle effects at contact positions using a custom material.
- [TouchCoordinatesActor](../ContentExamples/InputTouchScreen/Source/touch_coordinates_actor.cpp) — displays the screen coordinates of individual contacts.
- [StartLevel](../ContentExamples/InputTouchScreen/Source/start_level.cpp) — initializes the demonstration scene.

The application was validated on the physical industrial touchscreen of the Rendering Engine HMI Reference Platform.

## Related Documentation

- [Application Development Guide](application_development_guide.md)
- [InputKeyboardMouse Example](../ContentExamples/InputKeyboardMouse/README.md)
- [InputTouchScreen Example](../ContentExamples/InputTouchScreen/README.md)
- [HMI Reference Platform](HMI/reference_platform.md)
