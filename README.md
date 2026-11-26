# Waypoint

Required dependencies can be found inside flake.nix

# Setup

Run this if meson.build gets changed, or when you're setting up the project for the first time
```
meson setup build
```

To run it afterwards, do this
```
meson compile -C build && ./build/waypoint
```
