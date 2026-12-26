# SPDX-License-Identifier: LGPL-2.1-or-later
# Copyright (C) 2026 Furi Labs
# Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>

libcamera2ndk = shared_library('camera2ndk',
  'loader.c',
  'ndk_forward.c',
  'manager.c',
  'device.c',
  'request.c',
  'session.c',
  'image.c',
  'dmabuf.c',
  'media_format.c',
  'codec.c',
  'muxer.c',
  'video_profile.c',
  'output.c',
  'status.c',
  'checks.c',
  include_directories: [ndk_inc, api_inc],
  dependencies: [hybris_common, threads, glib],
  gnu_symbol_visibility: 'hidden',
  version: meson.project_version(),
  soversion: '0',
  install: true,
)

pkgconfig = import('pkgconfig')
pkgconfig.generate(libcamera2ndk,
  name: 'camera2ndk',
  description: 'Camera2 NDK for glibc programs through libhybris',
)

camera2ndk_dep = declare_dependency(
  link_with: libcamera2ndk,
  include_directories: api_inc,
)
