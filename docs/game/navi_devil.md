# The demon navigator on the map

`smtvv.navi_devil`, the game's `BPL_NaviDevil`, a Blueprint the game loads when it needs it.

The demon that flies along with the player and shows hidden places. A Blueprint.

| Function | What it does |
| --- | --- |
| [`ChangeNaviDevil_FromPawn`](#changenavidevil_frompawn) | Makes a demon that stands on the map the demon navigator. |
| [`ChangeNaviDevilScale`](#changenavidevilscale) | Gives a figure the size a demon navigator has. |
| [`DestroyNaviDevil`](#destroynavidevil) | Takes the demon navigator away. |
| [`DestroyNaviDevil_BeforeEvent`](#destroynavidevil_beforeevent) | Takes the demon navigator away before a scene. |
| [`IsLargeNaviDevil`](#islargenavidevil) | Tells whether a demon navigator is one of the large ones. |
| [`IsPatch103NaviDevil`](#ispatch103navidevil) | Tells whether a demon navigator came with the game's update 1.03. |
| [`LotNaviGimmickExist`](#lotnavigimmickexist) | Draws again which hidden places are there. |
| [`RespawnNaviDevil_AfterEvent`](#respawnnavidevil_afterevent) | Brings the demon navigator back after a scene. |
| [`SetVisibility_NaviEffect`](#setvisibility_navieffect) | Shows or hides the light of the demon navigator. |
| [`SetVisibilityNaviDevil`](#setvisibilitynavidevil) | Shows or hides the demon navigator, as around a scene. |
| [`SpawnNaviDevil`](#spawnnavidevil) | Lets a demon navigator appear, instead of the one that is there. |
| [`UpdateNaviMinimapIcon`](#updatenaviminimapicon) | Shows or hides a demon navigator's sign on the minimap. |
| [`WarpNaviDevilBasePosition`](#warpnavidevilbaseposition) | Puts the demon navigator next to the player at once. |

### ChangeNaviDevil_FromPawn

Makes a demon that stands on the map the demon navigator.

```lua
smtvv.navi_devil.ChangeNaviDevil_FromPawn(Pawn: Pawn, NaviDevil: E_NAVI_DEVIL)
```

| Takes | Type | |
| --- | --- | --- |
| `Pawn` | Pawn | the demon's figure |
| `NaviDevil` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which one it is |

**Called by** 46 functions of the game's Blueprints, among them `MM_M060_EM0140`, `MM_M062_EM0050`, `MM_M062_EM0120_Direct`, `MM_M062_E2271_Direct`.

*From the game's own Blueprints that use it.*

### ChangeNaviDevilScale

Gives a figure the size a demon navigator has.

```lua
smtvv.navi_devil.ChangeNaviDevilScale(Pawn: Actor, NaviType: E_NAVI_DEVIL)
```

| Takes | Type | |
| --- | --- | --- |
| `Pawn` | Actor | the figure |
| `NaviType` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which demon navigator |

**Called by** 63 functions of the game's Blueprints, among them `Pla060`, `MM_M062_EM0050`, `MM_M062_E2305`, `MM_M063_EM0070`.

*From the game's own Blueprints that use it.*

### DestroyNaviDevil

Takes the demon navigator away.

```lua
smtvv.navi_devil.DestroyNaviDevil()
```

**Called by** 18 functions of the game's Blueprints, among them `MM_M060_E0778`, `MM_M060_E0790`, `MM_M060_E0810`, `MM_M060_EM0140`.

*From the game's own Blueprints that use it.*

### DestroyNaviDevil_BeforeEvent

Takes the demon navigator away before a scene.

```lua
smtvv.navi_devil.DestroyNaviDevil_BeforeEvent()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### IsLargeNaviDevil

Tells whether a demon navigator is one of the large ones.

```lua
smtvv.navi_devil.IsLargeNaviDevil(NaviDevil: E_NAVI_DEVIL) -> Large: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NaviDevil` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which one |

**Gives** `Large` (boolean)

In the game: `IsLargeNaviDevil("E_NAVI_DEVIL_DEV059_PIXIE")` gave `false` on the map and in a battle

**Called by** 25 functions of the game's Blueprints, among them `BP_EventNaviDevil023_Ithunn`, `BP_EventNaviDevil035_FionnMaccumhaill`, `BP_EventNaviDevil038_Amanozako`, `BP_EventNaviDevil044_Agathion`.

*From the game's own Blueprints that use it. Seen in the running game.*

### IsPatch103NaviDevil

Tells whether a demon navigator came with the game's update 1.03.

```lua
smtvv.navi_devil.IsPatch103NaviDevil(NaviDevil: E_NAVI_DEVIL) -> DLC: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `NaviDevil` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which one |

**Gives** `DLC` (boolean)

In the game: `IsPatch103NaviDevil("E_NAVI_DEVIL_DEV059_PIXIE")` gave `false` on the map and in a battle

**Called by** 3 functions of the game's Blueprints, in `BPC_CharaFollower`, `BPC_CharaFollower_Flying`.

*From the game's own Blueprints that use it. Seen in the running game.*

### LotNaviGimmickExist

Draws again which hidden places are there.

```lua
smtvv.navi_devil.LotNaviGimmickExist()
```

**Called by** 1 function of the game's Blueprints, in `MM_M063_EM1240`.

*From the game's own Blueprints that use it.*

### RespawnNaviDevil_AfterEvent

Brings the demon navigator back after a scene.

```lua
smtvv.navi_devil.RespawnNaviDevil_AfterEvent()
```

**Called by** 1 function of the game's Blueprints, in `MapCommonCtrl`.

*From the game's own Blueprints that use it.*

### SetVisibility_NaviEffect

Shows or hides the light of the demon navigator.

```lua
smtvv.navi_devil.SetVisibility_NaviEffect(Visible: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Visible` | boolean | true shows it |

**Called by** 3 functions of the game's Blueprints, in `MM_M062_EM0122`, `MM_M062_EM0123`, `MM_M062_EM0124`.

*From the game's own Blueprints that use it.*

### SetVisibilityNaviDevil

Shows or hides the demon navigator, as around a scene.

```lua
smtvv.navi_devil.SetVisibilityNaviDevil(Visible: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Visible` | boolean | true shows it |

**Called by** 229 functions of the game's Blueprints, among them `BP_MapDebug_Garden_SetNaviVisibility`, `MM_M016_E0885_Direct`, `MM_M035_E0825`, `MM_M060_E0762`.

*From the game's own Blueprints that use it.*

### SpawnNaviDevil

Lets a demon navigator appear, instead of the one that is there.

```lua
smtvv.navi_devil.SpawnNaviDevil(NaviDevil: E_NAVI_DEVIL)
```

| Takes | Type | |
| --- | --- | --- |
| `NaviDevil` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which one, such as `"E_NAVI_DEVIL_DEV059_PIXIE"` |

```lua
smtvv.navi_devil.SpawnNaviDevil("E_NAVI_DEVIL_DEV038_AMANOZAKO")
```

**Called by** 8 functions of the game's Blueprints, among them `BP_MapDebug_NaviDevilSpawn`, `MM_M063_EM0070`, `MM_M060_EM2480`, `MM_M061_EM2380`.

*From the game's own Blueprints that use it.*

### UpdateNaviMinimapIcon

Shows or hides a demon navigator's sign on the minimap.

```lua
smtvv.navi_devil.UpdateNaviMinimapIcon(Navi: E_NAVI_DEVIL, FlagSwitch: boolean, NaviNotChange: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `Navi` | [E_NAVI_DEVIL](enums.md#e_navi_devil) | which one |
| `FlagSwitch` | boolean | true shows it |
| `NaviNotChange` | boolean | true in all of the game's calls |

**Called by** 27 functions of the game's Blueprints, among them `MM_M060_E0763`, `MM_M060_E0778`, `MM_M060_E0790`, `MM_M060_E0810`.

*From the game's own Blueprints that use it.*

### WarpNaviDevilBasePosition

Puts the demon navigator next to the player at once.

```lua
smtvv.navi_devil.WarpNaviDevilBasePosition(CalcOnGround: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `CalcOnGround` | boolean | true looks for the ground there |

**Called by** 212 functions of the game's Blueprints, among them `MM_M016_E0885_Direct`, `MM_M036_E0631`, `MM_M060_E0762`, `MM_M060_E0763`.

*From the game's own Blueprints that use it.*
