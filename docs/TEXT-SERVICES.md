# smtvv.script_message

Most in-game text (names, profiles, dialogue lines) lives in the game's
`ScriptMessageAsset` assets. Each holds a `Messages` array; each entry is named by
its label (an FName) and holds fields such as its text pages.
`smtvv.script_message` changes, adds, copies or removes entries by label. It works
like [unreal.data_table](DATATABLE-SERVICES.md): a definition is registered at
once and applied each time the game loads the asset. The same service runs on
Windows and Switch. Its fields are listed in the
[reference](REFERENCE.md#smtvvscript_message).

## The example in each form

A character's name:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
      "label": "CHR_NAME_225_NEKOSHOGUN",
      "set": { "MessageTextPages": [ "Mugen" ] } } ] }
```

```lua
smtvv.script_message { asset = "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName",
                       label = "CHR_NAME_225_NEKOSHOGUN",
                       set = { MessageTextPages = { "Mugen" } } }
```

```cpp
mod.define("smtvv.script_message",
    sdk::object({{"asset", "/Game/Blueprints/Gamedata/BinTable/Common/CharacterName"},
                 {"label", "CHR_NAME_225_NEKOSHOGUN"},
                 {"set", sdk::object({{"MessageTextPages", sdk::list({"Mugen"})}})}}));
```

Text that differs by language, and a copy of an entry under a new label:

```json
{ "smtvv.script_message": [
    { "asset": "/Game/MyMod/Messages/MyMessages", "label": "ITEM_NAME_001",
      "set": { "MessageTextPages": [
        { "$type": "text", "value": { "en": "Better Potion", "ja": "上等な薬" } } ] } },
    { "asset": "/Game/MyMod/Messages/MyMessages", "label": "ITEM_NAME_900", "from": "ITEM_NAME_001",
      "set": { "MessageTextPages": [ { "$type": "text", "value": "New Potion" } ] } } ] }
```

## Rules

- `set`, `expect`, `from` and `remove` work as in
  [unreal.data_table](DATATABLE-SERVICES.md#the-example-in-each-form).
- Labels name entries, not the numeric `MessageID`. Some of the game's code finds a line
  by that number, event scripts among it, so a new entry gets one of its own, made from
  its label (1,000,000,000 and up; the same each time). Give `MessageID` in `set` for
  another. A number an entry of the asset has already is refused.
- If `set` holds `MessageLabel`, it must equal the label being defined.
- If the original asset has two entries with the same label, the asset cannot be
  published and is rejected.
- Each field is a whole value. `MessageTextPages` is one owned array, one `text`
  value per page; a mod replaces all of an entry's pages at once. Text may be
  longer than the original.
- `"$type": "text"` gives text with no translation key; `localized_text` keeps a
  namespace, key and source string. A text value can give one string per
  language ([Text and languages](REFERENCE.md#text-and-languages)).
- Name the original asset, never `/Game/L10N/<language>/...`; the game loads the
  localized copy itself.

## Publication and results

When the game loads an asset with definitions:

- An entry whose field or value the entry struct does not take, or whose `expect`
  fails, is refused alone and logged; the other entries go on.
- If no entries are added or removed, only the touched entries are copied and
  replaced in place.
- If entries are added or removed, Infinifusion builds a new engine-owned array,
  publishes it, reads it back and then frees the old one.
- All values are imported and checked before anything is written.

The outcome is reported by `table_state(asset, &state)` (native) with the same
`IF_TableState` fields as data tables (`updated_rows`, `added_rows` and
`removed_rows` count entries). A failure after writing started reports
`IF_TABLE_OUTCOME_UNKNOWN`, and that asset object is not touched again.

## Limits

- Messages already loaded, and text the game already copied elsewhere, are not
  rebuilt on reload. Load the asset again or restart.
- Withdrawing a definition removes it from later loads only.
- Adding a label does not add dialogue: no event, flow or speaker uses a new
  entry unless game data already refers to it.
- Publication is not an atomic game transaction.
