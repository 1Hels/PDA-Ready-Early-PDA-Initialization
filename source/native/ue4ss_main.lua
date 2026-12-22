-- PDA Ready 1.2 Alpha 1: only loads the unified native core via PDABootstrap.
-- No lifecycle, polling, UI, shadow or config logic remains in Lua.
local ok, err = pcall(require, "PDABootstrap")
if not ok then
    print("[PDA] Native bootstrap load failed: " .. tostring(err) .. "\n")
else
    print("[PDA] Native bootstrap invoked (not a readiness check); see Win64/PDAReady.log\n")
end
