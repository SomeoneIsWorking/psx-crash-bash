---
id: "0053"
title: Saves instead of memory card screens
status: planned
created: 2026-12-23
---

# 0053 — Saves instead of memory card screens

psxport plan 0245 for Crash Bash: no screen talks about a memory card. The autosave and Continue are the plan
`autosave-and-continue.md`; this one is every card screen the game can show, read from BOOT's and MENU's text and
`external/crash_bash_decomp/src/overlays/engine/gameflow.c`.

| screen | how the player reaches it | what it becomes |
|---|---|---|
| CHECKING MEMORY CARD IN MEMORY CARD SLOT 1, PLEASE WAIT | every save and load | not shown; the answer is there at once |
| SELECT A GAME SAVE / SELECT GAME TO LOAD, four slots, EMPTY | Adventure's hub save page, LOAD GAME | the list of saves with their dates; the save and load it leads to are the game's |
| CONFIRM OVERWRITE | saving on a used slot | stays |
| SAVING, PLEASE DO NOT REMOVE THE MEMORY CARD | saving | SAVING |
| SAVE COMPLETED, PRESS BUTTON TO CONTINUE | after saving | goes on by itself |
| SAVE FAILED | a write that failed | COULD NOT SAVE |
| no card, unformatted card, format question, FORMATTING, insufficient space | a real card's states | cannot occur: the card file is always there and formatted; one game file holds all four slots |
| THERE IS NO CRASH BASH DATA ON THIS MEMORY CARD | LOAD GAME with no save | NO SAVED GAMES, or LOAD GAME left out |
| THE MEMORY CARD IS CORRUPT | a save whose sum is wrong | SAVE IS DAMAGED |
| INSERT A MEMORY CARD WITH CRASH BASH DATA TO CHECK FOR UNLOCKED LEVELS; THERE ARE NO MORE UNLOCKED LEVELS | the battle menus' offer to unlock levels from a save (MENU, `gameflow.c`) | done without asking: the levels the player's saves unlocked are open |

Owners: `UpdateCardPrompt`, `UpdateSaveMenu`, `RenderSaveMenu`, `ShowCardSlots`, `UpdateSaveScreen`, `card_save`, `card_poll`.
