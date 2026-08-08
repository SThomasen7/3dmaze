## 3D Maze
This is a basic render engine in C++ and OpenGL. It renders a scene and supports input to navigate the scene.
Assets are loaded, textures, and dynamic lights can be rendered.

The intention of this progress is to eventually create a portfolio maze game. For now however it is a hobby renderer portfolio project.

Currently this supports:
- Camera navigation controls, WASD for movement, mouse for panning, left control / space to move along the y axis, and left shift to increase the movement speed.
- Dynamically load scenes and textures using XML.
- Spotlight rendering.
- Texture / Normal mapping.
- Asset loading using Assimp.
- Event-listener communication system.
- Entity-Component object creation architecture.

Build with cmake:
```
cmake -S . -B build
cmake --build build
cmake --build --build --target tags 
```

![Example Image](assets/example.png "Demo Image")

Note that the textures and assets are not uploaded in this repository.
