---@meta
-- Made by tools/game-functions/pages.py for an editor's completion; do not edit.

---Shared windows
---@class smtvv.ui_manager
---@field CategoryWindow_alignNewIconAnim GameFunction
---@field CategoryWindow_close GameFunction
---@field CategoryWindow_getCursorIndex GameFunction
---@field CategoryWindow_getNewIconAnimFrame GameFunction
---@field CategoryWindow_getState GameFunction
---@field CategoryWindow_moveCursor GameFunction
---@field CategoryWindow_open GameFunction
---@field CategoryWindow_setCursorIndex GameFunction
---@field CategoryWindow_setNewIconVisibility GameFunction
---@field CategoryWindow_setPosition GameFunction
---@field CreateSSPPositionData GameFunction
---@field GetCommonUI_EventCtrl GameFunction
---@field GetSSPPositionDataByPartsName GameFunction
---@field LocationWindow_close GameFunction
---@field LocationWindow_getState GameFunction
---@field LocationWindow_open GameFunction
---@field LocationWindow_setAutomapName GameFunction
---@field LocationWindow_setFacilityName GameFunction
---@field LocationWindow_setMapName GameFunction
---@field LocationWindow_setNormalColor GameFunction
---@field LocationWindow_setOtherColor GameFunction
---@field LocationWindow_setTokyoLargeMapName GameFunction
---@field MakkaWindow2_AddCost GameFunction
---@field MakkaWindow2_AddMoney GameFunction
---@field MakkaWindow2_AddTotal GameFunction
---@field MakkaWindow2_CloseCost GameFunction
---@field MakkaWindow2_CloseMoney GameFunction
---@field MakkaWindow2_CloseTotal GameFunction
---@field MakkaWindow2_GetAnimState_Cost GameFunction
---@field MakkaWindow2_GetAnimState_Money GameFunction
---@field MakkaWindow2_GetAnimState_Total GameFunction
---@field MakkaWindow2_IsPlayingDigitAnim GameFunction
---@field MakkaWindow2_OpenCost GameFunction
---@field MakkaWindow2_OpenMoney GameFunction
---@field MakkaWindow2_OpenTotal GameFunction
---@field MakkaWindow2_SetCost GameFunction
---@field MakkaWindow2_SetCostColor GameFunction
---@field MakkaWindow2_SetMoney GameFunction
---@field MakkaWindow2_SetTotal GameFunction
---@field MakkaWindow2_SkipDigitAnim GameFunction
---@field MiitsuWindow_AddPoint GameFunction
---@field MiitsuWindow_AddTotal GameFunction
---@field MiitsuWindow_CloseTotalWinidow GameFunction
---@field MiitsuWindow_CloseWindow GameFunction
---@field MiitsuWindow_IsPlayingFrameIn GameFunction
---@field MiitsuWindow_IsPlayingFramOut GameFunction
---@field MiitsuWindow_IsPlayingPointAnim GameFunction
---@field MiitsuWindow_IsShow GameFunction
---@field MiitsuWindow_OpenTotalWindow GameFunction
---@field MiitsuWindow_OpenWindow GameFunction
---@field MiitsuWindow_SetPoint GameFunction
---@field MiitsuWindow_SetTotal GameFunction
---@field MiitsuWindow_SkipPointAnim GameFunction
---@field MoonAge_addMoonAge GameFunction
---@field MoonAge_addPlayerMoveCount GameFunction
---@field MoonAge_addTokyoLargeMapPlayerMoveCount GameFunction
---@field MoonAge_changeMoonAge GameFunction
---@field MoonAge_close GameFunction
---@field MoonAge_getAnimationState GameFunction
---@field MoonAge_GetCounterUpdateSecond GameFunction
---@field MoonAge_open GameFunction
---@field MoonAge_resetMoonAge GameFunction
---@field MoonAge_SetCounterUpdateSecond GameFunction
---@field MsgWindowIsNextPageIconClicked GameFunction
---@field ScreenTransition_fadeIn GameFunction
---@field ScreenTransition_fadeOut GameFunction
---@field ScreenTransition_getFadeState GameFunction
---@field ScreenTransition_getFinishByFrame GameFunction
---@field ScreenTransition_isFadeFinish GameFunction
---@field ScreenTransition_screenClear GameFunction
---@field ScreenTransition_screenCover GameFunction
---@field UIIconHelpProc GameFunction
---@field UIManager_IsSpawnedCtrlActors GameFunction
smtvv.ui_manager = {}

