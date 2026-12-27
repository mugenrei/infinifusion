-- Shows the number of the map each time it changes, with the function that lua/notice offers.
local notice = infinifusion.mod("mugenrei.notice")
local last
infinifusion.every(1, function()
    local map = smtvv.map_data.GetMapID()
    if map ~= last then
        last = map
        notice.say("Map " .. map, 5)
    end
end)
