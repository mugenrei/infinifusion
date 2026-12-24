# The skills of a fighter

`/Script/Project.StatusSkillCtrlBase`, a kind of `Actor`.

The menu's window that lists what one fighter can do. It shows 8 lines. The Blueprint is `BP_StatusSkillCtrl_C`.

| Function | What it does |
| --- | --- |
| [`BIEPanelSkillNoDataTextDispOff`](#biepanelskillnodatatextdispoff) | The Blueprint takes that away. |
| [`BIEPanelSkillNoDataTextDispOn`](#biepanelskillnodatatextdispon) | The Blueprint writes that there is nothing. |
| [`BIESetBlankPanel`](#biesetblankpanel) | The Blueprint draws a line without a skill. |
| [`BIESetInitializeCursorAnimation`](#biesetinitializecursoranimation) | The Blueprint makes the cursor ready to come in. |
| [`BIESetInitializeListAnimation`](#biesetinitializelistanimation) | The Blueprint makes a line ready to come in. |
| [`BIESetMagatsuhiPanel`](#biesetmagatsuhipanel) | The Blueprint draws a Magatsuhi Skill. |
| [`BIESetSkillCursorAnimation`](#biesetskillcursoranimation) | The Blueprint shows or hides the cursor on a line. |
| [`BIESetSkillCursorAnimationByUseAnimeType`](#biesetskillcursoranimationbyuseanimetype) | The Blueprint shows the cursor while a skill is being used. |
| [`BIESetSkillNameColor`](#biesetskillnamecolor) | The Blueprint colours a line. |
| [`BIESetSkillPanel`](#biesetskillpanel) | The Blueprint draws a skill. |
| [`BIESetSkillPanelFaceIconColor`](#biesetskillpanelfaceiconcolor) | The Blueprint colours the small face on a line. |
| [`BIESetUniquePanel`](#biesetuniquepanel) | The Blueprint draws a skill only this demon has. |
| [`BIESkillPanelDispOff`](#bieskillpaneldispoff) | The Blueprint hides a line. |
| [`CreatePartyMagatsuhiSkillList`](#createpartymagatsuhiskilllist) | Lists a fighter's Magatsuhi Skills. |
| [`CreatePartySkillList`](#createpartyskilllist) | Lists a fighter's skills. |
| [`DeleteSkillList`](#deleteskilllist) | Empties the list. |
| [`GetSkillDisplayNumber`](#getskilldisplaynumber) | Counts the visible lines. |
| [`IsListAnimation`](#islistanimation) | Tells whether they are coming in. |
| [`SetPartySkillPanel`](#setpartyskillpanel) | Draws the lines. |
| [`StartFadeOutListAnimation`](#startfadeoutlistanimation) | Lets the lines go away. |
| [`StartListAnimation`](#startlistanimation) | Lets the lines come in, one after the other. |
| [`StopListAnimation`](#stoplistanimation) | Ends that. |
| [`UpdateSkillListAnimation`](#updateskilllistanimation) | Shows or hides the cursor on all lines. |

### BIEPanelSkillNoDataTextDispOff

The Blueprint takes that away.

```lua
BIEPanelSkillNoDataTextDispOff()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIEPanelSkillNoDataTextDispOn

The Blueprint writes that there is nothing.

```lua
BIEPanelSkillNoDataTextDispOn()
```

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetBlankPanel

The Blueprint draws a line without a skill.

```lua
BIESetBlankPanel(InIndex: integer, InBlankType: integer, InFaceIconId: integer, InUseSkill: integer, InDispOnFlag: boolean, InDispOnFaceIcon: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InBlankType` | integer | free, or not there yet |
| `InFaceIconId` | integer | the demon whose small face is shown |
| `InUseSkill` | integer | which colour: usable or not |
| `InDispOnFlag` | boolean | true to show it |
| `InDispOnFaceIcon` | boolean | true to show the face |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BIESetInitializeCursorAnimation

The Blueprint makes the cursor ready to come in.

```lua
BIESetInitializeCursorAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetInitializeListAnimation

The Blueprint makes a line ready to come in.

```lua
BIESetInitializeListAnimation(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetMagatsuhiPanel

The Blueprint draws a Magatsuhi Skill.

```lua
BIESetMagatsuhiPanel(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InSkillId` | integer | the skill |
| `InFaceIconId` | integer | the demon whose small face is shown |
| `InCost` | integer | what it costs |
| `InUseSkill` | integer | which colour: usable or not |
| `InTekiseiParam` | integer | the skill potential |
| `InUseType` | integer | whether it can be used in the menu |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BIESetSkillCursorAnimation

The Blueprint shows or hides the cursor on a line.

```lua
BIESetSkillCursorAnimation(InIndex: integer, InType: integer, InAnimeType: integer, InCursorOn: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |
| `InAnimeType` | integer | which animation |
| `InCursorOn` | boolean | true with the cursor |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillCursorAnimationByUseAnimeType

The Blueprint shows the cursor while a skill is being used.

```lua
BIESetSkillCursorAnimationByUseAnimeType(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillNameColor

The Blueprint colours a line.

```lua
BIESetSkillNameColor(InIndex: integer, InUseSkill: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InUseSkill` | integer | which colour: usable or not |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetSkillPanel

The Blueprint draws a skill.

```lua
BIESetSkillPanel(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InSkillId` | integer | the skill |
| `InFaceIconId` | integer | the demon whose small face is shown |
| `InCost` | integer | what it costs |
| `InUseSkill` | integer | which colour: usable or not |
| `InTekiseiParam` | integer | the skill potential |
| `InUseType` | integer | whether it can be used in the menu |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BIESetSkillPanelFaceIconColor

The Blueprint colours the small face on a line.

```lua
BIESetSkillPanelFaceIconColor(InIndex: integer, InType: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InType` | integer | which look |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### BIESetUniquePanel

The Blueprint draws a skill only this demon has.

```lua
BIESetUniquePanel(InIndex: integer, InSkillId: integer, InFaceIconId: integer, InCost: integer, InUseSkill: integer, InTekiseiParam: integer, InUseType: integer, InDispOnFlag: boolean)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |
| `InSkillId` | integer | the skill |
| `InFaceIconId` | integer | the demon whose small face is shown |
| `InCost` | integer | what it costs |
| `InUseSkill` | integer | which colour: usable or not |
| `InTekiseiParam` | integer | the skill potential |
| `InUseType` | integer | whether it can be used in the menu |
| `InDispOnFlag` | boolean | true to show it |

**Called by** no Blueprint of the game.

*From the game's own Blueprints that use it.*

### BIESkillPanelDispOff

The Blueprint hides a line.

```lua
BIESkillPanelDispOff(InIndex: integer)
```

| Takes | Type | |
| --- | --- | --- |
| `InIndex` | integer | the line |

**Called by** no Blueprint of the game.

*Only from its name and types: a guess.*

### CreatePartyMagatsuhiSkillList

Lists a fighter's Magatsuhi Skills.

```lua
CreatePartyMagatsuhiSkillList(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the number in the party; below 0 for the protagonist |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### CreatePartySkillList

Lists a fighter's skills.

```lua
CreatePartySkillList(InNkmIndex: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InNkmIndex` | integer | the number in the party; below 0 for the protagonist |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### DeleteSkillList

Empties the list.

```lua
DeleteSkillList() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetSkillDisplayNumber

Counts the visible lines.

```lua
GetSkillDisplayNumber() -> integer
```

**Gives** integer

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### IsListAnimation

Tells whether they are coming in.

```lua
IsListAnimation() -> boolean
```

**Gives** boolean

**Called by** 2 functions of the game's Blueprints, in `BP_StatusSkillCtrl`.

*From the game's own Blueprints that use it.*

### SetPartySkillPanel

Draws the lines.

```lua
SetPartySkillPanel(InType: integer) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | 0 without the cursor, another number with it |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartFadeOutListAnimation

Lets the lines go away.

```lua
StartFadeOutListAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StartListAnimation

Lets the lines come in, one after the other.

```lua
StartListAnimation(InCursorAnimation: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InCursorAnimation` | boolean | true with the cursor |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### StopListAnimation

Ends that.

```lua
StopListAnimation() -> boolean
```

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### UpdateSkillListAnimation

Shows or hides the cursor on all lines.

```lua
UpdateSkillListAnimation(InType: integer, InCursorOn: boolean) -> boolean
```

| Takes | Type | |
| --- | --- | --- |
| `InType` | integer | which look |
| `InCursorOn` | boolean | true with the cursor |

**Gives** boolean

**Called by** 1 function of the game's Blueprints, in `BP_StatusSkillCtrl`.

*Read in its code. From the game's own Blueprints that use it.*
