# 10 / saving and restoring

[Index](Home.md) · [Previous](09-Tempo-and-transport.md) · [Next](11-Connections.md)

**Applies to 0.7.5-dev.** Native candidate; browser preset recall regression remains open. On the physical Box, SDK-reserved SHIFT combinations require host verification. See [version 0.8 preview](13-Architecture-0.8.md) for the approved, not-yet-released mapping.

## 10.1 user patterns

![Save workflow](assets/save.svg)

There are 32 user slots. Stop the sequence before saving. Open F1 BANK, jump to USER with the category buttons or scroll, select a slot with DATA, then press F2 SAVE. A populated slot requires a second SAVE to confirm overwrite. Wait for the status. To recall later, browse to the slot and click DATA.

The saved snapshot contains length, lane values, step pairs and trigger assignments. It does not record audio. Recall restores the stored bar count. Master/clock and other host parameters are not promised to be included in this snapshot.

## 10.2 user sounds

In FX EDIT, press F5 SOUND, choose USER 1–4, then F2 SAVE. Press again if replacing an existing entry. F3 APPLY recalls a sound. User sound slots are lane-specific.

## 10.3 persistence

SAVED TO HOST means the SDK write reported success. SAVED IN RAM ONLY indicates the current session retains a copy but host persistence failed. BUSY / STOP FIRST means stop and allow queued edits to settle. INVALID STORED SLOT means validation failed. Empty slots cannot be loaded.

Actual SDK Chromium IndexedDB persistence has been tested on 0.7.2/0.7.3 in a purpose-built test page, not every public host or real microSD. Keep backups using the host's supported storage mechanisms; do not assume storage is shared across origins/devices or firmware IDs. No separate project-file browser, export or automatic backups are implemented.

---

[Index](Home.md) · [Previous chapter](09-Tempo-and-transport.md) · [Next chapter](11-Connections.md)