---Sets how far the blinking of the "new" signs is, so that all blink together.
---@param AnimFrame number the frame
function smtvv.ui_manager.CategoryWindow_alignNewIconAnim(AnimFrame) end

---Hides the row of tabs.
---@param IsSkipAnim boolean true hides it at once
function smtvv.ui_manager.CategoryWindow_close(IsSkipAnim) end

---Tells which tab is chosen, from 0.
---@return integer CursorIndex
function smtvv.ui_manager.CategoryWindow_getCursorIndex() end

---Tells how far the blinking of the "new" signs is, or -1 without any.
---@return number Frame
function smtvv.ui_manager.CategoryWindow_getNewIconAnimFrame() end

---Tells whether the row of tabs is hidden, coming, shown or going.
---@return E_CATEGORY_UI_STATE State
function smtvv.ui_manager.CategoryWindow_getState() end

---Goes to the next or the previous tab.
---@param MoveDirection E_CATEGORY_CURSOR_MOVE_DIRECTION which way
function smtvv.ui_manager.CategoryWindow_moveCursor(MoveDirection) end

---Shows the row of tabs a screen has at its top.
---@param WidgetPrio E_WIDGET_PRIO how far in front it is
---@param CategoryPattern E_CATEGORY_PATTERN which tabs: those of the shop, the items, the quests, …
---@param FrameInPattern E_CATEGORY_FRAMEIN_TYPE how it glides in
---@param DefaultCursorIdx integer the tab that is chosen first, from 0
---@param IsSkipAnim boolean true shows it at once
function smtvv.ui_manager.CategoryWindow_open(WidgetPrio, CategoryPattern, FrameInPattern, DefaultCursorIdx, IsSkipAnim) end

---Chooses a tab.
---@param CursorIndex integer the tab, from 0
function smtvv.ui_manager.CategoryWindow_setCursorIndex(CursorIndex) end

---Gives a tab its "new" sign or takes it away.
---@param CursorIndex integer the tab, from 0
---@param IsVisible boolean true gives it
function smtvv.ui_manager.CategoryWindow_setNewIconVisibility(CursorIndex, IsVisible) end

---Moves the row of tabs.
---@param Position table where on the screen, 1,920 by 1,080
function smtvv.ui_manager.CategoryWindow_setPosition(Position) end

---Turns a place in a drawn window, measured from its middle, into one measured from the corner.
---@param InVec table the place
---@param InSizeX number the window's width
---@param InSizeY number the window's height
---@return table OutVec
function smtvv.ui_manager.CreateSSPPositionData(InVec, InSizeX, InSizeY) end

---Gives the object that tells screens when a shared window was clicked.
---@return string outActor
function smtvv.ui_manager.GetCommonUI_EventCtrl() end

---Tells where on the screen a named part of a drawn window is, to put something there.
---@param InPartsName string the part, such as "pos_title"
---@param InSSPData string the drawn window
---@param InSizeX number the window's width; the game uses 1,920
---@param InSizeY number the window's height; the game uses 1,080
---@return table OutVec
function smtvv.ui_manager.GetSSPPositionDataByPartsName(InPartsName, InSSPData, InSizeX, InSizeY) end

---Hides the name of the place.
---@param PlayAnim boolean true lets it glide out
function smtvv.ui_manager.LocationWindow_close(PlayAnim) end

---Tells whether the name of the place is hidden, coming, shown or going.
---@return E_LOCATION_WINDOW_STATE State
function smtvv.ui_manager.LocationWindow_getState() end

