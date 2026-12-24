-- PDA Ready 1.2 Alpha 1: loads the unified native core via PDABootstrap and
-- bridges UE4SS console command names to exported native command entries.
-- No lifecycle, polling, UI, shadow, config or policy logic is in Lua.
-- Lexical path checks: require an absolute Windows drive/UNC path and reject
-- any "." or ".." component anywhere in the full path (including <mod>).
-- Junction/symlink redirection is outside this lexical check (local layout is
-- trusted); never falls back to a bare DLL name.
local function is_absolute_windows_path(path)
    if type(path) ~= "string" or path == "" then return false end
    return path:match("^[A-Za-z]:[/\\]") ~= nil or path:match("^[/\\][/\\]") ~= nil
end

local function has_dot_component(path)
    if type(path) ~= "string" or path == "" then return true end
    for part in path:gmatch("[^/\\]+") do
        if part == "." or part == ".." then return true end
    end
    return false
end

local function core_path_from_win64(win64)
    if not is_absolute_windows_path(win64) or has_dot_component(win64) then return nil end
    return win64 .. "\\PDANativeCore.dll"
end

local function resolve_core_from_bootstrap_path()
    if type(package) ~= "table" or type(package.searchpath) ~= "function" then return nil end
    local ok, dll = pcall(package.searchpath, "PDABootstrap", package.cpath)
    if not ok or type(dll) ~= "string" or dll == "" then return nil end
    if not is_absolute_windows_path(dll) or has_dot_component(dll) then return nil end
    local scripts = dll:match("^(.*)[/\\][Pp][Dd][Aa][Bb][Oo][Oo][Tt][Ss][Tt][Rr][Aa][Pp]%.dll$")
    if not scripts then return nil end
    local win64 = scripts:match("^(.*)[/\\][Uu][Ee]4[Ss][Ss][/\\][Mm][Oo][Dd][Ss][/\\][^/\\]+[/\\][Ss][Cc][Rr][Ii][Pp][Tt][Ss]$")
    return core_path_from_win64(win64)
end

local function core_dll_path()
    local ok, info = pcall(debug.getinfo, 1, "S")
    local src = (ok and type(info) == "table" and type(info.source) == "string") and info.source or ""
    if src:sub(1, 1) == "@" then src = src:sub(2) end
    if is_absolute_windows_path(src) then
        if has_dot_component(src) then return nil end
        local win64 = src:match("^(.*)[/\\][Uu][Ee]4[Ss][Ss][/\\][Mm][Oo][Dd][Ss][/\\][^/\\]+[/\\][Ss][Cc][Rr][Ii][Pp][Tt][Ss][/\\][^/\\]+$")
        return core_path_from_win64(win64)
    end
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
