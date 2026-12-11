# SixM Alpha • community source preview

SixM is an experimental roleplay project. This **source preview is not an installer or a playable standalone build**. It does not include game files, player data, private server setup, prebuilt mods, extracted assets, or engine bindings. It is not FiveM and does not load FiveM resources unchanged.

## Status

| Feature | Status |
|---|---|
| London join / FreeWorld | Two real clients joined; game can enter FreeWorld and load an RP character. Manual startup input and residual Story behavior remain test areas. |
| Character and appearance | Airport/Last Location and several appearance flows were verified in GTA. Full model/wardrobe/restore coverage is not established. |
| Garage | Original host controls verified in GTA. Either player spawning/despawning their own car passed two-client simulation; this change still needs a two-PC GTA retest. One stationary, locked car at a time. |
| Empty-world sweep and shared motion | Partial. A test client cleared nearby ambient cars and NPCs while preserving its own car. Multiplayer sweep safety, driving, seat handling and animation remain experimental. |
| Runtime setup and cache reuse | Portable installer fallback and cache selection passed lab tests; real second-PC warm restart remains unverified. |
| Full RP platform | No claim of FiveM resource compatibility, production-scale real-client verification, or complete economy, jobs, voice and admin tooling. |

## Run the standalone Garage check

With a C++20 compiler:

```sh
c++ -std=c++20 -Wall -Wextra -Werror garage_controls_test.cpp -o garage-check
./garage-check
c++ -std=c++20 -Wall -Wextra -Werror garage_replica_test.cpp -o replica-check
./replica-check
```

The checks cover local Garage commands, exact-entity creation, stale orders, and retirement using synthetic state. They do not connect to a live service or launch GTA.

## Help test

Useful issues include the build number, expected and observed behavior, player count, and whether a run used simulated clients or real GTA. Remove usernames, passwords, local paths and account data before sharing logs. Start with repeatable cases such as wrong-car removal, reconnects, garage respawn timing, and cache behavior on a second launch.

## Related repository

[SixM server relay](https://github.com/01010011011000010111011001101001/vi-buddy-group-relay) has the server source snapshot and a separate test-status table. This preview contains only the reviewed client Garage state and tests; the rest of the launcher and native integration are not included here.

No project-wide open-source license has been selected. Contributions and bug reports are welcome through GitHub; do not assume this preview grants rights to redistribute the full project, the game, or its dependencies.