---Shows the name of the place.
---@param InType E_LOCATION_WINDOW_TYPE which look: a map, a shop, …
---@param PlayAnim boolean true lets it glide in
function smtvv.ui_manager.LocationWindow_open(InType, PlayAnim) end

---Sets the name the large map shows.
---@param InName string the name
function smtvv.ui_manager.LocationWindow_setAutomapName(InName) end

---Sets the name a shop or Leyline Fount shows.
---@param InName string the name
function smtvv.ui_manager.LocationWindow_setFacilityName(InName) end

---Sets the name the map shows.
---@param InName string the name
function smtvv.ui_manager.LocationWindow_setMapName(InName) end

---Gives the name of the place its usual colour.
function smtvv.ui_manager.LocationWindow_setNormalColor() end

---Gives the name of the place the colour for "not where you are", as the large map does.
function smtvv.ui_manager.LocationWindow_setOtherColor() end

---Sets the name the map of Tokyo shows.
---@param InName string the name
function smtvv.ui_manager.LocationWindow_setTokyoLargeMapName(InName) end

---Adds to the price in its line.
---@param InNumber integer the amount
---@param IsPlayAnimation boolean true lets the digits run
---@param InDelayBeforeAnim number the seconds before they run
function smtvv.ui_manager.MakkaWindow2_AddCost(InNumber, IsPlayAnimation, InDelayBeforeAnim) end

---Adds Macca in the window; negative takes away.
---@param InNumber integer the amount
---@param IsPlayAnimation boolean true lets the digits run
---@param InDelayBeforeAnim number the seconds before they run; the game uses 0.35
---@param IsPlaySE boolean true plays the sound
---@param IsReflectGameData boolean true also gives the party the Macca
function smtvv.ui_manager.MakkaWindow2_AddMoney(InNumber, IsPlayAnimation, InDelayBeforeAnim, IsPlaySE, IsReflectGameData) end

---Adds an amount in the line that tells by how much the Macca change.
---@param InNumber integer the amount
---@param IsPlayAnimation boolean true lets the digits run
---@param InDelayBeforeAnim number the seconds before they run
function smtvv.ui_manager.MakkaWindow2_AddTotal(InNumber, IsPlayAnimation, InDelayBeforeAnim) end

---Closes the line with a price.
---@param IsSkipAnimation boolean true closes it at once
function smtvv.ui_manager.MakkaWindow2_CloseCost(IsSkipAnimation) end

---Closes the window with the party's Macca.
---@param IsSkipAnimation boolean true closes it at once
function smtvv.ui_manager.MakkaWindow2_CloseMoney(IsSkipAnimation) end

---Closes the line that tells by how much the Macca change.
---@param IsSkipAnimation boolean true closes it at once
function smtvv.ui_manager.MakkaWindow2_CloseTotal(IsSkipAnimation) end

---Tells whether the line with a price is closed, opening, open or closing.
---@return E_MakkaWindowAnimState AnimState
function smtvv.ui_manager.MakkaWindow2_GetAnimState_Cost() end

---Tells whether the window with the party's Macca is closed, opening, open or closing.
---@return E_MakkaWindowAnimState AnimState
function smtvv.ui_manager.MakkaWindow2_GetAnimState_Money() end

---Tells whether the line with the change is closed, opening, open or closing.
---@return E_MakkaWindowAnimState AnimState
function smtvv.ui_manager.MakkaWindow2_GetAnimState_Total() end

---Tells whether any digits still run.
---@return boolean IsPlaying
function smtvv.ui_manager.MakkaWindow2_IsPlayingDigitAnim() end

---Shows the line with a price.
---@param IsSkipAnimation boolean true shows it at once
function smtvv.ui_manager.MakkaWindow2_OpenCost(IsSkipAnimation) end

---Shows the window with the party's Macca.
---@param IsSkipAnimation boolean true shows it at once
---@param IsSetPartyMakka boolean true fills in the party's Macca, as the game does
---@param WIthOpenTotalWindow boolean true also opens the line below that shows a change
function smtvv.ui_manager.MakkaWindow2_OpenMoney(IsSkipAnimation, IsSetPartyMakka, WIthOpenTotalWindow) end

