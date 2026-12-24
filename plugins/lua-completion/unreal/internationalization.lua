---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Unreal's `KismetInternationalizationLibrary`
---@class unreal.internationalization
---@field ClearCurrentAssetGroupCulture GameFunction
---@field GetCultureDisplayName GameFunction
---@field GetCurrentAssetGroupCulture GameFunction
---@field GetCurrentCulture GameFunction
---@field GetCurrentLanguage GameFunction
---@field GetCurrentLocale GameFunction
---@field GetLocalizedCultures GameFunction
---@field GetLocalizedFontMargin GameFunction
---@field GetNativeCulture GameFunction
---@field GetSuitableCulture GameFunction
---@field SetCurrentAssetGroupCulture GameFunction
---@field SetCurrentCulture GameFunction
---@field SetCurrentLanguage GameFunction
---@field SetCurrentLanguageAndLocale GameFunction
---@field SetCurrentLocale GameFunction
unreal.internationalization = {}

---@param AssetGroup string
---@param SaveToConfig boolean
function unreal.internationalization.ClearCurrentAssetGroupCulture(AssetGroup, SaveToConfig) end

---@param Culture string
---@param Localized boolean
---@return string
function unreal.internationalization.GetCultureDisplayName(Culture, Localized) end

---@param AssetGroup string
---@return string
function unreal.internationalization.GetCurrentAssetGroupCulture(AssetGroup) end

---The language of the texts, such as `en`, `ja` or `zh-Hans`.
---@return string
function unreal.internationalization.GetCurrentCulture() end

---The language of the texts, such as `en`, `ja` or `zh-Hans`.
---@return string
function unreal.internationalization.GetCurrentLanguage() end

---@return string
function unreal.internationalization.GetCurrentLocale() end

---@param IncludeGame boolean
---@param IncludeEngine boolean
---@param IncludeEditor boolean
---@param IncludeAdditional boolean
---@return string[]
function unreal.internationalization.GetLocalizedCultures(IncludeGame, IncludeEngine, IncludeEditor, IncludeAdditional) end

---@param InFont table
---@return table
---@return table InFont
function unreal.internationalization.GetLocalizedFontMargin(InFont) end

---@param TextCategory ELocalizedTextSourceCategory
---@return string
function unreal.internationalization.GetNativeCulture(TextCategory) end

---@param AvailableCultures string[]
---@param CultureToMatch string
---@param FallbackCulture string
---@return string
function unreal.internationalization.GetSuitableCulture(AvailableCultures, CultureToMatch, FallbackCulture) end

---Gives a group of assets a language of its own; the game has the groups `Voice` and `Movie`, in `ja` or `en`. `SaveToConfig` keeps it for the next start.
---@param AssetGroup string
---@param Culture string
---@param SaveToConfig boolean
---@return boolean
function unreal.internationalization.SetCurrentAssetGroupCulture(AssetGroup, Culture, SaveToConfig) end

---@param Culture string
---@param SaveToConfig boolean
---@return boolean
function unreal.internationalization.SetCurrentCulture(Culture, SaveToConfig) end

---@param Culture string
---@param SaveToConfig boolean
---@return boolean
function unreal.internationalization.SetCurrentLanguage(Culture, SaveToConfig) end

---@param Culture string
---@param SaveToConfig boolean
---@return boolean
function unreal.internationalization.SetCurrentLanguageAndLocale(Culture, SaveToConfig) end

---@param Culture string
---@param SaveToConfig boolean
---@return boolean
function unreal.internationalization.SetCurrentLocale(Culture, SaveToConfig) end
