# 10 / saving and restoring

[Index](Home.md) · [Previous](09-Tempo-and-transport.md) · [Next](11-Connections.md)

**Applies to 0.8.0-dev — migration candidate, qualification pending.** Immediate recall only; next-bar recall, full panic and advanced tools remain open. See [migration gates](https://github.com/zentreq/pocket-fx-vibe/blob/main/docs/MIGRATION-0.8.md).

## 10.1 patterns

![Save workflow](assets/save.svg)

Stop, SHIFT+K2 SAVE. Turn DATA to USER 1–32, click DATA or F3 SAVE; click again if overwrite confirmation appears. RETURN leaves overlay. Snapshot includes length, lane settings, step pairs and assignments, not audio. K2 BANK recalls stored length.

## 10.2 sounds

FX F5 SOUND or SHIFT+K5. Turn DATA to USER 1–4, F2 SAVE; repeat if replacing. Click DATA to recall and close.

## 10.3 status and persistence

SAVED TO HOST means SDK write succeeded. SAVED IN RAM ONLY indicates failed persistence but a session copy; pattern active identity is not renamed on failure. BUSY / STOP FIRST means stop and allow queued edits to drain. Invalid/empty slots reject recall. Existing storage formats unchanged. Prior SDK Chromium IndexedDB passed; candidate needs its own regression test. Back up through supported host storage; origins/devices may differ.

---

[Index](Home.md) · [Previous chapter](09-Tempo-and-transport.md) · [Next chapter](11-Connections.md)
