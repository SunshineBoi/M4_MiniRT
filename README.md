*This project has been created as part of the 42 curriculum by jatansil, kong.*

# miniRT — Ray Tracer with MiniLibX

## Description

miniRT draws a 3D scene as a picture, using *ray tracing*. For each pixel of
the window, the program sends a ray from the camera into the scene. It finds
the first object that the ray meets, then works out how much light reaches
that point. The result is the colour of the pixel.

The scene comes from a text file with the `.rt` extension. It lists a camera,
a light and any number of spheres, planes and cylinders.

The project is written in C with MiniLibX, a small library that opens a window
and shows an image. All the geometry, the light and the file reading are
written from zero. The goal is to learn how a few formulas about vectors and
distances become a 3D picture.

What it can do:
- Draw spheres, planes and closed cylinders, from outside and from inside.
- Light them with ambient light, diffuse light and hard shadows.
- Move, rotate and resize objects through the scene file.
- Refuse a scene with an error, and say which element is wrong.

How the code is organised:
| Folder | What it does |
|---|---|
| `src/parse` | Reads and checks the `.rt` file |
| `src/objects` | The camera, the three shapes and the light |
| `src/render` | The pixel loop, the nearest hit, the shadows and the image |
| `src/utils` | Vectors, strings, cylinder helpers, window events and cleanup |

## Instructions

### Build and run
The program needs Linux with X11: `cc`, `make`, `git` and the X11 and Xext
development libraries. The `Makefile` downloads MiniLibX if the
`minilibx-linux` folder does not exist.

1. Run `make`.
2. Run `./miniRT scenes/basic.rt`.
3. Press `ESC`, or click the close button of the window, to quit.

Scenes to try:
| Scene | What it shows |
|---|---|
| `scenes/basic.rt` | All three shapes with shadows |
| `scenes/camera_rotated.rt` | The same scene from a moved and rotated camera |
| `scenes/cylinder_tilted.rt` | A tilted and an upright cylinder |
| `scenes/inside_cylinder.rt` | The camera and the light inside a cylinder |

The `Makefile` rules:
```sh
make        # build MiniLibX and the program
make clean  # remove the object files
make fclean # remove the object files and the program
make re     # run fclean, then build again
```

The compiler flags are `cc -Wall -Wextra -Werror -g`.

### Write a scene
Each line of a `.rt` file describes one element. The lines can be in any
order. Spaces or tabs separate the fields.

| Element | Fields | Example |
|---|---|---|
| Ambient light | ratio, colour | `A 0.2 255,255,255` |
| Camera | position, direction, field of view | `C 0,0,0 0,0,1 70` |
| Light | position, brightness, colour | `L -20,30,0 0.7 255,255,255` |
| Sphere | centre, diameter, colour | `sp 0,0,40 20 255,60,60` |
| Plane | point, normal, colour | `pl 0,-10,0 0,1,0 200,200,200` |
| Cylinder | centre, axis, diameter, height, colour | `cy 0,0,40 0,1,0 14 21 10,200,80` |

The rules for the values:
- `A`, `C` and `L` are necessary. Each one can occur only once.
- A ratio is from 0 to 1. A colour part is from 0 to 255.
- The field of view is from 0 to 180 degrees.
- A direction, a normal and an axis must have a length of 1.
- A diameter and a height must be more than 0.

If the scene has an error, the program prints `Error` and a message, then
stops.

To move, rotate or resize an object, change its values and run the program
again:
| Change | Value to edit |
|---|---|
| Move | The position or the centre |
| Rotate | The direction, the normal or the axis |
| Resize | The diameter or the height |

### Run the tests
```sh
make -C tests          # build and run every test
make -C tests cylinder # run one test
make -C tests memcheck # run every test with valgrind
```

About the tests:
- Each `tests/test_*.c` file tests one part of the program.
- A test prints a line only for a check that fails. The last line shows the
  number of checks that passed and failed.
- `tests/scenes/bad` contains scenes that the parser must refuse.
- `tests/scenes/good` contains scenes that the parser must accept.

## Technical Concepts

### 1. Backward ray tracing
- **Backward ray tracing** — following rays from the camera into the scene,
  instead of from the light. Most light never reaches the camera, so starting
  at the camera computes only what is seen.
- **Ray** — a start point and a direction. Any point on it is `O + t * D`.
  When `D` has a length of 1, `t` is the distance travelled.
- **Pixel loop** — `render` does the same work for each pixel:
  1. Build the ray of the pixel (`set_ray`).
  2. Find the nearest object on it (`find_nearest_hit`).
  3. Compute the colour of that point (`shade`), or use black if nothing was
     hit.

