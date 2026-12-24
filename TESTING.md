# Manual validation checklist — 0.5.1

Do not enable this build in normal play until it has compiled against the exact Geode SDK and has been tested in a practice copy.

- [ ] Mod loads on Geometry Dash 2.2.2091 / Android arm64-v8a.
- [ ] Toggle defaults to off and disables all synthetic input immediately.
- [ ] Non-Wave modes never generate input.
- [ ] One alternation does not arm the regulator; two rapid alternations may arm it.
- [ ] A wide, empty Wave corridor passes the two-way clearance gate.
- [ ] A nearby ceiling or floor blocks engagement when the scanner cannot confirm clearance in both directions.
- [ ] A solid object in the current-height forward corridor blocks engagement.
- [ ] A new obstacle appearing between cadence edges causes immediate disengagement before the next generated edge.
- [ ] Passable and decorative objects are ignored as intended.
- [ ] Gravity inversion does not leave a stuck synthetic button.
- [ ] Speed changes update cadence on the next update.
- [ ] Dual players keep separate alternation, cadence, and synthetic-button state.
- [ ] Death, checkpoint reset, level reset, pause, and exit restore the latest real input.
- [ ] Ten consecutive resets produce no stuck or phantom inputs.

The scanner is a coarse AABB heuristic, not a Wave-trajectory solver. A passing checklist does not prove collision safety.
