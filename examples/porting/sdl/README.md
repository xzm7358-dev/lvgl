SDL2 Desktop Runner
===================

Build and run a desktop executable that shows the toast example.

Requirements
------------

- SDL2 development package available to CMake.
- If your system exposes headers as `SDL2/SDL.h`, update `LV_SDL_INCLUDE_PATH` in
  `examples/porting/sdl/lv_conf.h`.

Build
-----

```sh
cmake -S . -B build-sdl \
  -DLV_BUILD_CONF_PATH="/Users/xiezm/workspace/lvgl_feat-Notification/examples/porting/sdl/lv_conf.h" \
  -DLV_BUILD_SDL_EXAMPLE=ON \
  -DCONFIG_LV_BUILD_EXAMPLES=ON \
  -DCONFIG_LV_BUILD_DEMOS=OFF
cmake --build build-sdl
```

Run
---

```sh
./build-sdl/lvgl_sdl_example
```
