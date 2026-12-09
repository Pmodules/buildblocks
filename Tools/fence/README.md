Fence
-----

Module for the [Fence](https://github.com/fencesandbox/fence) AI agent
sandboxing tool.

This version is modified, see https://gitea.psi.ch/viessm_h/fence for details.

Building
--------

Fence, and its external dependencies, are compiled statically. This is to
prevent manipulation through `LD_PRELOAD` and similar vectors. Additionally,
the external dependencies are directly bundled into the module as
`sub_package`s, this means that when a users loads this module, `bwrap`
and `socat` are also on there `PATH`.

Depends on `go` and `meson` (in addition to a CC/CXX compiler).
