# SpamRegulator 0.5.2 — experimental source candidate

Geode mod source targeting Geometry Dash 2.2.2091 and Android 64-bit (arm64-v8a). The mod observes rapid real Jump-button alternation in Wave mode and can generate a cadence-limited input sequence. It does **not** change player physics, speed, gravity, collision geometry, or level objects.

## Current implementation

- Independent runtime state keyed by `PlayerObject*` for dual mode.
- Human input observation with a guard to exclude generated button calls.
- Entry after two rapid real input changes (within three update ticks).
- Conservative swept-AABB look-ahead scan through the forward corridor. The regulator only engages when the scan reports clearance both above and below and no obstruction in the corridor.
- Clearance is checked again before each generated edge; a failed check returns control to the latest real input.
- Cadence scales with current player speed and is bounded to 1–12 update ticks.
- Gravity inversion maps the logical cadence phase to the opposite actual button state; restoration always uses the latest real button state.
- Configurable enable toggle, base period, and inactivity timeout.
- Cleanup on player reset, level reset, pause, and PlayLayer exit.

## Important status

**This is not a verified release.** The first CI attempt exposed two invalid rectangle calls; both have been replaced with the GD 2.2.2091 `getObjectRect()` binding, and a fresh Android64 build is being triggered. The source has not yet been confirmed to compile against the exact Geode bindings or run in Geometry Dash. The GitHub Actions workflow attempts an Android64 build and publishes the `.geode` file as an artifact only if compilation succeeds. A workflow file is not evidence of a successful build.

The scanner is a coarse, constant-height AABB heuristic—not a Wave trajectory simulator. It does not model slopes, rotated hitboxes, moving hazards, portal transitions ahead of the player, mini-wave changes, or precise collision timing. A clear scan is not a guarantee of safe passage. Keep the setting disabled until a successful build and manual testing.

## Build

Targets: Geometry Dash 2.2.2091, Geode SDK 6.0.0, Android64 / arm64-v8a.

GitHub Actions runs the official `geode-sdk/build-geode-mod` action for Android64 on pushes and manual dispatch. Open the repository's **Actions** tab, select **Build Android64**, and inspect the run. On success, download the `SpamRegulator-Android64` artifact.

For local builds, use the Geode CLI and SDK setup documented by Geode: `geode build -p android64`.

## Validation checklist

See [TESTING.md](TESTING.md) before enabling the mod. Test only in a practice copy with the setting off by default.

MIT license: [LICENSE](LICENSE).
