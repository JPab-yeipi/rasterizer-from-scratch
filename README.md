<div align="center">

<p align="center">
    <img src="images/rasterizer_banner.png" alt="rasterizer README banner">
</p>

<br>

![C++](https://img.shields.io/badge/C%2B%2B_17-2f74c5?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![openFrameworks](https://img.shields.io/badge/openFrameworks_0.12.1-1f9163?style=for-the-badge&logo=openframeworks&logoColor=white)
![Renderer](https://img.shields.io/badge/Renderer_CPU-e66e33?style=for-the-badge)

A simple rasterizer built from scratch using C++ and OpenFrameworks. This project loads .obj models and renders them entirely on the CPU, featuring different lighting models, color buffers, and rendering effects.

</div>

---

> **Academic Project**
>
> This project was developed as part of a university Computer Graphics assignment. The implementation follows the concepts presented in *Fundamentals of Computer Graphics* by Peter Shirley while being written from scratch in C++ using openFrameworks.

---

<p align="center">
    <img src="images/rasterizer.gif" alt="rasterizer in action">
</p>

---

# 🖥️ Technologies used:

The project was developed in C++, using OpenFrameworks mainly for screen visualization and input handling.

# ⚙️ How it works:

This project presents a simple rasterizer running only on the CPU. After receiving a `.obj` file, it reads the entire file, separating and storing all the vertices and faces inside vectors in a mesh class. These vertices are later used in different parts of the code to define the triangles of the object using a simple rasterization algorithm.

The object can then be rendered on screen and moved around using camera and object matrices that define where the camera is looking and the accumulated rotation of the object. You can also apply multiple effects to the object, such as...

# ✨ Features:

- **Gouraud illumination:** it's the simplest way to illuminate an object. It calculates the lighting only at each triangle vertex and then fills the rest of the triangle by interpolating the colors between those vertices.

- **Phong illumination:** it's almost the same as Gouraud illumination, but this time the lighting is calculated per pixel instead of per vertex. This produces a more realistic result at the cost of performance.

- **Wireframe mode:** in this mode, you can see the triangles that form the object as a series of connections between its vertices. Only the triangle edges are rendered, and only the ones visible to the camera are drawn.

- **Wavy mode:** in this mode, your object can COME TO LIFE 0_o. Every vertex moves with a sinusoidal motion along its own normal vector, giving the object a waving—or kind of breathing—effect.

You can also apply three different color buffers:

- **Color buffer** → this is the default buffer. It gives the object a simple classic gray color, and both Gouraud and Phong illumination affect it directly.

- **Normal buffer** → this buffer displays a cool color gradient representing the direction of each vertex normal using an RGB = XYZ relationship. This is the only buffer where illumination and effects cannot be applied.

- **RAINBOW buffer :0** → this buffer displays a rainbow gradient along the object's Y axis, giving it a cool rainbow effect. It is also affected by Gouraud and Phong illumination.

---

# 🕹️ Controls:

- Import any `.obj` file (program performance depends on the model size). To import one, save the `.obj` file inside the `bin/data/` folder and then specify its name in `ofApp.cpp` → `ofApp::setup()`. You will find a comment indicating exactly where to do it.

- Rotate the imported object around its own center using an arcball-like rotation by clicking and dragging the mouse.

- Switch between different color buffers and rendering modes:

    - **'1'** → switch between the actual buffer (color or rainbow) and effects mode.
    - **'2'** → switch between Gouraud and Phong illumination, or if you are in effects mode, it switches between Wireframe and Wavy mode.
    - **'3'** → switch to the normal buffer (you cant apply any illumination or effect to this buffer).
    - **'4'** → switch to RAINBOW buffer.
    - **Up / Down Arrow** → zoom in and out.

---

# ❓ How to use it:

To run the project, you first need to install OpenFrameworks. Then, create a new OpenFrameworks app and copy the contents of this repository's `src/` folder into your app's `src/` folder.

You can also copy the `.obj` files from this repository's `data/` folder into your own project, or import your own models instead. Just remember that this is a CPU rasterizer, not a GPU one, so try to use models that are not too heavy.

---

# 📚 What I learned:

This project taught me a lot, not only about mathematics but also about programming. It helped me learn how to write more modular code by separating header and source files, and it gave me a much better understanding of object-oriented programming.

I also learned how to transform a `.obj` file into a rendered object using a rasterization algorithm and camera transformations. Finally, it helped me improve my understanding of matrices, vectors, and how object coordinates are ultimately transformed into pixels on the screen.

---

# 🔮 Future improvements:

This project could be improved in many ways, such as:

- **Texture mapping:** allow users to apply any texture they want to the object.
- **Procedural textures:** generate textures such as a marble effect using procedural noise.
- **Improve the wavy effect:** I really like how it currently looks, but I think I can make it look more like an actual wave instead of a breathing effect.
- **Color picker:** add a new color buffer where the user can choose the object's base color while still being affected by the lighting modes or the wavy effect.

These are some of the improvements and new features I may consider adding in the future.

---

<div align="center">

**Made with C++ ❤️ and openFrameworks**

</div>
