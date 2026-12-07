# Curve subdivision visualization

This visualization implements spline subdivision on both CPU and GPU.

# Running instructions

build the program using the 'CMakeLists.txt'. 

run
```
./build/SubdivCurves
```

# Screenshots

Curvature visualization

<img width="1848" height="1030" alt="Screenshot from 2026-12-07 14-18-46" src="https://github.com/user-attachments/assets/08e9eb88-e27f-4e6d-8382-73aa07076b35" />

Highlighting for affected part of curve for cpu subdivision. Using alternative mask.

<img width="1848" height="1030" alt="Screenshot from 2026-12-07 14-19-31" src="https://github.com/user-attachments/assets/5273bc18-0c5e-4fe0-bb15-d7c2878062ea" />

GPU tesselation for cubic B-splines

<img width="1848" height="1030" alt="Pasted image" src="https://github.com/user-attachments/assets/912b8e07-aab6-42cf-8c24-a902fe4a51b7" />

GPU tesselation for quadratic B-splines

<img width="1848" height="1030" alt="Pasted image (2)" src="https://github.com/user-attachments/assets/052b0f88-02d1-4b11-8c4a-63353c6774fa" />
