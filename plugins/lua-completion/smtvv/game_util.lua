---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Small helpers
---@class smtvv.game_util
---@field AI_PRINT GameFunction
---@field ApplyMaterialParameter GameFunction
---@field ApplyMaterialParameterCollection GameFunction
---@field ASSERT GameFunction
---@field BIT_ADD GameFunction
---@field BIT_ADD_INT GameFunction
---@field BIT_AND GameFunction
---@field BIT_AND_INT GameFunction
---@field BIT_DEL GameFunction
---@field BIT_DEL_INT GameFunction
---@field BIT_SHIFT_L GameFunction
---@field CheckPersistentLevel GameFunction
---@field CopySoftClassRef GameFunction
---@field CopySoftObjRef GameFunction
---@field GetChunkProgress GameFunction
---@field GetNickName GameFunction
---@field IS_EDITOR_BUILD GameFunction
---@field IS_PREVIEW_WORLD GameFunction
---@field IS_SHIPPING_BUILD GameFunction
---@field IS_TEST_BUILD GameFunction
---@field IsChunkInstallComplete GameFunction
---@field IsChunkInstalled GameFunction
---@field IsExistAssetUserData GameFunction
---@field IsMapObjectAsset GameFunction
---@field IsValidSoftClassRef GameFunction
---@field IsValidSoftObjRef GameFunction
---@field LIMIT_ADD GameFunction
---@field LIMIT_VALUE GameFunction
---@field LIMIT_VALUE2 GameFunction
---@field LIMIT_VALUE2_F GameFunction
---@field LIMIT_VALUE_F GameFunction
---@field LOG_PRINT GameFunction
---@field RetrieveNotifyNames GameFunction
---@field RetrieveNotifyTiming GameFunction
---@field SetAnimNotifyQueueSeed GameFunction
---@field SetSoftClassRef GameFunction
smtvv.game_util = {}

---Writes a line about what an enemy decides, for the makers. The retail game shows it nowhere.
---@param print string the line
function smtvv.game_util.AI_PRINT(print) end

---Sets the numbers and colours of materials from a prepared set.
---@param MIDs string[] the material instances
---@param Param string the prepared set
function smtvv.game_util.ApplyMaterialParameter(MIDs, Param) end

---Sets the numbers and colours many materials share from a prepared set.
---@param MPC string the material parameter collection
---@param Param string the prepared set
function smtvv.game_util.ApplyMaterialParameterCollection(MPC, Param) end

---Wrote a line for the makers when something was not as it should be; does nothing in the retail game.
---@param Value boolean false for not as it should be
---@param print string the line
function smtvv.game_util.ASSERT(Value, print) end

---Sets a bit of a number.
---@param State integer the number
---@param Value integer the bit's place, 0 to 31
---@return integer
function smtvv.game_util.BIT_ADD(State, Value) end

---Sets all bits in a number that are set in another.
---@param State integer the number
---@param Value integer the bits to set
---@return integer
function smtvv.game_util.BIT_ADD_INT(State, Value) end

---Tells whether a bit of a number is set.
---@param State integer the number
---@param Value integer the bit's place, 0 to 31
---@return boolean
function smtvv.game_util.BIT_AND(State, Value) end

---Tells whether two numbers share a set bit.
---@param State integer the first number
---@param Value integer the second number
---@return boolean
function smtvv.game_util.BIT_AND_INT(State, Value) end

---Clears a bit of a number.
---@param State integer the number
---@param Value integer the bit's place, 0 to 31
---@return integer
function smtvv.game_util.BIT_DEL(State, Value) end

---Clears all bits in a number that are set in another.
---@param State integer the number
---@param Value integer the bits to clear
---@return integer
function smtvv.game_util.BIT_DEL_INT(State, Value) end

---Gives the number whose only set bit is the given one: 1 gives 2, 3 gives 8.
---@param Value integer the bit's place, 0 to 31
---@return integer
function smtvv.game_util.BIT_SHIFT_L(Value) end

---Tells whether an object belongs to the level that always stays loaded.
---@param ActorOnCheckLevel string the object
---@return boolean
function smtvv.game_util.CheckPersistentLevel(ActorOnCheckLevel) end

