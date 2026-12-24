# Lists and maps

Unreal has functions for lists because a Blueprint has no other way. They take values of any type, which a call from a script cannot give, so Infinifusion refuses them with a word about it. A script gets a list as a Lua table and does the same itself. Lua counts from 1, Unreal from 0.

```lua
local party = {}
infinifusion.tick.on(function()
    if #party > 0 then return end
    for place, unit in ipairs(unreal.gameplay_statics.GetAllActorsOfClass("/Script/Engine.Pawn")) do
        if place <= 3 then table.insert(party, unit) end
    end
end)
```

## KismetArrayLibrary

Lists. [All its 23 functions](all/Engine.md#kismetarraylibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetArrayLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Array_Length(TargetArray: list of integer) -> integer` | `#list`. | 3370 |
| `Array_Get(TargetArray: list of integer, Index: integer) -> Item: integer` | `list[i]`. | 3559 |
| `Array_Set(TargetArray: list of integer, Index: integer, Item: integer, bSizeToFit: boolean)` | `list[i] = value`. | 175 |
| `Array_Add(TargetArray: list of integer, NewItem: integer) -> integer` | `table.insert(list, value)`. | 1226 |
| `Array_AddUnique(TargetArray: list of integer, NewItem: integer) -> integer` | The same, if it is not in it yet. | 72 |
| `Array_Append(TargetArray: list of integer, SourceArray: list of integer)` | `table.move(other, 1, #other, #list + 1, list)`. | 59 |
| `Array_Insert(TargetArray: list of integer, NewItem: integer, Index: integer)` | `table.insert(list, i, value)`. | 14 |
| `Array_Remove(TargetArray: list of integer, IndexToRemove: integer)` | `table.remove(list, i)`. | 60 |
| `Array_RemoveItem(TargetArray: list of integer, Item: integer) -> boolean` | Go through it and remove what is the same. | 83 |
| `Array_Clear(TargetArray: list of integer)` | `list = {}`. | 898 |
| `Array_Resize(TargetArray: list of integer, Size: integer)` | A Lua table has no fixed size. | 50 |
| `Array_LastIndex(TargetArray: list of integer) -> integer` | `#list`; in Unreal one less. | 147 |
| `Array_IsValidIndex(TargetArray: list of integer, IndexToTest: integer) -> boolean` | `list[i] ~= nil`. | 98 |
| `Array_Contains(TargetArray: list of integer, ItemToFind: integer) -> boolean`<br>`Array_Find(TargetArray: list of integer, ItemToFind: integer) -> integer` | `for i, v in ipairs(list) do if v == value then … end end`. | 159 |
| `Array_Identical(ArrayA: list of integer, ArrayB: list of integer) -> boolean` | Compare them one by one. | 2 |
| `Array_Swap(TargetArray: list of integer, FirstIndex: integer, SecondIndex: integer)` | `list[a], list[b] = list[b], list[a]`. | 2 |
| `Array_Random(TargetArray: list of integer) -> OutItem: integer, OutIndex: integer` | `list[math.random(#list)]`. | 5 |
| `Array_Shuffle(TargetArray: list of integer)` | `for i = #list, 2, -1 do local j = math.random(i) list[i], list[j] = list[j], list[i] end`. | 9 |
| `SetArrayPropertyByName(Object: Object, PropertyName: name, Value: list of integer)` | Sets a list of an object: [`unreal.object`](../../REFERENCE.md#unrealobject). | 26 |

## BlueprintMapLibrary

Maps. [All its 9 functions](all/Engine.md#blueprintmaplibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintMapLibrary?application_version=4.27).

A map comes to a script as a list of pairs, `{ { key, value }, … }`, and goes back the same way. A Lua table of it is easier to use:

```lua
local function map_of(pairs_of_it)
    local map = {}
    for _, pair in ipairs(pairs_of_it) do map[pair[1]] = pair[2] end
    return map
end
```

| Function | What it does | Used |
| --- | --- | ---: |
| `Map_Find(TargetMap: map of integer to integer, Key: integer) -> boolean, Value: integer` | `map_of(list)[key]`. | 193 |
| `Map_Contains(TargetMap: map of integer to integer, Key: integer) -> boolean` | `map_of(list)[key] ~= nil`. | 4 |
| `Map_Add(TargetMap: map of integer to integer, Key: integer, Value: integer)` | `table.insert(list, { key, value })`, when the key is not in it yet. | 53 |
| `Map_Remove(TargetMap: map of integer to integer, Key: integer) -> boolean` | Go through the list and `table.remove` the pair with this key. | 20 |
| `Map_Keys(TargetMap: map of integer to integer) -> Keys: list of integer`<br>`Map_Values(TargetMap: map of integer to integer) -> Values: list of integer` | `for _, pair in ipairs(list) do … pair[1], pair[2] … end`. | 52 |
| `Map_Length(TargetMap: map of integer to integer) -> integer` | `#list`. | 7 |
| `Map_Clear(TargetMap: map of integer to integer)` | `list = {}`. | 19 |
| `SetMapPropertyByName(Object: Object, PropertyName: name, Value: map of integer to integer)` | Sets a map of an object: [`unreal.object`](../../REFERENCE.md#unrealobject). | 1 |
