####NOT WORKING ON THIS ANYMORE

# SixM Alpha

SixM is an experimental GTA VI FreeWorld roleplay project. The Windows client joins a relay, boots into FreeWorld and opens the RP character and spawn flow. The Go server coordinates rooms and stores RP profiles. SixM does not load FiveM resources unchanged.

## Start here

Clone this repo and run **python3 unpack_sources.py** (Windows: **py -3 unpack_sources.py**). The [Alpha 50b developer source snapshot](SixM-Alpha-50b-Developer-Source.zip) contains the editable client, server and FreeWorld runner overlay. If handing it to a coding agent, send this repo and point it to [AGENTS.md](AGENTS.md) for the file map, build prerequisites, test commands and priorities.

Build guides (paths in each guide are relative to its unpacked source directory): [Windows client](CLIENT-BUILD.md), [local server](SERVER-BUILD.md), [FreeWorld runner](FREEWORLD-BUILD.md).

This copy defaults to local testing or explicitly configured services, not the live London deployment. The main relay, Garage test and solo sweep are separate modes.

## Feature status

| Area | Test stage and result |
| --- | --- |
| Join → FreeWorld → RP | **Verified in GTA.** Two players joined the London lobby. The FreeWorld path reached the RP flow without playing the prologue in recorded tests. Manual startup input, other game builds and residual Story behavior need testing. |
| Characters and spawning | **Verified in GTA.** The picker reached the marked airport and returned the selected character to their saved location after restart. RP storage passed a separate PostgreSQL restart test. |
| Appearance and wardrobe | **Verified in GTA for tested actions.** /rp → Appearance and F4, mouse input, Lucia/Jason switching and tested reset/undo paths worked. The validated catalog had 268 passing variants; many thumbnails were shape-only. Full cross-model and remote outfit sync are unverified. |
| Garage | **Host verified in GTA; either-player flow simulated.** The Alpha 49 host used the in-game buttons. In the Alpha 50 hosted simulation both clients spawned and despawned their own cars in turn. One stationary, locked car at a time. The non-host flow needs a GTA retest. |
| Ambient cleanup | **Partial.** Moving sweeps cleared nearby NPCs and traffic while preserving the identified player car. Trains, police and intermittent spawns were reported. An empty world for every player is not proven. |
| Pipeline cache and portable setup | **Tested in software.** Alpha 50b restored verified Larp fallback and retains cache data outside disposable sessions. A repeated warm launch on the second PC was not confirmed. |
| Driving, seats and motion | **Partial.** Earlier tests showed shared cars and seats, with jitter, freezes, duplicates and seat issues. The Garage fixture is not a driving test. Jumping, climbing, full animation and outfit sync are unfinished. |
| Larger sessions and full RP | **Untested or unfinished.** Protocol simulations and 12 configured slots are not a 12-player GTA test. Reconnects, moderation, voice, full economy/jobs, and a resource SDK need work. |

## What isn't included

No GTA files, extracted assets, saves, caches, or live credentials. The Windows build needs matching local dependencies. The original T20 menu was recovered only as a binary and has no editable source. The editable RP integration is here; replacing that menu is a useful contribution. This repo is a development handoff, not a game installer.

The runner overlay retains its upstream GPL-3.0-or-later notice. No project-wide license is assigned here to the rest of the code. When reporting a bug, include the build, expected/actual behavior, player count and test type. Remove credentials and personal paths from logs.

[Server repo and test status](https://github.com/01010011011000010111011001101001/vi-buddy-group-relay)
