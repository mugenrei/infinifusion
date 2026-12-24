# Text

Unreal has three kinds of text: a *string* is any text, a *name* is a short word from the engine's list that has no case (`Head` and `head` are one), and a *text* is what the player reads, which can have a translation. A script writes and gets all three as plain text and calls no function to change one into another. Lua's own `string` library does most of what is here.

```lua
-- What the party owns, written as the player's language writes it, when F7 is pressed.
infinifusion.tick.on(function()
    local player = unreal.gameplay_statics.GetPlayerController(0)
    if player and unreal.object.call(player, "WasInputKeyJustPressed", "F7") then
        infinifusion.log(unreal.text.Conv_IntToText(smtvv.party_data.GetPartyMakka(), false, true, 1, 324)) -- 1,234,567
    end
end)
```

## KismetTextLibrary

Texts for the player, `unreal.text`. [All its 45 functions](all/Engine.md#kismettextlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetTextLibrary?application_version=4.27).

| Function | What it does | Used |
| --- | --- | ---: |
| `Conv_IntToText(Value: integer, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer) -> text`<br>`Conv_Int64ToText(Value: integer, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer) -> text` | A whole number as the player's language writes it. `bAlwaysSign` adds a +, `bUseGrouping` the marks between thousands, `MinimumIntegralDigits` fills up with zeros in front. | 57 |
| `Conv_FloatToText(Value: number, RoundingMode: ERoundingMode, bAlwaysSign: boolean, bUseGrouping: boolean, MinimumIntegralDigits: integer, MaximumIntegralDigits: integer, MinimumFractionalDigits: integer, MaximumFractionalDigits: integer) -> text` | The same for a number with a point. The last two inputs are how many digits stand behind it, at least and at most. | 9 |
| `Conv_ByteToText(Value: integer) -> text` | A number from 0 to 255 as text. | 1 |
| `Conv_StringToText(inString: string) -> text`<br>`Conv_NameToText(InName: name) -> text`<br>`Conv_TextToString(InText: text) -> string` | From one kind of text into another. A script has only one. | 309 |
| `TextIsEmpty(InText: text) -> boolean` | `text == ""`. | 3 |
| `EqualEqual_TextText(A: text, B: text) -> boolean`<br>`NotEqual_TextText(A: text, B: text) -> boolean` | Whether two texts read the same, or not. | 5 |

Values: [`ERoundingMode`](values.md#eroundingmode).

## KismetStringLibrary

Any text, `unreal.string`. [All its 66 functions](all/Engine.md#kismetstringlibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UKismetStringLibrary?application_version=4.27).

### Parts of a text
Unreal counts letters from 0, Lua from 1.

| Function | What it does | Used |
| --- | --- | ---: |
| `Len(S: string) -> integer` | How many letters it has. Lua's `#text` counts bytes, and a Japanese letter has three of them; `utf8.len(text)` counts letters. | 22 |
| `Left(SourceString: string, Count: integer) -> string`<br>`Right(SourceString: string, Count: integer) -> string` | So many letters from the start, or from the end. | 29 |
| `LeftChop(SourceString: string, Count: integer) -> string`<br>`RightChop(SourceString: string, Count: integer) -> string` | Without so many at the end, or without so many at the start. | 9 |
| `Mid(SourceString: string, Start: integer, Count: integer) -> string` | `Count` letters from the place `Start`. | 2 |
| `Split(SourceString: string, InStr: string, SearchCase: ESearchCase, SearchDir: ESearchDir) -> boolean, LeftS: string, RightS: string` | Whether `InStr` is in the text, what stands before it and what behind it. `SearchCase` is `"IgnoreCase"` or `"CaseSensitive"`, `SearchDir` `"FromStart"` or `"FromEnd"`. | 53 |
| `ParseIntoArray(SourceString: string, Delimiter: string, CullEmptyStrings: boolean) -> list of string` | The parts between a mark, as a list. `CullEmptyStrings` leaves out empty ones. | 1 |
| `GetCharacterArrayFromString(SourceString: string) -> list of string` | Its letters, as a list. | 7 |
| `LeftPad(SourceString: string, ChCount: integer) -> string` | Fills it with spaces in front up to a length. | 3 |
| `Concat_StrStr(A: string, B: string) -> string` | `a .. b`. | 943 |

### Looking into a text

| Function | What it does | Used |
| --- | --- | ---: |
| `Contains(SearchIn: string, Substring: string, bUseCase: boolean, bSearchFromEnd: boolean) -> boolean` | Whether one text is in the other. | 13 |
| `FindSubstring(SearchIn: string, Substring: string, bUseCase: boolean, bSearchFromEnd: boolean, StartPosition: integer) -> integer` | Where it starts, counted from 0; -1 when it is not there. `StartPosition` -1 looks at all of it. | 13 |
| `StartsWith(SourceString: string, InPrefix: string, SearchCase: ESearchCase) -> boolean`<br>`EndsWith(SourceString: string, InSuffix: string, SearchCase: ESearchCase) -> boolean` | Whether it begins or ends with another. | 3 |
| `MatchesWildcard(SourceString: string, Wildcard: string, SearchCase: ESearchCase) -> boolean` | Whether it fits a pattern in which `*` stands for anything and `?` for one letter. | 7 |
| `Replace(SourceString: string, From: string, To: string, SearchCase: ESearchCase) -> string` | Puts one text in the place of another, everywhere. | 6 |
| `IsEmpty(inString: string) -> boolean` | `text == ""`. | 1 |
| `IsNumeric(SourceString: string) -> boolean` | Whether it is a number. | 1 |
| `EqualEqual_StrStr(A: string, B: string) -> boolean`<br>`NotEqual_StrStr(A: string, B: string) -> boolean` | `a == b` and `a ~= b`. | 79 |
| `EqualEqual_StriStri(A: string, B: string) -> boolean`<br>`NotEqual_StriStri(A: string, B: string) -> boolean` | The same, with capital and small letters alike. | 11 |

### Values as text
In a script `tostring(value)` does it, and `infinifusion.log` writes tables too.

| Function | What it does | Used |
| --- | --- | ---: |
| `Conv_IntToString(inInt: integer) -> string`<br>`Conv_ByteToString(InByte: integer) -> string`<br>`Conv_FloatToString(InFloat: number) -> string`<br>`Conv_BoolToString(InBool: boolean) -> string`<br>`Conv_NameToString(InName: name) -> string` | A value as text. | 785 |
| `Conv_VectorToString(InVec: Vector) -> string`<br>`Conv_Vector2dToString(InVec: Vector2D) -> string`<br>`Conv_RotatorToString(InRot: Rotator) -> string`<br>`Conv_TransformToString(InTrans: Transform) -> string` | The same for more than one number: `X=1.000 Y=2.000 Z=3.000`. | 44 |
| `Conv_ObjectToString(InObj: Object) -> string` | An object's name, without its path. | 2 |
| `Conv_StringToInt(inString: string) -> integer`<br>`Conv_StringToFloat(inString: string) -> number`<br>`Conv_StringToName(inString: string) -> name` | The other way. What is no number gives 0. | 240 |

Values: [`ESearchCase`](values.md#esearchcase), [`ESearchDir`](values.md#esearchdir), [`Rotator`](values.md#rotator), [`Transform`](values.md#transform), [`Vector`](values.md#vector), [`Vector2D`](values.md#vector2d).

## KismetInternationalizationLibrary

Languages, `unreal.internationalization`. [All its 15 functions](all/Engine.md#kismetinternationalizationlibrary).

| Function | What it does | Used |
| --- | --- | ---: |
| `GetCurrentLanguage() -> string`<br>`GetCurrentCulture() -> string` | The language of the texts, such as `en`, `ja` or `zh-Hans`. | 5 |
| `SetCurrentAssetGroupCulture(AssetGroup: name, Culture: string, SaveToConfig: boolean) -> boolean` | Gives a group of assets a language of its own; the game has the groups `Voice` and `Movie`, in `ja` or `en`. `SaveToConfig` keeps it for the next start. | 7 |

## BlueprintPathsLibrary

File names, `unreal.paths`. [All its 82 functions](all/Engine.md#blueprintpathslibrary). [Unreal's page](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Kismet/UBlueprintPathsLibrary?application_version=4.27).

They only cut names apart. No file is opened, and a script cannot read one.

| Function | What it does | Used |
| --- | --- | ---: |
| `Split(InPath: string) -> PathPart: string, FilenamePart: string, ExtensionPart: string` | Folder, name and ending of a path. | 6 |
| `GetBaseFilename(InPath: string, bRemovePath: boolean) -> string` | The name without its ending. `bRemovePath` false keeps the folder. | 2 |
