<p align="center">
  <img src="Docs/Images/InputTouchScreen.gif" alt="Input Touchscreen Demo" width="600"/>
</p>

# InputTouchScreen

This example demonstrates native touchscreen input in Rendering Engine, including multiple simultaneous touch contacts and graphical feedback at physical touch positions.

The application visualizes touch contacts by spawning animated expanding-circle effects and displaying the corresponding screen coordinates. Mouse button presses are also supported, allowing the example to be explored without a touchscreen.

## Features

- **Touchscreen input:** Processes native touchscreen contact events through the Input Controller.
- **Multi-touch:** Visualizes multiple simultaneous touch contacts independently.
- **Mouse input:** Provides the same graphical feedback for mouse button presses.
- **Touch coordinates:** Displays the window-relative coordinates of individual contacts.
- **Screen-to-world conversion:** Positions graphical effects using the active 2D camera.
- **Custom materials:** Uses a shader-based material to render animated expanding circles.
- **Actor lifetime management:** Automatically removes graphical effects and coordinate labels when their configured lifetimes expire.

## Try It

Launch the application and touch different areas of the screen.

Try tapping multiple locations simultaneously to observe independent graphical effects and coordinate labels.

On systems without native touchscreen support, use mouse button presses to explore the application.

## Platform Support

Native touchscreen input is currently supported on Linux and FreeBSD through XInput2 on X11.

The example can also be used on Windows with mouse input.

The application was validated on the physical industrial touchscreen of the Rendering Engine HMI Reference Platform.

## Implementation

The example uses `InputController` to process touchscreen and mouse button events during scene updates.

`TouchScreenManager` processes incoming events and converts window-relative coordinates into 2D world coordinates using the active camera.

Each new contact creates a `TouchEffectActor` and a `TouchCoordinatesActor`.

The graphical effect uses a custom material with dynamically updated parameters, while the coordinate actor displays the original screen coordinates.

Both actors use the engine's automatic lifetime management mechanism.

### Source Files

| File                                                              | Description                                                                     |
| ----------------------------------------------------------------- | ------------------------------------------------------------------------------- |
| [start_level.cpp](Source/start_level.cpp)                         | Initializes the demonstration scene                                             |
| [touch_screen_manager.cpp](Source/touch_screen_manager.cpp)       | Processes input events, spawns graphical effects, and manages coordinate labels |
| [touch_effect_actor.cpp](Source/touch_effect_actor.cpp)           | Implements animated expanding-circle effects using a custom material            |
| [touch_coordinates_actor.cpp](Source/touch_coordinates_actor.cpp) | Displays contact coordinates and manages label fading                           |

### Material and Shaders

| File                                                                            | Description                                                 |
| ------------------------------------------------------------------------------- | ----------------------------------------------------------- |
| [ExpandingCirclesMaterial.json](Assets/Materials/ExpandingCirclesMaterial.json) | Defines the custom material and its configurable parameters |
| [ExpandingCircles.vert](Assets/Shaders/ExpandingCircles/ExpandingCircles.vert)  | Vertex shader for the graphical effect                      |
| [ExpandingCircles.frag](Assets/Shaders/ExpandingCircles/ExpandingCircles.frag)  | Fragment shader implementing the expanding-circle effect    |

## Documentation

See the [Input Controller Guide](../../Doc/input_controller_guide.md) for API usage, code examples, touchscreen input processing, and interactive 2D objects.

See the [HMI Reference Platform](../../Doc/HMI/reference_platform.md) for physical touchscreen configuration, runtime dependencies, and application deployment.
