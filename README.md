## 3D Maze
This is a basic render engine in C++ and OpenGL. It renders a scene and
supports input to navigate the scene. Scenes and assets are stored in the
assets/ directory. Scenes are defined in an XML file, the valid syntax for a
scene is in misc/scene_validate.xsd.

Scenes can define:
 - The camera position and orientation.
 - Assets to include in the scene.
   - Shaders for said assets.
   - Textures to be applied to the assets.
   - Transformations to stretch, resize, or translate the assets.
 - Light positions, orientations, color, angle, etc.

The overall intention of this render engine is to create a simple maze game.
At its current state it can render a scene.
Desired enhancements to make the maze game complete are:
  - Wall collison detection.
  - Maze generation.
  - Menu gui elements.
  - Events to handle starting and finding the exit of the maze.
  - Sound

In its current form the project is using an Entity-Component architecture to
handle the composition of scene elements. A Listener/Event dispatcher cross
system communication scheme is used for event driven development. However it
currently just supports pausing the game and resizing the screen.

A home made testing framework is here, it was based on google test so it relies
heavily on macros to get a similar usage experience. The code for the testing
framework lives in test_harness/ the tests themselves live in test/. To execute
the tests first run the ./full_make.sh script and then executing the ./test
binary.

# Build
Build with cmake:
```
cmake -S . -B build
cmake --build build
cmake --build build --target tags
```

Or use the build scripts:
./full_make.sh -- build the full project from start to finish.
./partial_make.sh -- compile small changes.

Full make will create a tags file which is useful for VIM.

# Controls
w - move forward (w.r.t. camera lookat direction)
a - move leftward
s - move backward
d - move rightward
space - move up
left ctrl - move down
left shift + other movement key - increase movement speed
esc - pauses and releases the cursor.
q - quit

![Example Image](assets/example.png "Demo Image")

# Dependencies
The following libraries are needed to compile and execute.
[GLFW3](https://www.glfw.org/)
[OpenGL](https://www.opengl.org/)
[GLEW](https://glew.sourceforge.net/)
[LibXml2](https://github.com/gnome/libxml2)
[assimp](https://github.com/assimp/assimp)

The following are third party libraries that are included in the third_party/
directory. I would like to be clear that in this submission I do not take
credit for the code in this directory. It is third party and is included for
convenience.
[glm](https://github.com/g-truc/glm)
[Dear ImGui](https://github.com/ocornut/imgui)
[stb_image.h](https://github.com/nothings/stb/tree/)
