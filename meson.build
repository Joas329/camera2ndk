# SPDX-License-Identifier: LGPL-2.1-or-later
# Copyright (C) 2026 Furi Labs
# Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>

project('camera2ndk', 'c',
  version: '0.0.0',
  license: 'LGPL-2.1-or-later',
  license_files: 'LICENSE',
  default_options: ['c_std=gnu11', 'warning_level=2'],
)

cc = meson.get_compiler('c')
hybris_common = cc.find_library('hybris-common')
threads = dependency('threads')

ndk_inc = include_directories('include/ndk')
api_inc = include_directories('include')

libcamera2ndk = shared_library('camera2ndk',
  'src/loader.c',
  'src/ndk_forward.c',
  'src/manager.c',
  'src/device.c',
  'src/request.c',
  include_directories: [ndk_inc, api_inc],
  dependencies: [hybris_common, threads],
  gnu_symbol_visibility: 'hidden',
  version: meson.project_version(),
  soversion: '0',
)

executable('probe', 'tools/probe.c',
  include_directories: [api_inc, ndk_inc],
  link_with: libcamera2ndk,
)

executable('open', 'tools/open.c',
  include_directories: [api_inc, ndk_inc],
  link_with: libcamera2ndk,
)
