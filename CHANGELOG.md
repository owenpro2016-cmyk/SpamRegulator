# Changelog

## 0.5.1
- Added gravity-aware mapping between logical cadence phase and actual Jump input.
- Ensured real-input restoration bypasses gravity mapping.
- Tightened clearance checks to require both vertical directions and no forward obstruction.
- Added Android64 GitHub Actions build and artifact upload workflow.
- Clarified prototype and scanner limitations.

## 0.5.0
- Require two-way vertical clearance before entering regulation mode.
- Re-scan the forward corridor before each generated input edge.
- Disengage and restore the most recently observed real button state when clearance fails.
- Added initial dual-player runtime separation and lifecycle cleanup.
