# Signs and names in menus

`smtvv.ui_common_blueprint`, the game's `BPL_UICommon`, a Blueprint the game loads when it needs it.

A Blueprint the game keeps only while a menu needs it; at another time your first call loads it.

| Function | What it does |
| --- | --- |
| [`DeleteButtonHelp`](#deletebuttonhelp) | Does nothing in the retail game. |
| [`GetBtlNkmIndex`](#getbtlnkmindex) | Tells which of the three battle places a demon has, or 255. |
| [`GetCampMessagePos`](#getcampmessagepos) | Tells where the menu's messages stand. |
| [`GetCharaName`](#getcharaname) | Tells a demon's name. For the protagonist it gives the inner name of the human's data, not the one the player chose. |
| [`GetCharaSkillCount`](#getcharaskillcount) | Tells how often a demon's skill was raised. |
| [`GetIconSprID_Item`](#geticonsprid_item) | Tells the sign for a kind of item. |
| [`GetIconSprId_Skill`](#geticonsprid_skill) | Tells the sign for a kind of skill. |
| [`GetIconSprId_Skill_Attr`](#geticonsprid_skill_attr) | Tells the sign for an element. |
| [`GetItemIconId`](#getitemiconid) | Tells which kind of sign an item has. |
| [`GetNkmIndex_DevilId`](#getnkmindex_devilid) | Tells where a kind of demon is in the party's data, or -1. |
| [`GetSkillIconFromSkillTekisei`](#getskilliconfromskilltekisei) | Tells the kind of skill a potential is for. |
| [`GetWBSlotArrange`](#getwbslotarrange) | Tells where a window is held for a place on the screen. |
| [`IsSkillMasterIconView`](#isskillmastericonview) | Tells whether a skill has the sign of an innate skill. |
| [`SetElementIcon`](#setelementicon) | Puts a sign onto a picture of a window. |

### DeleteButtonHelp

Does nothing in the retail game.

```lua
smtvv.ui_common_blueprint.DeleteButtonHelp()
```

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetBtlNkmIndex

Tells which of the three battle places a demon has, or 255.

```lua
smtvv.ui_common_blueprint.GetBtlNkmIndex(NkmIndex: integer) -> BtlNkmIndex: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |

**Gives** `BtlNkmIndex` (integer)

In the game: `GetBtlNkmIndex(17)` gave `255` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetCampMessagePos

Tells where the menu's messages stand.

```lua
smtvv.ui_common_blueprint.GetCampMessagePos() -> Anchors: Anchors, Pos: Vector2D, Alignment: Vector2D
```

**Gives** `Anchors` ([Anchors](engine/values.md#anchors)), `Pos` ([Vector2D](engine/values.md#vector2d)), `Alignment` ([Vector2D](engine/values.md#vector2d))

In the game: `GetCampMessagePos()` gave `{Maximum = {X = 0.5, Y = 1}, Minimum = {X = 0.5, Y = 1}}, {X = 0, Y = -250}, {X = 0.5, Y = 0}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetCharaName

Tells a demon's name. For the protagonist it gives the inner name of the human's data, not the one the player chose.

```lua
smtvv.ui_common_blueprint.GetCharaName(NkmIndex: integer) -> Name: text
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, or below 0 for the protagonist |

**Gives** `Name` (text)

In the game: `GetCharaName(17)` gave `"Artemis"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetCharaSkillCount

Tells how often a demon's skill was raised.

```lua
smtvv.ui_common_blueprint.GetCharaSkillCount(NkmIndex: integer, SkillId: integer) -> Count: integer
```

| Takes | Type | |
| --- | --- | --- |
| `NkmIndex` | integer | the demon's place in the party's data, 0 to 29 |
| `SkillId` | integer | the skill's number |

**Gives** `Count` (integer)

In the game: `GetCharaSkillCount(17, 52)` gave `0` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetIconSprID_Item

Tells the sign for a kind of item.

```lua
smtvv.ui_common_blueprint.GetIconSprID_Item(ItemIconId: E_ITEM_ICON_ID) -> SprId: E_ICON_SPR_ID
```

| Takes | Type | |
| --- | --- | --- |
| `ItemIconId` | [E_ITEM_ICON_ID](enums.md#e_item_icon_id) | the kind of item |

**Gives** `SprId` ([E_ICON_SPR_ID](enums.md#e_icon_spr_id))

In the game: `GetIconSprID_Item("E_ITEM_ICON_ID_DUMMY")` gave `"E_ICON_SPR_ID_DUMMY31"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetIconSprId_Skill

Tells the sign for a kind of skill.

```lua
smtvv.ui_common_blueprint.GetIconSprId_Skill(SkillIcon: E_SKILL_ICON) -> SprId: E_ICON_SPR_ID
```

| Takes | Type | |
| --- | --- | --- |
| `SkillIcon` | [E_SKILL_ICON](enums.md#e_skill_icon) | the kind of skill |

**Gives** `SprId` ([E_ICON_SPR_ID](enums.md#e_icon_spr_id))

In the game: `GetIconSprId_Skill("E_SKILL_ICON_PHISICS")` gave `"E_ICON_SPR_ID_PHYSICS"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetIconSprId_Skill_Attr

Tells the sign for an element.

```lua
smtvv.ui_common_blueprint.GetIconSprId_Skill_Attr(Selection: E_ATTRIBUTE_TYPE) -> SprId: E_ICON_SPR_ID
```

| Takes | Type | |
| --- | --- | --- |
| `Selection` | [E_ATTRIBUTE_TYPE](enums.md#e_attribute_type) | the element |

**Gives** `SprId` ([E_ICON_SPR_ID](enums.md#e_icon_spr_id))

In the game: `GetIconSprId_Skill_Attr("E_ATTRIBUTE_TYPE_PHISICS")` gave `"E_ICON_SPR_ID_PHYSICS"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetItemIconId

Tells which kind of sign an item has.

```lua
smtvv.ui_common_blueprint.GetItemIconId(ItemId: integer) -> IconId: E_ITEM_ICON_ID
```

| Takes | Type | |
| --- | --- | --- |
| `ItemId` | integer | the item's number |

**Gives** `IconId` ([E_ITEM_ICON_ID](enums.md#e_item_icon_id))

In the game: `GetItemIconId(1)` gave `"E_ITEM_ICON_ID_CURE"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetNkmIndex_DevilId

Tells where a kind of demon is in the party's data, or -1.

```lua
smtvv.ui_common_blueprint.GetNkmIndex_DevilId(DevilId: integer) -> NkmIndex: integer
```

| Takes | Type | |
| --- | --- | --- |
| `DevilId` | integer | the kind of demon, by its number |

**Gives** `NkmIndex` (integer)

In the game: `GetNkmIndex_DevilId(31)` gave `17` on the map and in a battle

**Called by** 4 functions of the game's Blueprints, in `BP_GardenDevil`, `BP_GardenTalk`, `LV_EventUnite2`.

*From the game's own Blueprints that use it. Seen in the running game.*

### GetSkillIconFromSkillTekisei

Tells the kind of skill a potential is for.

```lua
smtvv.ui_common_blueprint.GetSkillIconFromSkillTekisei(Tekisei: E_SKILL_TEKISEI_CATEGORY) -> SkillIcon: E_SKILL_ICON
```

| Takes | Type | |
| --- | --- | --- |
| `Tekisei` | [E_SKILL_TEKISEI_CATEGORY](enums.md#e_skill_tekisei_category) | the potential |

**Gives** `SkillIcon` ([E_SKILL_ICON](enums.md#e_skill_icon))

In the game: `GetSkillIconFromSkillTekisei("E_SKILL_TEKISEI_CATEGORY_PHISICS")` gave `"E_SKILL_ICON_PHISICS"` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### GetWBSlotArrange

Tells where a window is held for a place on the screen.

```lua
smtvv.ui_common_blueprint.GetWBSlotArrange(PosType: E_UI_POS_TYPE) -> Anchors: Anchors, Alignment: Vector2D
```

| Takes | Type | |
| --- | --- | --- |
| `PosType` | [E_UI_POS_TYPE](enums.md#e_ui_pos_type) | the place |

**Gives** `Anchors` ([Anchors](engine/values.md#anchors)), `Alignment` ([Vector2D](engine/values.md#vector2d))

In the game: `GetWBSlotArrange("E_UI_POS_TYPE_LEFT")` gave `{Maximum = {X = 0, Y = 0.5}, Minimum = {X = 0, Y = 0.5}}, {X = 0, Y = 0.5}` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### IsSkillMasterIconView

Tells whether a skill has the sign of an innate skill.

```lua
smtvv.ui_common_blueprint.IsSkillMasterIconView(SkillId: integer) -> ret: boolean
```

| Takes | Type | |
| --- | --- | --- |
| `SkillId` | integer | the skill's number |

**Gives** `ret` (boolean)

In the game: `IsSkillMasterIconView(52)` gave `false` on the map and in a battle

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### SetElementIcon

Puts a sign onto a picture of a window.

```lua
smtvv.ui_common_blueprint.SetElementIcon(Img: Image, SprId: E_ICON_SPR_ID)
```

| Takes | Type | |
| --- | --- | --- |
| `Img` | Image | the picture |
| `SprId` | [E_ICON_SPR_ID](enums.md#e_icon_spr_id) | the sign |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*
