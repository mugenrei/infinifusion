# The party's panels on the map

`/Script/Project.MapCharaPanelCtrlBase`, a kind of `Actor`.

The four small panels with HP and MP while the player walks around. The Blueprint is `BP_MapCharaPanelCtrl_C`.

| Function | What it does |
| --- | --- |
| [`BIESetInitializeMapCharaPanelAnimation`](#biesetinitializemapcharapanelanimation) | The Blueprint makes a panel ready to come in. |
| [`BIESetMapCharaPanelFadeOutPanelAnimation`](#biesetmapcharapanelfadeoutpanelanimation) | The Blueprint lets a panel go away. |
| [`IsMapCharaPanelAnimation`](#ismapcharapanelanimation) | Tells whether they are coming in. |
| [`StartMapCharaPanelAnimation`](#startmapcharapanelanimation) | Lets the four panels come in, one after the other. |
| [`StartMapCharaPanelFadeOutAnimation`](#startmapcharapanelfadeoutanimation) | Lets the four panels go away. |
| [`StopMapCharaPanelAnimation`](#stopmapcharapanelanimation) | Ends that. |

### BIESetInitializeMapCharaPanelAnimation

The Blueprint makes a panel ready to come in.

```lua
BIESetInitializeMapCharaPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel, 0 to 3 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetMapCharaPanelFadeOutPanelAnimation

The Blueprint lets a panel go away.

```lua
BIESetMapCharaPanelFadeOutPanelAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the panel, 0 to 3 |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### IsMapCharaPanelAnimation

Tells whether they are coming in.

```lua
IsMapCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartMapCharaPanelAnimation

Lets the four panels come in, one after the other.

```lua
StartMapCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartMapCharaPanelFadeOutAnimation

Lets the four panels go away.

```lua
StartMapCharaPanelFadeOutAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopMapCharaPanelAnimation

Ends that.

```lua
StopMapCharaPanelAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_MapCharaPanelCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
