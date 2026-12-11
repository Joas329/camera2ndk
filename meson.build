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
glib = dependency('glib-2.0')

ndk_inc = include_directories('include/ndk')
api_inc = include_directories('include')

install_headers('include/camera2/camera2.h', 'include/camera2/metadata_tags.h',
  subdir: 'camera2')

subdir('src')
subdir('tools')
