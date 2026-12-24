---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetTextLibrary`
---@class unreal.text
---@field AsCurrency_Float GameFunction
---@field AsCurrency_Integer GameFunction
---@field AsCurrencyBase GameFunction
---@field AsDate_DateTime GameFunction
---@field AsDateTime_DateTime GameFunction
---@field AsPercent_Float GameFunction
---@field AsTime_DateTime GameFunction
---@field AsTimespan_Timespan GameFunction
---@field AsTimeZoneDate_DateTime GameFunction
---@field AsTimeZoneDateTime_DateTime GameFunction
---@field AsTimeZoneTime_DateTime GameFunction
---@field Conv_BoolToText GameFunction
---@field Conv_ByteToText GameFunction
---@field Conv_ColorToText GameFunction
---@field Conv_FloatToText GameFunction
---@field Conv_Int64ToText GameFunction
---@field Conv_IntToText GameFunction
---@field Conv_NameToText GameFunction
---@field Conv_ObjectToText GameFunction
---@field Conv_RotatorToText GameFunction
---@field Conv_StringToText GameFunction
---@field Conv_TextToString GameFunction
---@field Conv_TransformToText GameFunction
---@field Conv_Vector2dToText GameFunction
---@field Conv_VectorToText GameFunction
---@field EqualEqual_IgnoreCase_TextText GameFunction
---@field EqualEqual_TextText GameFunction
---@field FindTextInLocalizationTable GameFunction
---@field Format GameFunction
---@field GetEmptyText GameFunction
---@field IsPolyglotDataValid GameFunction
---@field NotEqual_IgnoreCase_TextText GameFunction
---@field NotEqual_TextText GameFunction
---@field PolyglotDataToText GameFunction
---@field StringTableIdAndKeyFromText GameFunction
---@field TextFromStringTable GameFunction
---@field TextIsCultureInvariant GameFunction
---@field TextIsEmpty GameFunction
---@field TextIsFromStringTable GameFunction
---@field TextIsTransient GameFunction
---@field TextToLower GameFunction
---@field TextToUpper GameFunction
---@field TextTrimPreceding GameFunction
---@field TextTrimPrecedingAndTrailing GameFunction
---@field TextTrimTrailing GameFunction
unreal.text = {}

---@param Value number
---@param RoundingMode ERoundingMode
---@param bAlwaysSign boolean
---@param bUseGrouping boolean
---@param MinimumIntegralDigits integer
---@param MaximumIntegralDigits integer
---@param MinimumFractionalDigits integer
---@param MaximumFractionalDigits integer
---@param CurrencyCode string
---@return string
function unreal.text.AsCurrency_Float(Value, RoundingMode, bAlwaysSign, bUseGrouping, MinimumIntegralDigits, MaximumIntegralDigits, MinimumFractionalDigits, MaximumFractionalDigits, CurrencyCode) end

---@param Value integer
---@param RoundingMode ERoundingMode
---@param bAlwaysSign boolean
---@param bUseGrouping boolean
---@param MinimumIntegralDigits integer
---@param MaximumIntegralDigits integer
---@param MinimumFractionalDigits integer
---@param MaximumFractionalDigits integer
---@param CurrencyCode string
---@return string
function unreal.text.AsCurrency_Integer(Value, RoundingMode, bAlwaysSign, bUseGrouping, MinimumIntegralDigits, MaximumIntegralDigits, MinimumFractionalDigits, MaximumFractionalDigits, CurrencyCode) end

---@param BaseValue integer
---@param CurrencyCode string
---@return string
function unreal.text.AsCurrencyBase(BaseValue, CurrencyCode) end

---@param InDateTime table
---@return string
function unreal.text.AsDate_DateTime(InDateTime) end

---@param In table
---@return string
function unreal.text.AsDateTime_DateTime(In) end

---@param Value number
---@param RoundingMode ERoundingMode
---@param bAlwaysSign boolean
---@param bUseGrouping boolean
---@param MinimumIntegralDigits integer
---@param MaximumIntegralDigits integer
---@param MinimumFractionalDigits integer
---@param MaximumFractionalDigits integer
---@return string
function unreal.text.AsPercent_Float(Value, RoundingMode, bAlwaysSign, bUseGrouping, MinimumIntegralDigits, MaximumIntegralDigits, MinimumFractionalDigits, MaximumFractionalDigits) end

---@param In table
---@return string
function unreal.text.AsTime_DateTime(In) end

---@param InTimespan table
---@return string
function unreal.text.AsTimespan_Timespan(InTimespan) end

---@param InDateTime table
---@param InTimeZone string
---@return string
function unreal.text.AsTimeZoneDate_DateTime(InDateTime, InTimeZone) end

---@param InDateTime table
---@param InTimeZone string
---@return string
function unreal.text.AsTimeZoneDateTime_DateTime(InDateTime, InTimeZone) end

---@param InDateTime table
---@param InTimeZone string
---@return string
function unreal.text.AsTimeZoneTime_DateTime(InDateTime, InTimeZone) end

---@param InBool boolean
---@return string
function unreal.text.Conv_BoolToText(InBool) end

---A number from 0 to 255 as text.
---@param Value integer
---@return string
function unreal.text.Conv_ByteToText(Value) end

---@param InColor table
---@return string
function unreal.text.Conv_ColorToText(InColor) end

---The same for a number with a point. The last two inputs are how many digits stand behind it, at least and at most.
---@param Value number
---@param RoundingMode ERoundingMode
---@param bAlwaysSign boolean
---@param bUseGrouping boolean
---@param MinimumIntegralDigits integer
---@param MaximumIntegralDigits integer
---@param MinimumFractionalDigits integer
---@param MaximumFractionalDigits integer
---@return string
function unreal.text.Conv_FloatToText(Value, RoundingMode, bAlwaysSign, bUseGrouping, MinimumIntegralDigits, MaximumIntegralDigits, MinimumFractionalDigits, MaximumFractionalDigits) end

---A whole number as the player's language writes it. `bAlwaysSign` adds a +, `bUseGrouping` the marks between thousands, `MinimumIntegralDigits` fills up with zeros in front.
---@param Value integer
---@param bAlwaysSign boolean
---@param bUseGrouping boolean
---@param MinimumIntegralDigits integer
---@param MaximumIntegralDigits integer
---@return string
function unreal.text.Conv_Int64ToText(Value, bAlwaysSign, bUseGrouping, MinimumIntegralDigits, MaximumIntegralDigits) end

---A whole number as the player's language writes it. `bAlwaysSign` adds a +, `bUseGrouping` the marks between thousands, `MinimumIntegralDigits` fills up with zeros in front.
---@param Value integer
---@param bAlwaysSign boolean
---@param bUseGrouping boolean
---@param MinimumIntegralDigits integer
---@param MaximumIntegralDigits integer
---@return string
function unreal.text.Conv_IntToText(Value, bAlwaysSign, bUseGrouping, MinimumIntegralDigits, MaximumIntegralDigits) end

---From one kind of text into another. A script has only one.
---@param InName string
---@return string
function unreal.text.Conv_NameToText(InName) end

---@param InObj string
---@return string
function unreal.text.Conv_ObjectToText(InObj) end

---@param InRot table
---@return string
function unreal.text.Conv_RotatorToText(InRot) end

---From one kind of text into another. A script has only one.
---@param inString string
---@return string
function unreal.text.Conv_StringToText(inString) end

---From one kind of text into another. A script has only one.
---@param InText string
---@return string
function unreal.text.Conv_TextToString(InText) end

---@param InTrans table
---@return string
function unreal.text.Conv_TransformToText(InTrans) end

---@param InVec table
---@return string
function unreal.text.Conv_Vector2dToText(InVec) end

---@param InVec table
---@return string
function unreal.text.Conv_VectorToText(InVec) end

---@param A string
---@param B string
---@return boolean
function unreal.text.EqualEqual_IgnoreCase_TextText(A, B) end

---Whether two texts read the same, or not.
---@param A string
---@param B string
---@return boolean
function unreal.text.EqualEqual_TextText(A, B) end

---@param Namespace string
---@param Key string
---@return boolean
---@return string OutText
function unreal.text.FindTextInLocalizationTable(Namespace, Key) end

---@param InPattern string
---@param InArgs table[]
---@return string
function unreal.text.Format(InPattern, InArgs) end

---@return string
function unreal.text.GetEmptyText() end

---@param PolyglotData table
---@return boolean IsValid
---@return string ErrorMessage
function unreal.text.IsPolyglotDataValid(PolyglotData) end

---@param A string
---@param B string
---@return boolean
function unreal.text.NotEqual_IgnoreCase_TextText(A, B) end

---Whether two texts read the same, or not.
---@param A string
---@param B string
---@return boolean
function unreal.text.NotEqual_TextText(A, B) end

---@param PolyglotData table
---@return string
function unreal.text.PolyglotDataToText(PolyglotData) end

---@param Text string
---@return boolean
---@return string OutTableId
---@return string OutKey
function unreal.text.StringTableIdAndKeyFromText(Text) end

---@param tableID string
---@param Key string
---@return string
function unreal.text.TextFromStringTable(tableID, Key) end

---@param InText string
---@return boolean
function unreal.text.TextIsCultureInvariant(InText) end

---`text == ""`.
---@param InText string
---@return boolean
function unreal.text.TextIsEmpty(InText) end

---@param Text string
---@return boolean
function unreal.text.TextIsFromStringTable(Text) end

---@param InText string
---@return boolean
function unreal.text.TextIsTransient(InText) end

---@param InText string
---@return string
function unreal.text.TextToLower(InText) end

---@param InText string
---@return string
function unreal.text.TextToUpper(InText) end

---@param InText string
---@return string
function unreal.text.TextTrimPreceding(InText) end

---@param InText string
---@return string
function unreal.text.TextTrimPrecedingAndTrailing(InText) end

---@param InText string
---@return string
function unreal.text.TextTrimTrailing(InText) end
