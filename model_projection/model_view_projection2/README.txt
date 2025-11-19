Assignment 3 – Lighting Pyramid

Overview:
 Used the code from Assignment 12 about pyramid .
 Added perfragment lighting in `a3.cc`, `vshader3.glsl`, and `fshader3.glsl`.

To Build & Run:
1. `make`
2. `./a3`

Controls:
 `w`/`s` uniform scale up and down, `x` `y` `z` rotate axes, arrows translate in X/Z.
 `p` toggles orthographic/perspective.
 `l` Changes light > Directional → Spotlight sources.

Lighting Choices:
 Ambient is always on (RGB products via `setMaterial`).
 Point light at `(1,2,3)` in world space.
 Directional light uses configurable vector.
 Spotlight shares the point origin, configurable cone/exponent.

Shading Model:
 Blinn–Phong perfragment shading (ambient + diffuse + specular).
 Normals per face, normal matrix recomputed each frame for eye space use.

Assumptions:
 Uses the Angel/GLUT framework provided in `model_view_projection2`.
 Single mesh (18 vertices) so no indexing is required.
 No dynamic UI and lighting toggled via keyboard only (using "L").
