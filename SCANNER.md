# Scanner notes — 0.5.1

The scanner samples five horizontal slices along a short look-ahead corridor. It uses axis-aligned object bounds and ignores passable, decorative, hidden, and disabled objects.

The runtime requires **both** vertical directions to pass the clearance test before engaging. It repeats the scan before every generated input edge. If either direction fails, it restores the most recently observed real button state and disengages.

This is deliberately conservative, but it is not a physics simulation. It does not predict the Wave's exact path, collision timing, slopes, rotated hitboxes, moving hazards, portals, mini-wave changes, or future speed/gravity changes. It can still miss hazards or reject safe corridors. Never treat it as a guarantee against collisions.
