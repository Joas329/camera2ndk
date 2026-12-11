# SPDX-License-Identifier: LGPL-2.1-or-later
# Copyright (C) 2026 Furi Labs
# Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>

executable('probe', 'probe.c',
  dependencies: [camera2ndk_dep, glib],
  c_args: '-DG_LOG_DOMAIN="probe"',
)

executable('open', 'open.c',
  dependencies: [camera2ndk_dep, glib],
  c_args: '-DG_LOG_DOMAIN="open"',
)

executable('stream', 'stream.c',
  dependencies: [camera2ndk_dep, glib],
  c_args: '-DG_LOG_DOMAIN="stream"',
)

executable('still', 'still.c',
  dependencies: [camera2ndk_dep, glib],
  c_args: '-DG_LOG_DOMAIN="still"',
)
