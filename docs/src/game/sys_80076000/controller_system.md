<!-- cakeunbake:generated, do not edit by hand -->

[Prev](controller_setup_screen.md) | [Up](../../../Home.md) | [Next](countdown_timer.md)

# controller_system

Source: `src/game/sys_80076000/controller_system.c`

## Data

None.

## Functions

### controllerSystemInit

```c
s32 controllerSystemInit(void);
```

No docblock yet.

### controllerPollReadData

```c
void controllerPollReadData(void *arg);
```

No docblock yet.

### controllerSendWakeMessage

```c
void controllerSendWakeMessage(void);
```

No docblock yet.

### flag802E17D0Set

```c
void flag802E17D0Set(void);
```

No docblock yet.

### flag802E17D0WaitClear

```c
void flag802E17D0WaitClear(void);
```

No docblock yet.

### rumbleStart

```c
void rumbleStart(s32 slot, s32 value, s32 param, s32 period);
```

No docblock yet.

### controllerMarkSlotConnected

```c
void controllerMarkSlotConnected(s32 arg0);
```

No docblock yet.

### controllerPakRefreshAll

```c
void controllerPakRefreshAll(void);
```

No docblock yet.

### controllerSystemRescan

```c
s32 controllerSystemRescan(void);
```

No docblock yet.

### controllerCheckAllStillPresent

```c
s32 controllerCheckAllStillPresent(void);
```

No docblock yet.

### controllerRefreshPresence

```c
void controllerRefreshPresence(void);
```

No docblock yet.

### controllerFirstConnectedIndex

```c
s32 controllerFirstConnectedIndex(void);
```

No docblock yet.

### controllerPakProbe

```c
s32 controllerPakProbe(s32 channel);
```

No docblock yet.

### entryNameDecode

```c
void entryNameDecode(u8 *name, u8 *entry);
```

No docblock yet.

### pakGetFileStateLocked

```c
s32 pakGetFileStateLocked(s32 arg0, void *arg1, s32 *arg2);
```

Read the file states of one controller pak while holding the pak lock.

Behavior:

- Wait for the pak message queue, then read the state of each of the 16 directory slots into consecutive 0x20 byte records, count the files found and blank the record of an empty slot. Stop at the first error and return its code.

### controllerPakFindFile

```c
s32 controllerPakFindFile(s32 channel, s32 *fileNumber);
```

No docblock yet.

### controllerPakFileOpA

```c
s32 controllerPakFileOpA(s32 channel, Unknown800A979C *state);
```

No docblock yet.

### controllerPakReadPageChecked

```c
s32 controllerPakReadPageChecked(s32 channel, s32 fileNumber, s32 *page);
```

No docblock yet.

### controllerPakWritePageVerified

```c
s32 controllerPakWritePageVerified(s32 arg0, s32 arg1, s32 *arg2);
```

No docblock yet.

### controllerStatusLocked

```c
s32 controllerStatusLocked(s32 channel);
```

No docblock yet.

### pagePayloadChecksum

```c
s32 pagePayloadChecksum(const u8 *page);
```

No docblock yet.

### controllerPakFreeBytes

```c
s32 controllerPakFreeBytes(s32 channel, s32 *freeBytes);
```

No docblock yet.

---

## Related

- Uses: [abi](../../../include/PR/abi.md), [ai_commands](../../../include/game/ai_commands.md), [mapped_data](../../../include/game/mapped_data.md), [sys_80076000](../../../include/game/sys_80076000.md), [bt_common_types_d507c48987bb](../../../include/shared/bt_common_types_d507c48987bb.md), [bt_records](../../../include/shared/bt_records.md), [bt_span_1000_code_80091a60](../../../include/shared/bt_span_1000_code_80091a60.md), [code_80077930](../../../include/span_1000/code_80077930.md), [code_80094704](../../../include/span_1000/code_80094704.md), [code_800e9538](../../../include/span_1000/code_800e9538.md)
- Used By: none
- Related Blobs: none
