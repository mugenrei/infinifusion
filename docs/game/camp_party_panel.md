# Signs for resistances

`smtvv.camp_party_panel`, the game's `BPL_CampPartyPanel`.

| Function | What it does |
| --- | --- |
| [`CampPartyPanel_CheckResistanceType`](#camppartypanel_checkresistancetype) | Turns a resistance in percent into the sign the menus show: 0 blocks, 999 repels, 1,000 drains, 100 is normal, below resists, above is weak. |
| [`CampPartyPanel_GetAttribute_Type_Max`](#camppartypanel_getattribute_type_max) | Always gives 28 in the retail game. |
| [`CampPartyPanel_GetStockPanelNum`](#camppartypanel_getstockpanelnum) | Always gives 30 in the retail game. |

### CampPartyPanel_CheckResistanceType

Turns a resistance in percent into the sign the menus show: 0 blocks, 999 repels, 1,000 drains, 100 is normal, below resists, above is weak.

```lua
smtvv.camp_party_panel.CampPartyPanel_CheckResistanceType(Param: integer) -> E_DEFENCE_RESISTANCE
```

| Takes | Type | |
| --- | --- | --- |
| `Param` | integer | the resistance in percent |

**Gives** [E_DEFENCE_RESISTANCE](enums.md#e_defence_resistance)

In the game: `CampPartyPanel_CheckResistanceType(1)` gave `"E_DEFENCE_RESISTANCE_RESIST"` on the map and in a battle

**Called by** 6 functions of the game's Blueprints, among them `WB_CharaStatus`, `WB_BtlTargetDevil_Aishou`, `WB_BtlTargetDevil_AishouNotice`, `WB_ShopUtsusemiInfo_BadStatus`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### CampPartyPanel_GetAttribute_Type_Max

Always gives 28 in the retail game.

```lua
smtvv.camp_party_panel.CampPartyPanel_GetAttribute_Type_Max() -> integer
```

**Gives** integer

In the game: `CampPartyPanel_GetAttribute_Type_Max()` gave `28` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*

### CampPartyPanel_GetStockPanelNum

Always gives 30 in the retail game.

```lua
smtvv.camp_party_panel.CampPartyPanel_GetStockPanelNum() -> integer
```

**Gives** integer

In the game: `CampPartyPanel_GetStockPanelNum()` gave `30` on the map and in a battle

**Called by** no Blueprint of the game.

*Read in its code.*
