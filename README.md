# CPSC 8190 Ray Marcher

A CPU ray marcher for implicit surfaces and volumes, written for Clemson's CPSC 8190, Physically Based Visual Effects.

> Course project, shared for reference. It isn't packaged to run on other machines, and I don't plan to support it.

![The Stanford Bunny with its ears advected](starter/renders/earAdvection.0119.png)

*The Stanford Bunny with its ears advected while the body stays fixed.*

## What I implemented

- **Ray marching** of implicit shapes, level sets, and volumes, with a ray marcher, renderer, and scene system of my own
- **Shape primitives and CSG operations** for building and combining implicit shapes
- **Level sets built from meshes**, loaded with an OBJ parser
- **Gridless advection** of the Stanford Bunny's ears while the body stays fixed, plus **pyroclastic displacement** of the bunny
- **Procedural noise**, **terrain**, and **deep shadow maps**
- **Volumetric scenes**, including the wisp, noise, and pyroclastic volume renders and the Christmas scene
- **Parameter wedges** for rendering sweeps of a setting
- **Parallel rendering** with OpenMP, writing EXR frames for 120-frame turntables
<!-- TODO: confirm the deep shadow maps and wedges lines, and remove anything that doesn't match the code. -->

## More renders

<p>
  <img src="starter/renders/advection.0100.png" width="49%" alt="Advection frame">
  <img src="starter/renders/christmas.0100.png" width="49%" alt="Christmas scene with a snowman and pine trees">
</p>

*Left: an advection frame. Right: the extra-credit Christmas scene, which still has banding artifacts I didn't have time to fix.*

<p>
  <img src="starter/renders/pyro.png" width="49%" alt="Pyroclastic volume">
  <img src="starter/renders/wisp.png" width="49%" alt="Volumetric wisp">
</p>

*Left: a pyroclastic volume. Right: a volumetric wisp.*

<p>
  <img src="starter/renders/noise.png" width="49%" alt="Volume from procedural noise">
  <img src="starter/renders/terrainGrass.0000.png" width="49%" alt="Terrain with grass">
</p>

*Left: a volume from procedural noise. Right: terrain with grass.*

## Code layout

All of my code is in `src/`. It reaches the course starter code through one header, `src/pbe.h`.

```
src/
├── main.cpp
├── pbe.h              only include for the starter code
├── renderSettings.h   render settings
├── engine/            top-level engine
├── renderer/          renderer
├── rayMarcher/        ray marcher
├── ray/               rays
├── scene/             scene description
├── objects/           lights and meshes
├── shapes/            primitives and CSG operations
├── grid/              3D grid
├── advection/         advection
├── vectorField/       vector fields
├── terrain/           terrain
├── wedges/            parameter wedges
└── util/
    ├── levelset/      level sets
    ├── noise/         procedural noise
    ├── dsm/           deep shadow maps
    ├── objParser.h    OBJ mesh loading
    ├── geom.h         geometry helpers
    └── uTypes.h       shared types
```

## What isn't included

- **The course starter code.** The `base/`, `include/`, `lib/`, and `swig/` folders were provided by the instructor, so they are not in this repo, and the project won't build without them.
- **Models and rendered frames.** Meshes such as the Stanford Bunny keep their original licenses and sources.

## License

The code in `src/` is released under the [MIT License](LICENSE). Use it, change it, and share it however you like. The starter code and models are not covered by it.