---Shows the line that tells by how much the Macca change.
---@param IsSkipAnimation boolean true shows it at once
function smtvv.ui_manager.MakkaWindow2_OpenTotal(IsSkipAnimation) end

---Writes a price into its line.
---@param InNumber integer the price
---@param IsPlayAnimation boolean true lets the digits run
---@param InDelayBeforeAnim number the seconds before they run
function smtvv.ui_manager.MakkaWindow2_SetCost(InNumber, IsPlayAnimation, InDelayBeforeAnim) end

---Sets the colour of the price; the game makes it red when the Macca are not enough.
---@param InColor table the colour
function smtvv.ui_manager.MakkaWindow2_SetCostColor(InColor) end

---Writes an amount of Macca into the window.
---@param InNumber integer the amount
---@param IsPlayAnimation boolean true lets the digits run
---@param InDelayBeforeAnim number the seconds before they run
---@param IsPlaySE boolean true plays the sound
---@param IsReflectGameData boolean true also gives the party that amount
function smtvv.ui_manager.MakkaWindow2_SetMoney(InNumber, IsPlayAnimation, InDelayBeforeAnim, IsPlaySE, IsReflectGameData) end

---Writes an amount into the line that tells by how much the Macca change.
---@param InNumber integer the amount, negative for a price
---@param IsPlayAnimation boolean true lets the digits run
---@param InDelayBeforeAnim number the seconds before they run
function smtvv.ui_manager.MakkaWindow2_SetTotal(InNumber, IsPlayAnimation, InDelayBeforeAnim) end

---Shows the final digits at once.
function smtvv.ui_manager.MakkaWindow2_SkipDigitAnim() end

---Adds Glory in the window. The party's Glory stays as it is.
---@param AddNum integer the amount
---@param PlayAnim boolean true lets the digits run
---@param PlaySE boolean true plays the sound
function smtvv.ui_manager.MiitsuWindow_AddPoint(AddNum, PlayAnim, PlaySE) end

---Adds an amount in the line that tells by how much the Glory changes.
---@param AddNum integer the amount
---@param PlayAnim boolean true lets the digits run
function smtvv.ui_manager.MiitsuWindow_AddTotal(AddNum, PlayAnim) end

---Closes the line that tells by how much the Glory changes.
---@param NotPlayAnim boolean true closes it at once
function smtvv.ui_manager.MiitsuWindow_CloseTotalWinidow(NotPlayAnim) end

---Closes the window with the party's Glory.
---@param NotPlayAnim boolean true closes it at once
function smtvv.ui_manager.MiitsuWindow_CloseWindow(NotPlayAnim) end

---Tells whether the window with the Glory is opening.
---@return boolean IsPlaying
function smtvv.ui_manager.MiitsuWindow_IsPlayingFrameIn() end

---Tells whether the window with the Glory is closing.
---@return boolean IsPlaying
function smtvv.ui_manager.MiitsuWindow_IsPlayingFramOut() end

---Tells whether the digits of the Glory still run.
---@return boolean IsPlaying
function smtvv.ui_manager.MiitsuWindow_IsPlayingPointAnim() end

---Tells whether the window with the Glory is shown.
---@return boolean IsShow
function smtvv.ui_manager.MiitsuWindow_IsShow() end

---Shows the line that tells by how much the Glory changes.
---@param NotPlayAnim boolean true shows it at once
---@param IsUnderMakkaWin boolean true puts it below the window with the Macca
function smtvv.ui_manager.MiitsuWindow_OpenTotalWindow(NotPlayAnim, IsUnderMakkaWin) end

---Shows the window with the party's Glory.
---@param NotPlayAnim boolean true shows it at once
---@param IsUnderMakkaWin boolean true puts it below the window with the Macca
---@param WithOpenTotalWindow boolean true also opens the line that tells the change
function smtvv.ui_manager.MiitsuWindow_OpenWindow(NotPlayAnim, IsUnderMakkaWin, WithOpenTotalWindow) end

