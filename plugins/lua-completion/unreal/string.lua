---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetStringLibrary`
---@class unreal.string
---@field BuildString_Bool GameFunction
---@field BuildString_Color GameFunction
---@field BuildString_Float GameFunction
---@field BuildString_Int GameFunction
---@field BuildString_IntVector GameFunction
---@field BuildString_Name GameFunction
---@field BuildString_Object GameFunction
---@field BuildString_Rotator GameFunction
---@field BuildString_Vector GameFunction
---@field BuildString_Vector2d GameFunction
---@field Concat_StrStr GameFunction
---@field Contains GameFunction
---@field Conv_BoolToString GameFunction
---@field Conv_ByteToString GameFunction
---@field Conv_ColorToString GameFunction
---@field Conv_FloatToString GameFunction
---@field Conv_IntPointToString GameFunction
---@field Conv_IntToString GameFunction
---@field Conv_IntVectorToString GameFunction
---@field Conv_MatrixToString GameFunction
---@field Conv_NameToString GameFunction
---@field Conv_ObjectToString GameFunction
---@field Conv_RotatorToString GameFunction
---@field Conv_StringToColor GameFunction
---@field Conv_StringToFloat GameFunction
---@field Conv_StringToInt GameFunction
---@field Conv_StringToName GameFunction
---@field Conv_StringToRotator GameFunction
---@field Conv_StringToVector GameFunction
---@field Conv_StringToVector2D GameFunction
---@field Conv_TransformToString GameFunction
---@field Conv_Vector2dToString GameFunction
---@field Conv_VectorToString GameFunction
---@field CullArray GameFunction
---@field EndsWith GameFunction
---@field EqualEqual_StriStri GameFunction
---@field EqualEqual_StrStr GameFunction
---@field FindSubstring GameFunction
---@field GetCharacterArrayFromString GameFunction
---@field GetCharacterAsNumber GameFunction
---@field GetSubstring GameFunction
---@field IsEmpty GameFunction
---@field IsNumeric GameFunction
---@field JoinStringArray GameFunction
---@field Left GameFunction
---@field LeftChop GameFunction
---@field LeftPad GameFunction
---@field Len GameFunction
---@field MatchesWildcard GameFunction
---@field Mid GameFunction
---@field NotEqual_StriStri GameFunction
---@field NotEqual_StrStr GameFunction
---@field ParseIntoArray GameFunction
---@field Replace GameFunction
---@field ReplaceInline GameFunction
---@field reverse GameFunction
---@field Right GameFunction
---@field RightChop GameFunction
---@field RightPad GameFunction
---@field Split GameFunction
---@field StartsWith GameFunction
---@field TimeSecondsToString GameFunction
---@field ToLower GameFunction
---@field ToUpper GameFunction
---@field Trim GameFunction
---@field TrimTrailing GameFunction
unreal.string = {}

---@param AppendTo string
---@param Prefix string
---@param InBool boolean
---@param Suffix string
---@return string
function unreal.string.BuildString_Bool(AppendTo, Prefix, InBool, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InColor table
---@param Suffix string
---@return string
function unreal.string.BuildString_Color(AppendTo, Prefix, InColor, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InFloat number
---@param Suffix string
---@return string
function unreal.string.BuildString_Float(AppendTo, Prefix, InFloat, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param inInt integer
---@param Suffix string
---@return string
function unreal.string.BuildString_Int(AppendTo, Prefix, inInt, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InIntVector table
---@param Suffix string
---@return string
function unreal.string.BuildString_IntVector(AppendTo, Prefix, InIntVector, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InName string
---@param Suffix string
---@return string
function unreal.string.BuildString_Name(AppendTo, Prefix, InName, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InObj string
---@param Suffix string
---@return string
function unreal.string.BuildString_Object(AppendTo, Prefix, InObj, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InRot table
---@param Suffix string
---@return string
function unreal.string.BuildString_Rotator(AppendTo, Prefix, InRot, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InVector table
---@param Suffix string
---@return string
function unreal.string.BuildString_Vector(AppendTo, Prefix, InVector, Suffix) end

---@param AppendTo string
---@param Prefix string
---@param InVector2D table
---@param Suffix string
---@return string
function unreal.string.BuildString_Vector2d(AppendTo, Prefix, InVector2D, Suffix) end

---`a .. b`.
---@param A string
---@param B string
---@return string
function unreal.string.Concat_StrStr(A, B) end

---Whether one text is in the other.
---@param SearchIn string
---@param Substring string
---@param bUseCase boolean
---@param bSearchFromEnd boolean
---@return boolean
function unreal.string.Contains(SearchIn, Substring, bUseCase, bSearchFromEnd) end

---A value as text.
---@param InBool boolean
---@return string
function unreal.string.Conv_BoolToString(InBool) end

---A value as text.
---@param InByte integer
---@return string
function unreal.string.Conv_ByteToString(InByte) end

---@param InColor table
---@return string
function unreal.string.Conv_ColorToString(InColor) end

---A value as text.
---@param InFloat number
---@return string
function unreal.string.Conv_FloatToString(InFloat) end

---@param InIntPoint table
---@return string
function unreal.string.Conv_IntPointToString(InIntPoint) end

---A value as text.
---@param inInt integer
---@return string
function unreal.string.Conv_IntToString(inInt) end

---@param InIntVec table
---@return string
function unreal.string.Conv_IntVectorToString(InIntVec) end

---@param InMatrix table
---@return string
function unreal.string.Conv_MatrixToString(InMatrix) end

---A value as text.
---@param InName string
---@return string
function unreal.string.Conv_NameToString(InName) end

---An object's name, without its path.
---@param InObj string
---@return string
function unreal.string.Conv_ObjectToString(InObj) end

---The same for more than one number: `X=1.000 Y=2.000 Z=3.000`.
---@param InRot table
---@return string
function unreal.string.Conv_RotatorToString(InRot) end

---@param inString string
---@return table OutConvertedColor
---@return boolean OutIsValid
function unreal.string.Conv_StringToColor(inString) end

---The other way. What is no number gives 0.
---@param inString string
---@return number
function unreal.string.Conv_StringToFloat(inString) end

---The other way. What is no number gives 0.
---@param inString string
---@return integer
function unreal.string.Conv_StringToInt(inString) end

---The other way. What is no number gives 0.
---@param inString string
---@return string
function unreal.string.Conv_StringToName(inString) end

---@param inString string
---@return table OutConvertedRotator
---@return boolean OutIsValid
function unreal.string.Conv_StringToRotator(inString) end

---@param inString string
---@return table OutConvertedVector
---@return boolean OutIsValid
function unreal.string.Conv_StringToVector(inString) end

---@param inString string
---@return table OutConvertedVector2D
---@return boolean OutIsValid
function unreal.string.Conv_StringToVector2D(inString) end

---The same for more than one number: `X=1.000 Y=2.000 Z=3.000`.
---@param InTrans table
---@return string
function unreal.string.Conv_TransformToString(InTrans) end

---The same for more than one number: `X=1.000 Y=2.000 Z=3.000`.
---@param InVec table
---@return string
function unreal.string.Conv_Vector2dToString(InVec) end

---The same for more than one number: `X=1.000 Y=2.000 Z=3.000`.
---@param InVec table
---@return string
function unreal.string.Conv_VectorToString(InVec) end

---@param SourceString string
---@return integer
---@return string[] inArray
function unreal.string.CullArray(SourceString) end

---Whether it begins or ends with another.
---@param SourceString string
---@param InSuffix string
---@param SearchCase ESearchCase
---@return boolean
function unreal.string.EndsWith(SourceString, InSuffix, SearchCase) end

---The same, with capital and small letters alike.
---@param A string
---@param B string
---@return boolean
function unreal.string.EqualEqual_StriStri(A, B) end

---`a == b` and `a ~= b`.
---@param A string
---@param B string
---@return boolean
function unreal.string.EqualEqual_StrStr(A, B) end

---Where it starts, counted from 0; -1 when it is not there. `StartPosition` -1 looks at all of it.
---@param SearchIn string
---@param Substring string
---@param bUseCase boolean
---@param bSearchFromEnd boolean
---@param StartPosition integer
---@return integer
function unreal.string.FindSubstring(SearchIn, Substring, bUseCase, bSearchFromEnd, StartPosition) end

---Its letters, as a list.
---@param SourceString string
---@return string[]
function unreal.string.GetCharacterArrayFromString(SourceString) end

---@param SourceString string
---@param Index integer
---@return integer
function unreal.string.GetCharacterAsNumber(SourceString, Index) end

---@param SourceString string
---@param StartIndex integer
---@param Length integer
---@return string
function unreal.string.GetSubstring(SourceString, StartIndex, Length) end

---`text == ""`.
---@param inString string
---@return boolean
function unreal.string.IsEmpty(inString) end

---Whether it is a number.
---@param SourceString string
---@return boolean
function unreal.string.IsNumeric(SourceString) end

---@param SourceArray string[]
---@param Separator string
---@return string
function unreal.string.JoinStringArray(SourceArray, Separator) end

---So many letters from the start, or from the end.
---@param SourceString string
---@param Count integer
---@return string
function unreal.string.Left(SourceString, Count) end

---Without so many at the end, or without so many at the start.
---@param SourceString string
---@param Count integer
---@return string
function unreal.string.LeftChop(SourceString, Count) end

---Fills it with spaces in front up to a length.
---@param SourceString string
---@param ChCount integer
---@return string
function unreal.string.LeftPad(SourceString, ChCount) end

---How many letters it has. Lua's `#text` counts bytes, and a Japanese letter has three of them; `utf8.len(text)` counts letters.
---@param S string
---@return integer
function unreal.string.Len(S) end

