# Scanner notes — 0.5.2

## What changed

- Replaced five spaced horizontal samples with one continuous horizontal AABB corridor.
- Narrow objects located between former sample points are now considered.
- The corridor starts at the player's leading hitbox edge and extends by the configured look-ahead distance.
- Invalid or non-finite player/object bounds fail closed or are ignored as invalid object geometry.
- Vertical clearance is measured against the closest eligible object anywhere in the swept corridor.
- Existing filters for passable, decorative, hidden, and disabled objects are retained.

## Current limits

This remains a conservative AABB scanner, not a Wave physics simulator. It does not calculate the exact Wave trajectory, collision timing, slopes, rotated hitboxes, moving hazards, portals, mini-wave changes, or future speed/gravity changes. AABB results can still reject safe passages or miss collision behavior that differs from the reported bounding boxes. It is not a guarantee against collisions.

The scanner change is isolated to obstacle scanning. It does not change the input detector, engagement state machine, cadence, or settings.
