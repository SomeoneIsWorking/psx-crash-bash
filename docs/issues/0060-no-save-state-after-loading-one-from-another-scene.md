---
id: "0060"
title: After loading a state from another scene, no state can be saved or loaded
status: resolved
symptom: Quick Save and Quick Load are refused until the game is started again
state_items: S021, S027
created: 2026-12-25
---
# 0060 — After loading a state from another scene, no state can be saved or loaded

Seen on 2026-12-25: a state saved on the title loaded after the adventure hub; from then on `state save` was refused with "an active image residency
is not one of this title's bindings".

Cause: psxport's CPU section restores the active code images itself (`ImageCatalog::adopt`, since the bug reports' machine state), and
`GuestExecution::restoreBoundImages` then retired only the images this game had bound. When the two scenes hold different images, the adopted
ones stayed active with no binding, and both `save` and `load` refuse that.

Fixed: the restore retires every active image before it binds the state's.
