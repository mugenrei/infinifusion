---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Fading the screen
---@class smtvv.ui_fade
---@field CallDebug GameFunction
---@field FadeClear GameFunction
---@field FadeIn_BeforeColor GameFunction
---@field FadeIn_Black GameFunction
---@field FadeIn_Color GameFunction
---@field FadeIn_White GameFunction
---@field FadeOut_BeforeColor GameFunction
---@field FadeOut_Black GameFunction
---@field FadeOut_Color GameFunction
---@field FadeOut_White GameFunction
---@field GetBP_ScreenFade GameFunction
---@field GetFadeState GameFunction
---@field IsFadeAnim GameFunction
---@field IsFadeIn GameFunction
---@field IsFadeOut GameFunction
---@field IsFadePaused GameFunction
---@field SetFadePaused GameFunction
smtvv.ui_fade = {}

---A help for the makers.
function smtvv.ui_fade.CallDebug() end

---Makes the screen clear at once.
function smtvv.ui_fade.FadeClear() end

---Makes the screen clear again from the colour used last.
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeIn_BeforeColor(Time, isInterrupt) end

---Makes the screen clear again from black.
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeIn_Black(Time, isInterrupt) end

---Makes the screen clear again from a colour.
---@param Color table the colour, each part 0 to 255
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeIn_Color(Color, Time, isInterrupt) end

---Makes the screen clear again from white.
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeIn_White(Time, isInterrupt) end

---Fills the screen with the colour used last.
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeOut_BeforeColor(Time, isInterrupt) end

---Makes the screen black.
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeOut_Black(Time, isInterrupt) end

---Fills the screen with a colour.
---@param Color table the colour, each part 0 to 255
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeOut_Color(Color, Time, isInterrupt) end

---Makes the screen white.
---@param Time number the seconds it takes; 0 for at once
---@param isInterrupt boolean true ends a fading that still runs
---@return boolean
function smtvv.ui_fade.FadeOut_White(Time, isInterrupt) end

---Gives the object that fades the screen.
---@return string
function smtvv.ui_fade.GetBP_ScreenFade() end

---Tells whether the screen is clear, filled, or on its way.
---@return E_UI_FADE_STATE
function smtvv.ui_fade.GetFadeState() end

---Tells whether the screen is on its way.
---@return boolean
function smtvv.ui_fade.IsFadeAnim() end

---Tells whether the screen became clear again.
---@return boolean
function smtvv.ui_fade.IsFadeIn() end

---Tells whether the screen is filled.
---@return boolean
function smtvv.ui_fade.IsFadeOut() end

---Tells whether the fading stands still.
---@return boolean
function smtvv.ui_fade.IsFadePaused() end

---Lets the fading stand still, or go on.
---@param sw boolean true for still
---@return boolean
function smtvv.ui_fade.SetFadePaused(sw) end