---Whether it fits a pattern in which `*` stands for anything and `?` for one letter.
---@param SourceString string
---@param Wildcard string
---@param SearchCase ESearchCase
---@return boolean
function unreal.string.MatchesWildcard(SourceString, Wildcard, SearchCase) end

---`Count` letters from the place `Start`.
---@param SourceString string
---@param Start integer
---@param Count integer
---@return string
function unreal.string.Mid(SourceString, Start, Count) end

---The same, with capital and small letters alike.
---@param A string
---@param B string
---@return boolean
function unreal.string.NotEqual_StriStri(A, B) end

---`a == b` and `a ~= b`.
---@param A string
---@param B string
---@return boolean
function unreal.string.NotEqual_StrStr(A, B) end

---The parts between a mark, as a list. `CullEmptyStrings` leaves out empty ones.
---@param SourceString string
---@param Delimiter string
---@param CullEmptyStrings boolean
---@return string[]
function unreal.string.ParseIntoArray(SourceString, Delimiter, CullEmptyStrings) end

---Puts one text in the place of another, everywhere.
---@param SourceString string
---@param From string
---@param To string
---@param SearchCase ESearchCase
---@return string
function unreal.string.Replace(SourceString, From, To, SearchCase) end

---@param SourceString string
---@param SearchText string
---@param ReplacementText string
---@param SearchCase ESearchCase
---@return integer
---@return string SourceString
function unreal.string.ReplaceInline(SourceString, SearchText, ReplacementText, SearchCase) end

