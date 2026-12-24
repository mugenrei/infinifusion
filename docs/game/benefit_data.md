# What a finished game gives the next

`smtvv.benefit_data`, the game's `BPL_BenefitData`.

| Function | What it does |
| --- | --- |
| [`ExtractBenefitDevilMsgDataList`](#extractbenefitdevilmsgdatalist) | Lists the demons in it. |
| [`GetBenefitItemData`](#getbenefititemdata) | Lists the items a finished game gives, by its end. |
| [`ObtainBenefits`](#obtainbenefits) | Gives the player what is in it, as at the start of the next game. |

### ExtractBenefitDevilMsgDataList

Lists the demons in it.

```lua
smtvv.benefit_data.ExtractBenefitDevilMsgDataList(BenefitData: BenefitData) -> devilDataList: BenefitDevilMsgDataList
```

| Takes | Type | |
| --- | --- | --- |
| `BenefitData` | [BenefitData](structs.md#benefitdata) | what a finished game gives, a `BenefitData` |

**Gives** `devilDataList` ([BenefitDevilMsgDataList](structs.md#benefitdevilmsgdatalist))

**Called by** 1 function of the game's Blueprints, in `BP_BenefitSelectCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### GetBenefitItemData

Lists the items a finished game gives, by its end.

```lua
smtvv.benefit_data.GetBenefitItemData(pTableObj: BenefitDataTable, route: E_BENEFIT_ROUTE) -> retData: BenefitItemMsgDataList
```

| Takes | Type | |
| --- | --- | --- |
| `pTableObj` | BenefitDataTable | the table |
| `route` | [E_BENEFIT_ROUTE](enums.md#e_benefit_route) | the end |

**Gives** `retData` ([BenefitItemMsgDataList](structs.md#benefititemmsgdatalist))

**Called by** 1 function of the game's Blueprints, in `BP_BenefitSelectCtrl`.

*Read in its code. From the game's own Blueprints that use it.*

### ObtainBenefits

Gives the player what is in it, as at the start of the next game.

```lua
smtvv.benefit_data.ObtainBenefits(BenefitData: BenefitData)
```

| Takes | Type | |
| --- | --- | --- |
| `BenefitData` | [BenefitData](structs.md#benefitdata) | what a finished game gives, a `BenefitData` |

**Called by** 2 functions of the game's Blueprints, in `BP_TitleCtrl`, `LV_Title`.

*Read in its code. From the game's own Blueprints that use it.*