### 2. Camera rays
- **Camera basis** — three directions at right angles: `fwd`, `right` and
  `top`. They are built with cross products from the camera direction and the
  global up direction.
  - **Look out for** a camera that looks straight up or down. The global up is
    then parallel to `fwd`, and the cross product has no length. The fix is a
    second reference direction, which `set_cam_right` uses.
- **Field of view (FOV)** — the horizontal angle that the camera sees. Half of
  the screen width, at distance 1 from the camera, is the tangent of half the
  angle:

  ```c
  cam->scale = tan(fov_rad);   // fov_rad is already half of the FOV
  ```

- **Aspect ratio** — the window width divided by its height. One pixel must
  cover the same distance in the scene across and down, or a sphere looks like
  an egg. The FOV is horizontal, so only the vertical part is divided:

  ```c
  x_screen *= cam->scale;
  y_screen *= cam->scale / cam->aspect;
  ```

### 3. Where a ray meets a shape
Each shape answers one question: at which `t` does the ray touch it?

| Shape | A point is on the surface when | Equation in `t` |
|---|---|---|
| **Sphere** | its distance from the centre *point* is the radius | quadratic |
| **Plane** | the line from a known plane point to it is at 90° to the normal | linear |
| **Cylinder side** | its distance from the axis *line* is the radius | quadratic |
| **Cylinder cap** | it is on the plane of the cap, within the radius | linear, then a check |

The formulas below use these symbols:
| Symbol | Meaning | In the code |
|---|---|---|
| $O$, $\vec{D}$ | start and direction of the ray | `ray.src`, `ray.dir` |
| $P = O + t\vec{D}$ | the point on the ray at distance $t$ | `hit_vec` |
| $C$, $r$ | centre and radius | `center`, `radius` |
| $\vec{L} = O - C$ | from the centre to the start of the ray | `o_to_c`, `oc` |
| $\vec{n}$ | normal of a plane | `axis` |
| $\vec{u}$, $h$ | axis and height of a cylinder | `axis`, `height` |

- **Discriminant** — the part under the square root, $b^2 - 4ac$. A negative
  value means that the ray misses. Otherwise there are two roots: where the
  ray enters and where it leaves.
- **Smallest positive root** — the point that the camera sees. A negative root
  is behind the camera. If the camera is inside the shape, the near root is
  negative and the far root is the hit.
- **EPSILON** — a very small number used instead of 0 in comparisons, because
  calculations with `double` are not exact. A ray that starts on a surface can
  find that same surface at `t = 0.0000000001`. That is its own start point,
  not a new hit, so the code ignores it.

### 4. The sphere
- **Definition** — all the points at one distance, the radius, from a centre
  point. The ray touches the sphere when the length of the line from the
  centre to the ray's position is the radius:

  ```math
  \lvert \vec{L} + t\vec{D} \rvert = r
  ```

- **Why both sides are squared** — a length is a square root,
  $\sqrt{x^2 + y^2 + z^2}$. Squaring both sides removes the root. A vector's
  squared length is also its dot product with itself.
- **The maths for `t`** — square both sides, expand, then solve the quadratic:

  ```math
  \begin{aligned}
  \lvert \vec{L} + t\vec{D} \rvert^2 &= r^2 \\
  (\vec{L} + t\vec{D}) \cdot (\vec{L} + t\vec{D}) &= r^2 \\
  \underbrace{(\vec{D} \cdot \vec{D})}_{a}\,t^2 + \underbrace{2(\vec{L} \cdot \vec{D})}_{b}\,t + \underbrace{\vec{L} \cdot \vec{L} - r^2}_{c} &= 0
  \end{aligned}
  ```

  ```math
  t = \frac{-b \pm \sqrt{b^2 - 4ac}}{2a}
  ```

  | Part | Meaning |
  |---|---|
  | `a` | squared length of the direction, always 1 here |
  | `b` | negative if the ray moves toward the centre |
  | `c` | negative if the ray starts inside |

- **Why `a` is not in the code** — the ray direction has a length of 1, so
  `a` is 1 and the formula becomes shorter:

  ```c
  b = 2 * vec_dot(o_to_c, ray.dir);
  c = vec_dot(o_to_c, o_to_c) - (sp->radius * sp->radius);
  disc = (b * b) - (4 * c);
  ```

Example: centre `0,0,40`, radius 10. The ray starts at `0,0,0` and goes along
`0,0,1`, so `o_to_c` is `0,0,-40`:
```math
\begin{aligned}
b &= 2 \times (-40 \times 1) = -80 \\
c &= 40^2 - 10^2 = 1500 \\
b^2 - 4c &= 6400 - 6000 = 400 \\
t &= \frac{80 \pm \sqrt{400}}{2} = 30 \text{ and } 50
\end{aligned}
```

| Root | `t` | Result |
|---|---|---|
| **Near** | **30** | **The front of the sphere, which the camera sees** |
| Far | 50 | The back of the sphere |

