# FreeWorld runner source

This is the Alpha 27 LarpCity overlay inherited by the Alpha 50b client
checkpoint. It changes the local FreeWorld bootstrap and experimental
population data handling for one fingerprinted Windows game build. It
does not include GTA files or alter installed game archives.

1. Obtain [LarpCity](https://github.com/larpcity/larp) at release
   `v1.3.0-rc.1`, commit `a6a5cf9279acb4074f829c5f505d0dfc183cb930`.
   Work on a disposable checkout. Confirm its commit before overlaying.
2. Copy the contents of `overlay/` over that checkout, preserving paths.
   Keep the upstream GPL-3.0-or-later license and source attributions.
3. Use the checkout's pinned Rust toolchain and Windows MSVC/native
   dependencies and run `cargo build --locked --release -p larp` there.
4. Use the resulting runner next to the client launcher. The launcher
   build must pin **the resulting file's** SHA-256; never relax that check.
   The archived runner's checksum in OVERLAY-PROVENANCE is a historical
   reference, not a promise that a fresh build is byte-for-byte identical.

The checkout overlay was verified to map onto the pinned upstream
tree. A fresh Windows runner build and GTA run were not performed for
this public handoff. RP startup still requires the compatible, legally
obtained base game, its local files and first-run setup. Never publish
a game, user saves, private runtime data or shader caches.

The FreeWorld patch credits LarpCity and
[Kurotodev/Mod-Multiplayer-VI](https://github.com/Kurotodev/Mod-Multiplayer-VI).
The GPL notice in this directory describes the runner overlay/upstream;
it is not a project-wide license for other code.
