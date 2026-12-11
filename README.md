# camera2ndk

A C library that gives Linux programs on Halium phones access to Android's Camera2 API.

camera2ndk loads the phone's own `libcamera2ndk.so` and `libmediandk.so`
through libhybris and wraps them in a plain C API with `camera2_*`
functions. Programs only include `<camera2/camera2.h>`, no Android headers.

## Building

```sh
meson setup build --prefix=/usr
ninja -C build
sudo ninja -C build install
```

Programs then build against it with `dependency('camera2ndk')` in meson,
or `pkg-config --cflags --libs camera2ndk`.

## Tools

Small programs that use the library, and double as tests on the real phone.

| Tool | Does |
|---|---|
| `probe` | Lists the cameras, which way each one faces and its hardware level |
| `open <id> [seconds]` | Opens a camera and prints the device callbacks, 3 s by default |
| `stream <id> [<iso> <exposure ms>]` | Streams 30 YUV frames, printing each result and its mean brightness |
| `still <id> <file.jpg> [<iso> <exposure ms>]` | Takes one photo and saves it as a JPEG |

Without ISO and exposure, `stream` and `still` use auto exposure. A good
`stream` run ends with `30 results, 30 frames, session closed`.

## Debugging

The library logs through GLib. To see its debug messages, such as NDK
functions the phone does not provide:

```sh
G_MESSAGES_DEBUG=camera2ndk ./build/tools/probe
```

## Metadata tags

`include/camera2/metadata_tags.h` is generated from Android's header. After
updating `include/ndk/`, regenerate it:

```sh
python3 scripts/generate-metadata-tags.py include/ndk/camera/NdkCameraMetadataTags.h > include/camera2/metadata_tags.h
```