### 5. The plane
- **Definition** — a flat surface without an end. One point on it and its
  normal describe it completely.
- **The maths for `t`** — a line that lies in the plane is at 90° to the
  normal, so its dot product with the normal is 0. $Q$ is the known
  point of the plane (`center`). Put the ray's position in that rule and solve
  for $t$:

  ```math
  \begin{aligned}
  (P - Q) \cdot \vec{n} &= 0 \\
  (O + t\vec{D} - Q) \cdot \vec{n} &= 0 \\
  t\,(\vec{D} \cdot \vec{n}) &= (Q - O) \cdot \vec{n} \\
  t &= \frac{(Q - O) \cdot \vec{n}}{\vec{D} \cdot \vec{n}} = \frac{y}{dy}
  \end{aligned}
  ```

- **What it means** — `y` is the distance from the ray's start to the plane,
  straight along the normal. `dy` is how much of it each step of the ray
  covers. Dividing the two gives the number of steps:

  ```c
  y = vec_dot(vec_sub(obj->center, ray.src), obj->axis);    // in total
  dy = vec_dot(ray.dir, obj->axis);                         // per step
  *t_hit = y / dy;
  ```

- **Parallel ray** — if `dy` is 0, the ray never gets closer to the plane.
  The code tests this first, because the division would fail.
- **Plane behind the camera** — `t` is negative, so there is no hit.

Example: a floor through `0,-10,0` with normal `0,1,0`. The ray starts at
`0,0,0`:
| Ray direction | `y` | `dy` | `t` | Result |
|---|---|---|---|---|
| `0,-0.6,0.8` | -10 | -0.6 | 16.67 | Hits the floor at `0,-10,13.33` |
| `0,0,1` | -10 | 0 | none | Parallel to the floor |
| `0,0.6,0.8` | -10 | 0.6 | -16.67 | The floor is behind the ray |

### 6. The cylinder
- **Removing the axis part** — seen along its axis, a cylinder is a circle.
  Subtracting the part of a vector that runs along the axis leaves only the
  sideways part, and the side becomes the same problem as the sphere:

  ```c
  *d_perp = vec_sub(ray.dir,
          vec_scale(obj->axis, vec_dot(ray.dir, obj->axis)));
  ```

- **The maths for `t` on the side** — the same steps as the sphere, with the
  two sideways vectors, $\vec{D}_\perp$ (`d_perp`) and $\vec{L}_\perp$ (`oc_perp`):

  ```math
  \begin{aligned}
  \vec{D}_\perp &= \vec{D} - (\vec{D} \cdot \vec{u})\,\vec{u} \\
  \vec{L}_\perp &= \vec{L} - (\vec{L} \cdot \vec{u})\,\vec{u} \\
  \lvert \vec{L}_\perp + t\vec{D}_\perp \rvert^2 &= r^2
  \end{aligned}
  ```

  ```math
  a = \vec{D}_\perp \cdot \vec{D}_\perp \qquad
  b = 2(\vec{D}_\perp \cdot \vec{L}_\perp) \qquad
  c = \vec{L}_\perp \cdot \vec{L}_\perp - r^2
  ```

  ```math
  t = \frac{-b \pm \sqrt{b^2 - 4ac}}{2a}
  ```

- **Why `a` is not 1** — the sphere uses the full ray direction, with a length
  of 1, so `a` disappears from its formula. `d_perp` has lost a part, so it is
  usually shorter than 1 and `a` must stay.
- **Height check** — the quadratic describes an endless tube. Each root counts
  only if its point is between the two ends:

  ```math
  -\frac{h}{2} \le (P - C) \cdot \vec{u} \le \frac{h}{2}
  ```

  - **Look out for** testing only the near root. It can be above the cylinder
    while the far root is on it.
- **The maths for `t` on the caps** — each end is a plane with a limit. The
  plane formula gives `t`, then the hit counts only within the radius of the
  cap centre $K$:

  ```math
  \begin{aligned}
  K &= C \pm \frac{h}{2}\,\vec{u} \\
  t &= \frac{(K - O) \cdot \vec{u}}{\vec{D} \cdot \vec{u}} \\
  \lvert P - K \rvert &\le r
  \end{aligned}
  ```

Example: centre `0,0,20`, axis `0,1,0`, radius 5, height 20. The ray starts at
`0,27.5,0` and goes forward and down at 45°, along `0,-0.707,0.707`:
```math
\begin{aligned}
\vec{L}_\perp &= (0,\ 0,\ -20) \qquad \vec{D}_\perp = (0,\ 0,\ 0.707) \\
a &= 0.5 \qquad b = -28.28 \qquad c = 20^2 - 5^2 = 375 \\
t_{\text{side}} &= \frac{28.28 \pm \sqrt{800 - 750}}{2 \times 0.5} = 21.21 \text{ and } 35.36 \\
t_{\text{top}} &= \frac{10 - 27.5}{-0.707} = 24.75 \\
t_{\text{bottom}} &= \frac{-10 - 27.5}{-0.707} = 53.03
\end{aligned}
```

