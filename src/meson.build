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
  'output.c',
  'status.c',
  'checks.c',
  include_directories: [ndk_inc, api_inc],
  dependencies: [hybris_common, threads, glib],
  c_args: '-DG_LOG_DOMAIN="camera2ndk"',
  gnu_symbol_visibility: 'hidden',
  version: meson.project_version(),
  soversion: '0',
)

camera2ndk_dep = declare_dependency(
  link_with: libcamera2ndk,
  include_directories: [api_inc, ndk_inc],
)