---@param SourceString string
---@return string
function unreal.string.reverse(SourceString) end

---So many letters from the start, or from the end.
---@param SourceString string
---@param Count integer
---@return string
function unreal.string.Right(SourceString, Count) end

---Without so many at the end, or without so many at the start.
---@param SourceString string
---@param Count integer
---@return string
function unreal.string.RightChop(SourceString, Count) end

---@param SourceString string
---@param ChCount integer
---@return string
function unreal.string.RightPad(SourceString, ChCount) end

---Whether `InStr` is in the text, what stands before it and what behind it. `SearchCase` is `"IgnoreCase"` or `"CaseSensitive"`, `SearchDir` `"FromStart"` or `"FromEnd"`.
---@param SourceString string
---@param InStr string
---@param SearchCase ESearchCase
---@param SearchDir ESearchDir
---@return boolean
---@return string LeftS
---@return string RightS
function unreal.string.Split(SourceString, InStr, SearchCase, SearchDir) end

---Whether it begins or ends with another.
---@param SourceString string
---@param InPrefix string
---@param SearchCase ESearchCase
---@return boolean
function unreal.string.StartsWith(SourceString, InPrefix, SearchCase) end

---@param InSeconds number
---@return string
function unreal.string.TimeSecondsToString(InSeconds) end

---@param SourceString string
---@return string
function unreal.string.ToLower(SourceString) end

---@param SourceString string
---@return string
function unreal.string.ToUpper(SourceString) end

---@param SourceString string
---@return string
function unreal.string.Trim(SourceString) end

---@param SourceString string
---@return string
function unreal.string.TrimTrailing(SourceString) end
