# Blueprints: Design / Common

What the scenes of the story share.

How to call or watch them is under [the game's classes](../classes.md).

### BP_Event_BlackHole_C

An effect over the whole picture, with values a scene can move.

`/Game/Design/Event/Common/MaterialPostProcess/BP_Event_BlackHole.BP_Event_BlackHole_C`, a kind of `Actor`.

```lua
SetPostProcessVolume(PostProcessVolume: PostProcessVolume, Index: integer)
CheckColor(Color1: LinearColor, Color2: LinearColor) -> Return: boolean
GetNameToParamVal(ParamName: name, DefaultVal: number) -> Val: number
GetNameToParamColor(ParamName: name, DefaultColor: LinearColor) -> Color: LinearColor
SetNameToParamVal(ParamName: name, Val: number)
SetNameToParamColor(ParamName: name, Color: LinearColor)
```

### BP_Event_ChromaBlur_C

An effect over the whole picture, with values a scene can move.

`/Game/Design/Event/Common/MaterialPostProcess/BP_Event_ChromaBlur.BP_Event_ChromaBlur_C`, a kind of `Actor`.

```lua
GetNameToParam(ParamName: name) -> Val: number
SetNameToParam(ParamName: name, Val: number)
SetPostProcessVolume(PostProcessVolume: PostProcessVolume, Index: integer)
```

### BP_Event_ColorEffect_C

An effect over the whole picture, with values a scene can move.

`/Game/Design/Event/Common/MaterialPostProcess/BP_Event_ColorEffect.BP_Event_ColorEffect_C`, a kind of `Actor`.

```lua
SetPostProcessVolume(PostProcessVolume: PostProcessVolume, Index: integer)
CheckColor(Color1: LinearColor, Color2: LinearColor) -> Return: boolean
GetNameToParamVal(ParamName: name) -> Val: number
GetNameToParamColor(ParamName: name) -> Color: LinearColor
SetNameToParamVal(ParamName: name, Val: number)
SetNameToParamColor(ParamName: name, Color: LinearColor)
```

### BP_Event_KadishtuArea_C

An effect over the whole picture, with values a scene can move.

`/Game/Design/Event/Common/MaterialPostProcess/BP_Event_KadishtuArea.BP_Event_KadishtuArea_C`, a kind of `Actor`.

```lua
SetPostProcessVolume(PostProcessVolume: PostProcessVolume, Index: integer)
CheckColor(Color1: LinearColor, Color2: LinearColor) -> Return: boolean
GetNameToParamVal(ParamName: name, DefaultVal: number) -> Val: number
GetNameToParamColor(ParamName: name, DefaultColor: LinearColor) -> Color: LinearColor
SetNameToParamVal(ParamName: name, Val: number)
SetNameToParamColor(ParamName: name, Color: LinearColor)
```

### BP_Event_RadialBlur_C

An effect over the whole picture, with values a scene can move.

`/Game/Design/Event/Common/MaterialPostProcess/BP_Event_RadialBlur.BP_Event_RadialBlur_C`, a kind of `Actor`.

```lua
GetNameToParam(ParamName: name) -> Val: number
SetNameToParam(ParamName: name, Val: number)
SetPostProcessVolume(PostProcessVolume: PostProcessVolume, Index: integer)
```

### WB_EventDispCharaName_gustave_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0031_name_gustave/WB_EventDispCharaName_gustave.WB_EventDispCharaName_gustave_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_tao_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0180_name_tao/WB_EventDispCharaName_tao.WB_EventDispCharaName_tao_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_miyazu_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0185_name_miyazu/WB_EventDispCharaName_miyazu.WB_EventDispCharaName_miyazu_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_yuzuru_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0185_name_yuzuru/WB_EventDispCharaName_yuzuru.WB_EventDispCharaName_yuzuru_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_ichirou_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0215_name_ichirou/WB_EventDispCharaName_ichirou.WB_EventDispCharaName_ichirou_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_sophia_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0251_name_sophia/WB_EventDispCharaName_sophia.WB_EventDispCharaName_sophia_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_gokou_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0300_name_gokou/WB_EventDispCharaName_gokou.WB_EventDispCharaName_gokou_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_joka_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0330_name_joka/WB_EventDispCharaName_joka.WB_EventDispCharaName_joka_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_yakumo_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0340_name_yakumo/WB_EventDispCharaName_yakumo.WB_EventDispCharaName_yakumo_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_abdiel_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0350_name_abdiel/WB_EventDispCharaName_abdiel.WB_EventDispCharaName_abdiel_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_koshimizu_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0360_name_koshimizu/WB_EventDispCharaName_koshimizu.WB_EventDispCharaName_koshimizu_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_sahori_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0362_name_sahori/WB_EventDispCharaName_sahori.WB_EventDispCharaName_sahori_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_lahmu_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E0432_name_lahmu/WB_EventDispCharaName_lahmu.WB_EventDispCharaName_lahmu_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_Naamah_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E2022_Namah/WB_EventDispCharaName_Naamah.WB_EventDispCharaName_Naamah_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_lilith_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E2255_name_lilith/WB_EventDispCharaName_lilith.WB_EventDispCharaName_lilith_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_eisheth1_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E2290_name_eisheth/WB_EventDispCharaName_eisheth1.WB_EventDispCharaName_eisheth1_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_mansemat_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E2640_name_mansemat/WB_EventDispCharaName_mansemat.WB_EventDispCharaName_mansemat_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_agrat_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/E2700_agrat/WB_EventDispCharaName_agrat.WB_EventDispCharaName_agrat_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventDispCharaName_yoko_C

It also has the functions of [`PauseUserWidget`](../classes/PauseUserWidget.md).

`/Game/Design/Event/Common/Widget/EN0160_name_yoko/WB_EventDispCharaName_yoko.WB_EventDispCharaName_yoko_C`, a kind of `PauseUserWidget`.

```lua
NameFadeOutOn()
```

### WB_EventSelect_C

The player's choice in a scene.

`/Game/Design/Event/Common/Widget/common/WB_EventSelect.WB_EventSelect_C`, a kind of `UserWidget`.

```lua
KEY_SELECT(select: integer)
GetSelectInvalid() -> NewParam: boolean
```
