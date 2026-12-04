# camera2ndk

A C library that gives Linux programs on Halium phones access to Android's Camera2 API.

camera2ndk loads the phone's own `libcamera2ndk.so` and `libmediandk.so`
through libhybris and wraps them in a plain C API with `camera2_*`
functions.

## Building

```sh
meson setup build
ninja -C build
```

To check the build, list the exported functions:

```sh
nm -D --defined-only build/src/libcamera2ndk.so | grep camera2_
```

## Tools

Small programs that use the library, and double as tests on the real phone.

### probe

Lists the cameras, which way each one faces and its hardware level.

```sh
./build/tools/probe
```

```
3 camera(s)
camera 0: facing=1 hardware_level=1
camera 1: facing=0 hardware_level=0
camera 2: facing=1 hardware_level=1
```

`hardware_level` is 0 LIMITED, 1 FULL, 2 LEGACY, 3 LEVEL_3. FULL cameras support manual exposure.

### open

Opens a camera, keeps it open and prints the device callbacks, then
closes it.

```sh
./build/tools/open <camera id> [seconds]
```

The default is 3 seconds. Opening the same camera from another app while
`open` runs makes the camera service take it away, and `open` prints
`disconnected`.

### stream

Streams 30 YUV frames from a camera, printing the settings the camera
reports for each frame and the average brightness of each image.

```sh
./build/tools/stream <camera id>                       # auto exposure
./build/tools/stream <camera id> <iso> <exposure ms>   # manual exposure
```

For example, `./build/tools/stream 0 400 100` streams camera 0 at ISO 400
and 100 ms. Each result line shows the ISO, exposure and frame duration the
camera actually used, and each image line the mean brightness (0 to 255) of
that frame. 

A good run ends with:

```
30 results, 30 frames, session closed
```

## Debugging

Set `CAMERA2NDK_HYBRIS_DEBUG` to see every Android function the library
looks up, and whether the phone provides it:

```sh
CAMERA2NDK_HYBRIS_DEBUG=1 ./build/tools/probe
```

```
camera2ndk: ACameraManager_create                         ok
camera2ndk: ACameraManager_getCameraIdList                ok
...
```