# Assignment 3: Catmul;-Clark Subdivision

for this assignment I implemented a limit projection for Catmull-Clark subdivision and the tesselation of 4x4 regular patches using both cubic B-splines and cubic Bézier patches. One additional feature was implemented: the true normals of the tessellated mesh are passed to the fragment shader.

## Limit projection
To project the points from the current subdivision level onto the subdivision limit the limit stencil from the paper by Loop et al. (2009) was applied. The mesh is uploaded to the GPU with the replaced set of vertices. No other changes had to be made since edges and faces are defined based on these vertices, and the mesh stays topologically identical under this projection.

## Tessellation of regular patches
To perform tessellation on regular patches, we first have to gather patches. On the cpu in the TesselationRenderer 16 points are gathered for each face of the mesh. If a patch is not regular, it is discarded. In the case of Bézier patchess, the TCS calculates new control points by weighting the patch vertices. For B-splines the points
just get passed through. The TES calculates the applicable basis functions and applies them to the grid points to calculate the output vertices.


## True normals
At the end of the tessellation evaluation shader the derivatives of the surface in the u- and v- directions are used to calculate the analytical normal for each final vertex. This is then passed onto the fragment shader through vertnormals_te.

## Screenshots


## AI disclaimer
Claude AI (free model) was used to adjust the .ui file and to construct the matrices/basis functions for the tessellation shader.