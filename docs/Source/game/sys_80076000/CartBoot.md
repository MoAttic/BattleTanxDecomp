<!-- cakeunbake:generated, do not edit by hand -->

[Prev](CameraView) | [Up](Home) | [Next](CartCommands)

# CartBoot

Source: `src/game/sys_80076000/cart_boot.c`

## Data

None.

## Functions

### cartFlushDataCache

```c
void cartFlushDataCache(void);
```

No docblock yet.

### cartInvalidateInstructionCache

```c
void cartInvalidateInstructionCache(void);
```

No docblock yet.

### cartReadStatus

```c
int cartReadStatus(void);
```

No docblock yet.

### cartWriteStatus

```c
void cartWriteStatus(int status);
```

No docblock yet.

### cartExceptionHandler

```c
void cartExceptionHandler(void);
```

No docblock yet.

### cartExceptionSaveContext

```c
void cartExceptionSaveContext(void);
```

No docblock yet.

### cartDmaRead

```c
void cartDmaRead(s32 arg0, s32 arg1, s32 arg2);
```

No docblock yet.

### bootStartIdleThread

```c
void bootStartIdleThread(s32 arg0);
```

No docblock yet.

### bootIdleThread

```c
void bootIdleThread(s32 arg0);
```

No docblock yet.

### bootCreateQueueAndRunMain

```c
void bootCreateQueueAndRunMain(void *arg);
```

No docblock yet.

---

## Related

- Uses: [BtSpan1000Code80077930](BtSpan1000Code80077930), [Code80077930](Code80077930), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
