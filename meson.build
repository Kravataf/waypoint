project('waypoint', 'c', version: '0.1')

wlroots = dependency('wlroots-0.20')
wayland_server = dependency('wayland-server')
pixman = dependency('pixman-1')

executable('waypoint', 'main.c', dependencies: [wlroots, wayland_server, pixman ], c_args: ['-DWLR_USE_UNSTABLE'])
