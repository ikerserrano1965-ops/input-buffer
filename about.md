# Input Buffer

Buffers your clicks across a configurable window so an early press still catches orbs, pads and jump rings when they arrive one or two frames later.

## How it works

Every press is enqueued with a lifetime of N frames. On each game update the queue re-emits a fresh press edge (release → press) for each live entry, so the orb/pad/ring collision check runs again with a valid press. Entries expire after N frames, the moment you release the button, on respawn, on death, and on level restart.

## Differences vs. the original

- **Release-aware.** The moment you let go of the button, pending re-emissions for that button are dropped. No more ghost jumps when you ease off.
- **Death-safe.** Pending inputs are wiped on `destroyPlayer` and on `resetLevel`, so a buffered click never leaks into the respawn.
- **Jump-only toggle.** Restrict buffering to the jump button for swing and dual-control sections where directional buffering can misfire.
- **Per-player toggle.** Separate switch for player 2 in dual mode.
- **Live settings.** Settings refresh on change, no restart.
- **Hard cap.** Queue is capped at 64 entries to stop runaway on button spam.

## Settings

| Setting | Default | Notes |
| --- | --- | --- |
| Enabled | On | Master toggle. |
| Buffer Frames | 3 | How many frames each press keeps re-trying (1–12). |
| Practice Mode Only | Off | Restrict buffering to practice mode. |
| Buffer Player 2 | On | Buffer dual-mode P2 inputs too. |
| Jump Button Only | Off | Only buffer jump; ignore left/right. |
| Clear On Death | On | Drop pending inputs on death. |

## Compatibility

- Geometry Dash 2.2074 across all platforms.
- Plays nice with Click Between Frames: CBF handles sub-frame click precision, Input Buffer handles multi-frame press persistence. Install both for the full practice-mode combo.
