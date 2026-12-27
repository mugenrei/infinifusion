-- Offers other mods a line of text at the top of the map. lua/map-notice uses it.
local top = { Minimum = { X = 0.5, Y = 0 }, Maximum = { X = 0.5, Y = 0 } }
local line, ending

infinifusion.offer("say", function(text, seconds)
    if type(text) ~= "string" then error("say takes a text, then for how many seconds") end
    local shown = { class = "/Script/UMG.TextBlock", parent = { class = "/Game/Blueprints/UI/Map/WB_MapUI" },
                    set = { Text = text, ["Font.Size"] = 36 },
                    slot = { Anchors = top, Alignment = { X = 0.5, Y = 0 }, Position = { X = 0, Y = 120 },
                             AutoSize = true, ZOrder = 50 } }
    if line then line:replace(shown) else line = unreal.widget(shown) end
    if ending then ending:remove() end
    ending = infinifusion.after(seconds or 3, function()
        line:remove()
        line, ending = nil, nil
    end)
end)