---Copies a class reference.
---@param Source string the reference
---@param target string whom it is meant for, a unit of the battle
---@return boolean
---@return string target
function smtvv.game_util.CopySoftClassRef(Source, target) end

---Copies an asset reference.
---@param Source string the reference
---@param target string whom it is meant for, a unit of the battle
---@return boolean
---@return string target
function smtvv.game_util.CopySoftObjRef(Source, target) end

---Tells how much of a part of the game is installed, in percent.
---@param ChunkId integer the part's number
---@return number
function smtvv.game_util.GetChunkProgress(ChunkId) end

---Tells the player's name on the platform, such as Steam's.
---@return string
function smtvv.game_util.GetNickName() end

---Always false: this is not the makers' editor.
---@return boolean
function smtvv.game_util.IS_EDITOR_BUILD() end

---Always false in the retail game.
---@return boolean
function smtvv.game_util.IS_PREVIEW_WORLD() end

---Always true: this is the retail game.
---@return boolean
function smtvv.game_util.IS_SHIPPING_BUILD() end

---Always false: this is not a test version.
---@return boolean
function smtvv.game_util.IS_TEST_BUILD() end

---Tells whether the whole game is installed.
---@return boolean
function smtvv.game_util.IsChunkInstallComplete() end

---Tells whether a part of the game is installed; a console can start a game before all of it is.
---@param ChunkId integer the part's number
---@return boolean
function smtvv.game_util.IsChunkInstalled(ChunkId) end

---Tells whether an object's asset carries a kind of mark.
---@param TargetObject string the object
---@param AssetUserDataClass string the kind of mark
---@return boolean
function smtvv.game_util.IsExistAssetUserData(TargetObject, AssetUserDataClass) end

---Tells whether an object's asset carries the mark of a thing of the map, which the battle hides.
---@param TargetObject string the object
---@return boolean
function smtvv.game_util.IsMapObjectAsset(TargetObject) end

---Tells whether a class reference names something.
---@param SoftClassReference string the reference
---@return boolean
function smtvv.game_util.IsValidSoftClassRef(SoftClassReference) end

---Tells whether an asset reference names something.
---@param SoftObjReference string the reference
---@return boolean
function smtvv.game_util.IsValidSoftObjRef(SoftObjReference) end

---Adds two whole numbers and keeps the sum between 1 and a highest value.
---@param _src integer the first number
---@param _v integer what is added
---@param _max integer the highest value
---@return integer
function smtvv.game_util.LIMIT_ADD(_src, _v, _max) end

---Keeps a whole number between 1 and a highest value.
---@param Value integer
---@param Max integer the highest value
---@return integer
function smtvv.game_util.LIMIT_VALUE(Value, Max) end

---Keeps a whole number between two values.
---@param Value integer
---@param Min integer the lowest value
---@param Max integer the highest value
---@return integer
function smtvv.game_util.LIMIT_VALUE2(Value, Min, Max) end

---Keeps a number between two values.
---@param Value number
---@param Min number the lowest value
---@param Max number the highest value
---@return number
function smtvv.game_util.LIMIT_VALUE2_F(Value, Min, Max) end

---Keeps a number between 1 and a highest value.
---@param Value number
---@param Max number the highest value
---@return number
function smtvv.game_util.LIMIT_VALUE_F(Value, Max) end

---Writes a line for the makers. The retail game shows it nowhere.
---@param print string the line
function smtvv.game_util.LOG_PRINT(print) end

---Lists the names of the marks in a motion, such as where a skill hits.
---@param Anim string the motion
---@return string[]
function smtvv.game_util.RetrieveNotifyNames(Anim) end

---Lists the times of the marks in a motion.
---@param Anim string the motion
---@return number[]
function smtvv.game_util.RetrieveNotifyTiming(Anim) end

---Sets the number an animation draws with whether a mark is played.
---@param AnimInstance string
---@param Seed string a name the number is made from
function smtvv.game_util.SetAnimNotifyQueueSeed(AnimInstance, Seed) end

---Makes a class reference from a path.
---@param Source string the class's path
---@param target string whom it is meant for, a unit of the battle
---@return boolean
---@return string target
function smtvv.game_util.SetSoftClassRef(Source, target) end
