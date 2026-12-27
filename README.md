# Polygon collisions in C++ and raylib

Two polygons can have overlapping bounding boxes and still miss each other. This demo draws the outlines so you can see the gap.

[Move the diamonds in your browser](https://siempre-2004.github.io/projects/mini-games.html). Start with B where it is. The boxes already overlap. Slide B left until the separating axis test agrees.

## Start with squares

Open [playground.sln](playground.sln) in Visual Studio 2022 with Desktop development with C++. Choose **Debug / x64** and press F5. The raylib headers and library are in `vendor/raylib/`.

The demo starts with a mix of shapes. For a simpler test, [fork the project](https://github.com/siempre-2004/PolyCollision_VisualStudio/fork) and find this line in [Application::Init](playground/src/application.cpp).

```cpp
int numSides = rand() % 8 + 4;
```

Replace it with `int numSides = 4;` and rebuild. Every polygon now has four sides instead of a random count from 4 to 11. Try three next.

## Where the test happens

Set a breakpoint in [is_separated](playground/src/collision.cpp). It projects both polygons onto one axis and compares the intervals. A single gap rules out a collision. For convex polygons, testing the edge normals of both shapes is enough.

[application.cpp](playground/src/application.cpp) handles the response. Space controls the scale animation, so use the debugger to stop the whole simulation.
