# Which gifts of the extras are there

`/Script/Project.BenefitDataReader`, a kind of `Object`.

Looks which gifts of the DLC the player can take now.

| Function | What it does |
| --- | --- |
| [`BenefitDataRead`](#benefitdataread) | Does that. |

### BenefitDataRead

Does that.

```lua
BenefitDataRead(pDlcTableData: DlcTableData)
```

| Takes | Type | |
| --- | --- | --- |
| `pDlcTableData` | DlcTableData | the [list of the extras](DlcTableData.md) |

**Called by** 1 function of the game's Blueprints, in `BP_BenefitSelectCtrl`.

*From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `ReadComplete` | function | called when the gifts for the player are read | `BP_BenefitSelectCtrl` |
