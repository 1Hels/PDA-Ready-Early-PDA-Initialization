-- PDA Ready 1.2 Alpha 1: loads the unified native core via PDABootstrap and
-- bridges UE4SS console command names to exported native command entries.
-- No lifecycle, polling, UI, shadow, config or policy logic is in Lua.
local function resolve_core_from_bootstrap_path()
    if type(package) ~= "table" or type(package.searchpath) ~= "function" then return nil end
    local ok, dll = pcall(package.searchpath, "PDABootstrap", package.cpath)
    if not ok or type(dll) ~= "string" or dll == "" then return nil end
    local scripts = dll:match("^(.*)[/\\][Pp][Dd][Aa][Bb][Oo][Oo][Tt][Ss][Tt][Rr][Aa][Pp]%.dll$")
    if not scripts then return nil end
    local win64 = scripts:match("^(.*)[/\\][Uu][Ee]4[Ss][Ss][/\\][Mm][Oo][Dd][Ss][/\\][^/\\]+[/\\][Ss][Cc][Rr][Ii][Pp][Tt][Ss]$")
    if win64 and win64 ~= "" then return win64 .. "\\PDANativeCore.dll" end
    return scripts .. "\\..\\..\\..\\..\\PDANativeCore.dll"
end

local function core_dll_path()
    local ok, info = pcall(debug.getinfo, 1, "S")
    local src = (ok and type(info) == "table" and type(info.source) == "string") and info.source or ""
    if src:sub(1, 1) == "@" then src = src:sub(2) end
    local prefix = src:match("^(.*)[/\\][Uu][Ee]4[Ss][Ss][/\\][Mm][Oo][Dd][Ss][/\\][^/\\]+[/\\][Ss][Cc][Rr][Ii][Pp][Tt][Ss][/\\][^/\\]+$")
    if prefix and prefix ~= "" then return prefix .. "\\PDANativeCore.dll" end
    return resolve_core_from_bootstrap_path()
end

local function bind_native_command(symbol)
    if type(package) ~= "table" or type(package.loadlib) ~= "function" then return nil end
    local path = core_dll_path()
    if not path then
        print("[PDA] Native core path unavailable: unexpected script location\n")
        return nil
    end
    local ok, fn = pcall(package.loadlib, path, symbol)
    if ok and type(fn) == "function" then return fn end
    return nil
end

local function bridge_console_commands()
    if type(RegisterConsoleCommandHandler) ~= "function" then
        print("[PDA] Native console bridge unavailable: RegisterConsoleCommandHandler missing\n")
        return
    end
    local commands = {
        { "PDAShadowTest", "PDA_LuaShadowTest3" },
        { "PDAShadowTest5", "PDA_LuaShadowTest5" },
        { "PDAShadowAbort", "PDA_LuaShadowAbort" },
    }
    for _, v in ipairs(commands) do
        local fn = bind_native_command(v[2])
        if fn then
            local ok = pcall(RegisterConsoleCommandHandler, v[1], function(...)
                local called = pcall(fn)
                if not called then print("[PDA] Native command entry failed: " .. v[1] .. "\n") end
                return true
            end)
            if ok then print("[PDA] Native console command bridged: " .. v[1] .. "\n")
            else print("[PDA] Native console bridge failed: " .. v[1] .. "\n") end
        else
            print("[PDA] Native command symbol missing: " .. v[2] .. "\n")
        end
    end
end

local ok, err = pcall(require, "PDABootstrap")
if not ok then
    print("[PDA] Native bootstrap load failed: " .. tostring(err) .. "\n")
else
    bridge_console_commands()
    print("[PDA] Native bootstrap invoked (not a readiness check); see Win64/PDAReady.log\n")
end
