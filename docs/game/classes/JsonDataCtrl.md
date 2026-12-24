# A JSON text

`/Script/Project.JsonDataCtrl`, a kind of `Object`.

Builds and reads JSON. The makers traced what a player does with it; the sending does nothing in the retail game, the rest works.

```lua
local call = unreal.object.call

infinifusion.tick.on(function()
    local json = unreal.class("/Script/Project.JsonDataCtrl").Create()
    call(json, "FromString", '{ "demon": "Mermaid", "skills": ["Bufula", "Dia"] }')
    infinifusion.log(call(json, "GetString", "demon"), call(json, "GetStringArray", "skills"))
end)
```

| Function | What it does |
| --- | --- |
| [`Create`](#create) | Makes an empty one. |
| [`FromString`](#fromstring) | Reads a text. |
| [`GetObject`](#getobject) | Gives the object of a key. |
| [`GetObjectArray`](#getobjectarray) | Gives the objects of a key. |
| [`GetObjectKeys`](#getobjectkeys) | Lists its keys. |
| [`GetRequest`](#getrequest) | Gives an empty one; the makers read a file with it. |
| [`GetString`](#getstring) | Gives the text of a key. |
| [`GetStringArray`](#getstringarray) | Gives the texts of a key. |
| [`IsJsonEditor`](#isjsoneditor) | Always false in the retail game. |
| [`PostRequest`](#postrequest) | Does nothing in the retail game. |
| [`PrePostRequest`](#prepostrequest) | Does nothing in the retail game. |
| [`SetObject`](#setobject) | Sets an object. |
| [`SetObjectArray`](#setobjectarray) | Sets a list of objects. |
| [`SetString`](#setstring) | Sets a text. |
| [`SetStringArray`](#setstringarray) | Sets a list of texts. |

### Create

Makes an empty one.

```lua
Create() -> JsonDataCtrl
```

**Gives** JsonDataCtrl

**Called by** 9 functions of the game's Blueprints, in `BPL_PlayerTrace`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### FromString

Reads a text.

```lua
FromString(dataString: string)
```

| Takes | Type | |
| --- | --- | --- |
| `dataString` | string | the JSON |

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetObject

Gives the object of a key.

```lua
GetObject(Key: string) -> JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |

**Gives** JsonDataCtrl

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetObjectArray

Gives the objects of a key.

```lua
GetObjectArray(Key: string) -> list of JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |

**Gives** list of JsonDataCtrl

**Called by** no Blueprint of the game.

*Read in its code.*

### GetObjectKeys

Lists its keys.

```lua
GetObjectKeys() -> list of string
```

**Gives** list of string

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetRequest

Gives an empty one; the makers read a file with it.

```lua
GetRequest(Filename: string) -> JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | string | not used |

**Gives** JsonDataCtrl

**Called by** no Blueprint of the game.

*Read in its code.*

### GetString

Gives the text of a key.

```lua
GetString(Key: string) -> string
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |

**Gives** string

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### GetStringArray

Gives the texts of a key.

```lua
GetStringArray(Key: string) -> list of string
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |

**Gives** list of string

**Called by** no Blueprint of the game.

*Read in its code. Seen in the running game.*

### IsJsonEditor

Always false in the retail game.

```lua
IsJsonEditor() -> boolean
```

**Gives** boolean

**Called by** 9 functions of the game's Blueprints, in `BPL_PlayerTrace`.

*Read in its code. From the game's own Blueprints that use it.*

### PostRequest

Does nothing in the retail game.

```lua
PostRequest(Filename: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | string | not used |

**Called by** no Blueprint of the game.

*Read in its code.*

### PrePostRequest

Does nothing in the retail game.

```lua
PrePostRequest(Filename: string)
```

| Takes | Type | |
| --- | --- | --- |
| `Filename` | string | not used |

**Called by** 9 functions of the game's Blueprints, in `BPL_PlayerTrace`.

*Read in its code. From the game's own Blueprints that use it.*

### SetObject

Sets an object.

```lua
SetObject(Key: string, objectData: JsonDataCtrl) -> JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |
| `objectData` | JsonDataCtrl | the object |

**Gives** the same object

**Called by** no Blueprint of the game.

*Read in its code.*

### SetObjectArray

Sets a list of objects.

```lua
SetObjectArray(Key: string, arrayData: list of JsonDataCtrl) -> JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |
| `arrayData` | list of JsonDataCtrl | the list |

**Gives** the same object

**Called by** 9 functions of the game's Blueprints, in `BPL_PlayerTrace`.

*Read in its code. From the game's own Blueprints that use it.*

### SetString

Sets a text.

```lua
SetString(Key: string, Value: string) -> JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |
| `Value` | string | the text |

**Gives** the same object

**Called by** 9 functions of the game's Blueprints, in `BPL_PlayerTrace`.

*Read in its code. From the game's own Blueprints that use it. Seen in the running game.*

### SetStringArray

Sets a list of texts.

```lua
SetStringArray(Key: string, arrayData: list of string) -> JsonDataCtrl
```

| Takes | Type | |
| --- | --- | --- |
| `Key` | string | the key |
| `arrayData` | list of string | the list |

**Gives** the same object

**Called by** 1 function of the game's Blueprints, in `BPL_PlayerTrace`.

*Read in its code. From the game's own Blueprints that use it.*

## What it holds

`unreal.object.get(object, "m_Name")` reads one; [`unreal.object`](../../REFERENCE.md#unrealobject) sets it.

| Name | Type | | Blueprints that use it |
| --- | --- | --- | --- |
| `Content` | string | the text that came |  |
| `OnGetResult` | function | called when it came, or did not |  |
| `OnFailed` | function | called when it came, or did not |  |