---Writes an amount of Glory into the window. The party's Glory stays as it is.
---@param NewNum integer the amount
---@param PlayAnim boolean true lets the digits run
---@param PlaySE boolean true plays the sound
function smtvv.ui_manager.MiitsuWindow_SetPoint(NewNum, PlayAnim, PlaySE) end

---Writes an amount into the line that tells by how much the Glory changes.
---@param NewNum integer the amount
---@param PlayAnim boolean true lets the digits run
function smtvv.ui_manager.MiitsuWindow_SetTotal(NewNum, PlayAnim) end

---Shows the final digits of the Glory at once.
function smtvv.ui_manager.MiitsuWindow_SkipPointAnim() end

---Lets the moon go on by one step, in the game and in the corner.
function smtvv.ui_manager.MoonAge_addMoonAge() end

---Counts the time the player walks; after 15 seconds of it the moon goes on by one phase.
---@param inDeltaSeconds number the seconds walked
function smtvv.ui_manager.MoonAge_addPlayerMoveCount(inDeltaSeconds) end

---Counts the time the player moves on the map of Tokyo, for the moon.
---@param inDeltaSeconds number the seconds moved
function smtvv.ui_manager.MoonAge_addTokyoLargeMapPlayerMoveCount(inDeltaSeconds) end

---Sets the age of the moon, in the game and in the corner.
---@param inTyoe E_MOON_AGE the age
function smtvv.ui_manager.MoonAge_changeMoonAge(inTyoe) end

---Hides the moon in the corner.
---@param inAnimation boolean true lets it glide out
function smtvv.ui_manager.MoonAge_close(inAnimation) end

---Tells whether the moon in the corner is hidden, coming, shown or going.
---@return E_MoonAgeAnimationState outState
function smtvv.ui_manager.MoonAge_getAnimationState() end

---Tells how often the time walked is counted for the moon.
---@return number CounterUpdateSecond
function smtvv.ui_manager.MoonAge_GetCounterUpdateSecond() end

---Shows the moon in the corner.
---@param inAnimation boolean true lets it glide in
function smtvv.ui_manager.MoonAge_open(inAnimation) end

---Sets the moon to the shrinking half moon (`E_MOON_AGE_HALF_REV`), as a scene of the story does.
function smtvv.ui_manager.MoonAge_resetMoonAge() end

---Sets how often the time walked is counted for the moon.
---@param InSecond number the seconds
function smtvv.ui_manager.MoonAge_SetCounterUpdateSecond(InSecond) end

---Tells whether the player clicked the sign that turns a message's page.
---@return boolean OutClicked
function smtvv.ui_manager.MsgWindowIsNextPageIconClicked() end

---Lets the picture come back after `ScreenTransition_fadeOut`.
---@param inType E_ScreenTransitionFadeType how; the game uses 1
function smtvv.ui_manager.ScreenTransition_fadeIn(inType) end

---Lets the screen become dark.
---@param inType E_ScreenTransitionFadeType how; the game uses 1
function smtvv.ui_manager.ScreenTransition_fadeOut(inType) end

---Tells whether the screen is becoming dark, becoming clear or neither.
---@return E_UI_FADE_STATE outType
function smtvv.ui_manager.ScreenTransition_getFadeState() end

---Tells how many frames the fading still takes.
---@return number outValue
function smtvv.ui_manager.ScreenTransition_getFinishByFrame() end

---Tells whether the screen finished becoming dark or clear.
---@return boolean outValue
function smtvv.ui_manager.ScreenTransition_isFadeFinish() end

---Makes the picture come back at once.
function smtvv.ui_manager.ScreenTransition_screenClear() end

---Makes the screen dark at once.
---@param inType E_ScreenTransitionFadeType how; the game uses 0 and 1
function smtvv.ui_manager.ScreenTransition_screenCover(inType) end

---Runs the window that explains icons: opens, scrolls and closes it.
function smtvv.ui_manager.UIIconHelpProc() end

---Tells whether all objects that run the windows are there.
---@return boolean Complete
function smtvv.ui_manager.UIManager_IsSpawnedCtrlActors() end
