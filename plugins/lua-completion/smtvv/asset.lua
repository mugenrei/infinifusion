---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Finding assets
---@class smtvv.asset
---@field GetBlueprintGeneratedActorClass GameFunction
---@field LoadObjectBlocking GameFunction
---@field SearchEventLipSync GameFunction
---@field SearchEventLipSyncEx GameFunction
---@field SearchEventVoice GameFunction
---@field SearchEventVoiceEx GameFunction
smtvv.asset = {}

---Always gives nothing in the retail game.
---@param BPAsset string not used
---@return string
function smtvv.asset.GetBlueprintGeneratedActorClass(BPAsset) end

---Loads an asset, and lets the game stand still until it is there.
---@param SoftObjectReference string the asset
---@return string
function smtvv.asset.LoadObjectBlocking(SoftObjectReference) end

---Finds the mouth's movement for a spoken line by its name.
---@param Filename string the name
---@return string
function smtvv.asset.SearchEventLipSync(Filename) end

---Finds the mouth's movement for a spoken line by its name, in one folder if wanted.
---@param Filename string the name
---@param Path string the folder
---@param usePath boolean true looks only there
---@return string
function smtvv.asset.SearchEventLipSyncEx(Filename, Path, usePath) end

---Finds the sound of a spoken line by its name.
---@param voiceName string the name
---@return string
function smtvv.asset.SearchEventVoice(voiceName) end

---Finds the sound of a spoken line by its name, in one folder if wanted.
---@param voiceName string the name
---@param Path string the folder
---@param usePath boolean true looks only there
---@return string
function smtvv.asset.SearchEventVoiceEx(voiceName, Path, usePath) end
