# Assignment 2: Loop Subdivision

For this assignment I finished the implementation for loop subdivision for triangular meshes.

For this we were asked to implement the loop stencils for edge and vertex points.
These also had to work for the boundaries for open meshes. This is implemented on CPU, where in 
a subdivision step a new mesh is created by constructing new vertices by interpolating the existing 
geometry according to the aforementioned loop stencils.

## Isophotes

Isophotes were also implemented. It features adjustable frequency and a toggle 
for fixing the isophote view direction, so the pattern moves with the rotation 
of the mesh.

## Vertex / Edge Selection

Vertex and Edge selection were both implemented. There is a toggle in the UI to switch between vertex and 
edge selection (just like Blender does e.g.). This was implemented by projecting all vertices to screen space when 
you click the display view. On vertex selection the closest vertex within the view that fits a tolerance is chosen. 
For edges the distance to each edge is calculated and the closest is chosen (which means you can click anywhere along the edge).
This unfortunately did require duplicating the storage of vertices in mainView.

# Screenshots
Here it shows a subdivided icosahedron, almost looking like a sphere
<img width="1853" height="1046" alt="Screenshot from 2026-12-08 16-25-22" src="https://github.com/user-attachments/assets/6f8acb26-7d6d-4050-ac38-cd81c9b994d8" />
Here it shows the open cube, the edges remain on their original plane
<img width="1853" height="1046" alt="Screenshot from 2026-12-08 16-24-45" src="https://github.com/user-attachments/assets/21317e4a-a368-4a2d-9953-0e86682ec6c2" />
Here it shows a torus using isophotes
<img width="1853" height="1046" alt="Screenshot from 2026-12-08 16-26-27" src="https://github.com/user-attachments/assets/6f1abf22-dfd2-476e-8d37-717c50e6c24e" />
Here we see the same torus, but with the isophotes fixed to the object rotation
<img width="1853" height="1046" alt="Screenshot from 2026-12-08 16-25-53" src="https://github.com/user-attachments/assets/94694428-2ca3-45cb-a3ad-9d8b5753ecf8" />
Here we see the same torus, with a different isophote frequency
<img width="1853" height="1046" alt="Screenshot from 2026-12-08 16-26-06" src="https://github.com/user-attachments/assets/4c513f74-e15a-4d72-b353-c660487d6899" />
Here we see a vertex selected
<img width="1854" height="1051" alt="Screenshot from 2026-12-13 21-36-50" src="https://github.com/user-attachments/assets/4a0c0866-1f47-4328-89da-b619b4d623aa" />
Here we see an edge selected
<img width="1854" height="1051" alt="Screenshot from 2026-12-13 21-37-33" src="https://github.com/user-attachments/assets/d96e9ddb-47e1-435a-9d86-143a981bd919" />

