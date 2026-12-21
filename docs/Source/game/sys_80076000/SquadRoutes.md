<!-- cakeunbake:generated, do not edit by hand -->

[Prev](SpatialGrid) | [Up](Home) | [Next](StringLength)

# SquadRoutes

Source: `src/game/sys_80076000/squad_routes.c`

## Data

### struct Record800A4610A

```c
struct Record800A4610A
```

No docblock yet.

### struct Record800A4610B

```c
struct Record800A4610B
```

No docblock yet.

### struct Record800A4610C

```c
struct Record800A4610C
```

No docblock yet.

## Functions

### callbackWordFlagGet

```c
u8 callbackWordFlagGet(CallbackWord *arg0);
```

No docblock yet.

### playerCameraSetUnitOffset

```c
void playerCameraSetUnitOffset(PlayerRecord *player, s32 unused, CombatUnit *unit);
```

No docblock yet.

### callbackControlSetFF

```c
void callbackControlSetFF(s32 arg0);
```

No docblock yet.

### squadSetModesFromVisibility

```c
void *squadSetModesFromVisibility(s16 *arg0, s32 arg1);
```

No docblock yet.

### makeUnitActive

```c
static inline CombatUnit *makeUnitActive(Unknown800A4500 *squad, CombatUnit *unit, s16 *slot);
```

No docblock yet.

### squadFindActiveUnit

```c
CombatUnit *squadFindActiveUnit(Unknown800A4500 *squad);
```

No docblock yet.

### unitRouteSelectNextA

```c
s32 unitRouteSelectNextA(s16 *arg0);
```

No docblock yet.

### unitRouteSelectNextB

```c
s32 unitRouteSelectNextB(s16 *arg0);
```

No docblock yet.

### unitResolveTargetRoute

```c
s32 unitResolveTargetRoute(void *arg0);
```

No docblock yet.

### playerAddPoint

```c
void playerAddPoint(s32 arg0, f32 *arg1, s32 arg2, s32 arg3);
```

No docblock yet.

### effectSpawnStationsForPlayers

```c
void effectSpawnStationsForPlayers(void);
```

No docblock yet.

---

## Related

- Uses: [BtCallbackControl](BtCallbackControl), [BtCallbackWord](BtCallbackWord), [BtNavigationMesh](BtNavigationMesh), [BtPlayer](BtPlayer), [BtRecords](BtRecords), [BtSpan1000Code8007A470](BtSpan1000Code8007A470), [BtUnit](BtUnit), [Code80097038](Code80097038), [Code800A27D0](Code800A27D0), [Code800E9538](Code800E9538), [MappedData](MappedData), [Sys80076000](Sys80076000)
- Used By: none
- Related Blobs: none
