---
id: "0054"
title: Polar Push's sea has dark holes at the widened edges
status: resolved
symptom: a dark piece missing from the sea at the left or right edge of a 16:9 picture
state_items: S005
created: 2026-12-23
updated: 2026-12-25
---
# 0054 — Polar Push's sea has dark holes at the widened edges

**Fixed 2026-12-25.** The game skips every mesh whose box lies outside the 4:3 picture (`bbox_visible` `0x8001AF2C`), so a 16:9 picture
lost pieces of the sea at its edges. `render/mesh_cull.*` widens that test by the margins; the sea is whole to both edges in all four Polar
Push arenas. The pink piece is no hole: it is the second spaceship and its glow passing close to the camera. A thin black strip can stay at
the far left of the horizon: with nothing skipped at all it is still there, so the scenery ends there. The white wedge was not seen again.

Seen on 2026-12-23 in Battle mode, Polar Push, 16:9, 1920x1080 sink, while the camera pans to the right: at the horizon the
sea ends in an uneven black step about 50 pixels wide at the left edge, with a second small piece below it. It comes and
goes with the camera. The owner of the missing polygons is not traced.

Seen once in the same picture: a white wedge left of player 1's portrait, where the flashing white frame around it belongs.
It was gone in the next pictures; not traced.

Seen again on 2026-12-25 in the trailer takes (plan 0060): `two-polar.mov` picture 20 has the dark pieces at both edges of the horizon.
From about picture 430, when the camera is closer, a piece of pink sky with a hard slanted edge stands at the left edge of the 16:9
picture. Its owner is not traced either, and it was not compared with 4:3.