| Candidate | `t` | Result |
|---|---|---|
| Side, near root | 21.21 | Refused: height 12.5 is above the top at 10 |
| **Top cap** | **24.75** | **Nearest valid hit** |
| Side, far root | 35.36 | Valid, but farther |
| Bottom cap | 53.03 | Refused: outside the radius |

### 7. Nearest hit and normals
- **Nearest hit** — the ray is tested against every object, and the smallest
  `t` wins. The order of the objects in the file does not change the picture.
- **Normal** — the direction that a surface faces at a point, with a length
  of 1. The light calculation needs it.

  | Surface | Normal |
  |---|---|
  | Sphere | from the centre to the hit point |
  | Plane | the normal from the scene file |
  | Cylinder side | from the axis straight out to the hit point |
  | Cylinder caps | the axis on the top, the opposite on the bottom |

- **Facing the ray** — a normal that points away from the camera is turned
  around. This makes the inside of a shape, and both sides of a plane, use the
  same light formula:

  ```c
  if (vec_dot(ray.dir, hit->normal_at_hit) > 0)
      hit->normal_at_hit = vec_scale(hit->normal_at_hit, -1);
  ```

### 8. Light and shadow
- **Ambient light** — a constant amount of light on every point, so no object
  is completely dark.
- **Diffuse light (Lambert)** — a surface that faces the light is bright, and
  a surface at an angle is darker. The dot product of the normal and the light
  direction gives the amount, from 0 to 1.
  - **Look out for** a negative dot product: the surface faces away. Without a
    minimum of 0, it would remove ambient light.
- **Colour from 0 to 1** — colours are stored as `double`, because light
  multiplies them by parts such as 0.2 or 0.73. With `int`, each step would
  lose its decimals. They change to 0 to 255 only at the end.
  `norm_rgb_to_int` also limits them, because the sum of the lights can be
  more than 1.
- **Hard shadow** — a second ray goes from the hit point to the light. If an
  object is on the way, only the ambient light stays.
- **Shadow acne** — dark spots that appear when the shadow ray hits the surface
  it starts on, because of rounding. Starting a very small distance along the
  normal prevents this:

  ```c
  shadow_ray.src = vec_add(hit_point, vec_scale(normal, SHADOW_BIAS));
  ```

### 9. Reading the scene safely
- **Strict parsing** — a wrong value stops the program with a message. It is
  better than a picture that is silently wrong. For example, `12abc`, a colour
  of `256` and a second camera are refused.
- **Parsing in layers** — the file is split into lines, a line into fields, and
  a field into numbers. Each layer checks its own rules and returns 0 on an
  error.
- **Stack or heap** — data that is used only inside a function stays on the
  stack. Data that must exist after the function returns goes on the heap.

  ```c
  t_object	sp;                                 // stack: gone after the return

  return (add_objects(&scene->obj, sp));      // copies sp into malloc'd memory
  ```

- **One exit path** — `freeappexit` frees the image, the window, the objects
  and the program data, for each error and for a normal quit.

## Resources

**References**
- [42 Docs — MiniLibX](https://harm-smits.github.io/42docs/libs/minilibx)
- Scratchapixel:
  - [Ray-tracing as an example](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-ray-tracing/how-does-it-work)
  - [Generating camera rays](https://www.scratchapixel.com/lessons/3d-basic-rendering/ray-tracing-generating-camera-rays/definition-ray)
  - [A minimal ray tracer: simple shapes](https://www.scratchapixel.com/lessons/3d-basic-rendering/minimal-ray-tracer-rendering-simple-shapes/parametric-and-implicit-surfaces)
  - [Introduction to shading](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-shading/what-is-shading-light-matter-interaction)
  - [Introduction to lighting](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-lighting/introduction-to-lighting)
- `man 3 math`, `man 2 open`, `man 2 read`

**AI usage**
AI was used throughout this project as a learning and review tool.
Specific uses:
- **Conceptual explanation**
  - Camera rays: field of view, scale and aspect ratio
  - Ray–sphere, ray–plane and ray–cylinder intersections
  - Stack and heap memory, and who frees what
- **Design review**
  - The order of the work and the split into parser, objects and renderer
  - The shared object list for the three shapes
- **Code review**
  - The parser, the shapes, the light and the shadows, with edge cases

The final decisions were made manually. AI was used to ask questions, review
drafts, and reason through edge cases.
