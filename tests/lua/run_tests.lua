-- Offline mock tests for the production Lua script (runtime/1.1/.../main.lua).
-- These tests exercise config parsing, mod startup, hook/loop/command
-- registration and one empty-state snapshot tick with a mocked UE4SS API.
-- They are HOST/offline checks only and do NOT replace real game tests.

local script_path = debug.getinfo(1, "S").source:sub(2)
local script_dir = script_path:match("^(.*)[/\\]") or "."
local root = script_dir .. "/../.."
local lua_path = root .. "/runtime/1.1/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua"

local passed, failed = 0, 0
local function check(cond, msg)
    if cond then
        passed = passed + 1
        print("  PASS: " .. msg)
    else
        failed = failed + 1
        print("  FAIL: " .. msg)
    end
end

local function read_file(path)
    local f, err = io.open(path, "rb")
    if not f then error("cannot open " .. path .. ": " .. tostring(err)) end
    local data = f:read("*a")
    f:close()
    return data
end

local function write_file(path, data)
    local f, err = io.open(path, "wb")
    if not f then error("cannot open for write " .. path .. ": " .. tostring(err)) end
    f:write(data)
    f:close()
end

local function contains_line(logs, needle)
    for _, line in ipairs(logs) do
        if line:find(needle, 1, true) then return true end
    end
    return false
end

local function new_env(mock_native, api_mocks)
    local logs = {}
    local env = setmetatable({}, { __index = _G })
    env.print = function(...)
        local parts = {}
        for i = 1, select("#", ...) do parts[#parts + 1] = tostring(select(i, ...)) end
        local text = table.concat(parts):gsub("\n$", "")
        logs[#logs + 1] = text
    end
    if mock_native then
        local calls = {}
        env.package = {
            loadlib = function(path, symbol)
                calls[symbol] = (calls[symbol] or 0) + 1
                if not symbol:match("^PDAWarm") then return nil, "bad symbol" end
                return function(...)
                    if symbol == "PDAWarmProfileStatus" then return "supported" end
                    return true
                end
            end,
        }
        env._native_calls = calls
    end
    if api_mocks then
        for k, v in pairs(api_mocks) do env[k] = v end
    end
    return env, logs
end

local function load_script(path, env)
    local chunk, err = loadfile(path or lua_path, "t", env)
    if not chunk then error("loadfile failed: " .. tostring(err)) end
    return pcall(chunk)
end

local function is_windows()
    return package.config:sub(1, 1) == "\\"
end

print("== Test 1: default config and behavior without native DLL ==")
do
    local env, logs = new_env(false, nil)
    local ok, err = load_script(lua_path, env)
    check(ok, "main.lua loads without Lua error (" .. tostring(err) .. ")")
    check(contains_line(logs, "SHADOW_CONFIG auto=true seconds=3 diagnostics=false"),
        "default config parsed: auto=true seconds=3 diagnostics=false")
    check(contains_line(logs, "DISABLED no verified native profile"),
        "without verifiable native profile mod disables itself")
    check(not contains_line(logs, "START 1.1 RC1"), "START is not logged when native module is unavailable")
end

print("== Test 2: mocked native module + UE4SS API startup ==")
do
    local reg = { loops = {}, commands = {}, hooks = {}, executed = 0 }
    local function exec_cb(fn, ...)
        if type(fn) == "function" then
            reg.executed = reg.executed + 1
            local ok, err = pcall(fn, ...)
            if not ok then reg.exec_error = tostring(err) end
        end
        return true
    end
    local api = {
        FindAllOf = function(name) reg.last_find = name; return {} end,
        StaticFindObject = function(path) return nil end,
        LoadAsset = function(path) return nil end,
        NotifyOnNewObject = function(cls, cb) reg.notify = { cls = cls, cb = cb }; return true end,
        RegisterLoadMapPreHook = function(cb) reg.hooks.pre = cb; return true end,
        RegisterLoadMapPostHook = function(cb) reg.hooks.post = cb; return true end,
        LoopAsync = function(ms, cb) reg.loops[#reg.loops + 1] = { ms = ms, cb = cb }; return true end,
        ExecuteInGameThread = function(cb) return exec_cb(cb) end,
        RegisterConsoleCommandHandler = function(name, cb) reg.commands[name] = cb; return true end,
    }
    local env, logs = new_env(true, api)
    local ok, err = load_script(lua_path, env)
    check(ok, "main.lua loads with mocked native/API (" .. tostring(err) .. ")")
    check(contains_line(logs, "PREWARM_NATIVE_LOADED"), "native module loaded via package.loadlib")
    check(contains_line(logs, "NOTIFY_REGISTER true"), "NotifyOnNewObject registered")
    check(contains_line(logs, "LOADMAP_PRE_REGISTER true"), "LOADMAP_PRE hook registered")
    check(contains_line(logs, "LOADMAP_POST_REGISTER true"), "LOADMAP_POST hook registered")
    check(contains_line(logs, "POLL_REGISTER true"), "1000ms poll loop registered")
    check(contains_line(logs, "BURST_POLL_REGISTER true"), "25ms burst/backup loop registered")
    check(contains_line(logs, "SHADOW_POLL_REGISTER true"), "20ms shadow poll loop registered")
    check(contains_line(logs, "FAST_PREPARE_REGISTER true"), "100ms fast prepare loop registered")
    check(contains_line(logs, "START 1.1 RC1"), "START marker logged")
    local intervals = {}
    for _, l in ipairs(reg.loops) do intervals[l.ms] = (intervals[l.ms] or 0) + 1 end
    check(intervals[1000] == 1 and intervals[25] == 1 and intervals[20] == 1 and intervals[100] == 1,
        "LoopAsync intervals are exactly 1000, 25, 20, 100 ms")
    check(type(reg.commands.PDAShadowTest) == "function", "PDAShadowTest command registered")
    check(type(reg.commands.PDAShadowTest5) == "function", "PDAShadowTest5 command registered")
    check(type(reg.commands.PDAShadowAbort) == "function", "PDAShadowAbort command registered")
    check(reg.exec_error == nil, "no Lua error in ExecuteInGameThread callbacks: " .. tostring(reg.exec_error))

    -- Exercise production console command handlers without a ready candidate.
    if type(reg.commands.PDAShadowTest) == "function" then
        local cok, cres = pcall(reg.commands.PDAShadowTest, "arg")
        check(cok and cres == true, "PDAShadowTest handler returns true safely without candidate")
        check(contains_line(logs, "SHADOW_REFUSE_LUA"), "PDAShadowTest refuses without candidate")
    end
    if type(reg.commands.PDAShadowTest5) == "function" then
        local cok, cres = pcall(reg.commands.PDAShadowTest5)
        check(cok and cres == true, "PDAShadowTest5 handler returns true safely without candidate")
    end
    if type(reg.commands.PDAShadowAbort) == "function" then
        local cok, cres = pcall(reg.commands.PDAShadowAbort)
        check(cok and cres == true, "PDAShadowAbort handler returns true safely")
    end

    -- Exercise map hooks and one production snapshot tick with empty object lists.
    if type(reg.hooks.pre) == "function" and type(reg.hooks.post) == "function" then
        check(pcall(reg.hooks.pre), "LOADMAP_PRE callback executes without error")
        check(pcall(reg.hooks.post), "LOADMAP_POST callback executes without error")
        check(contains_line(logs, "FAST_PREPARE_BEGIN"), "fast prepare window starts after PRE+POST")
        local poll
        for _, l in ipairs(reg.loops) do if l.ms == 1000 then poll = l.cb end end
        if poll then
            check(pcall(poll), "1000ms poll callback executes without error")
            check(contains_line(logs, "OPENVIEWS managers=0 readable=0 pda="),
                "snapshot executes with empty FindAllOf results")
            check(contains_line(logs, "PLAYER_CONTEXT 0"), "snapshot reports empty player context")
            check(contains_line(logs, "PDA_DISCOVERY"), "snapshot reports empty PDA discovery")
        else
            check(false, "1000ms poll callback exists")
        end
    else
        check(false, "map hooks captured")
    end
end

print("== Test 3: invalid config disables automatic shadow mode ==")
do
    local tmp_root = (os.getenv("TEMP") or os.getenv("TMPDIR") or "/tmp") .. "/pda_ready_lua_tests"
    local cmd = is_windows() and ('mkdir "' .. tmp_root .. '" 2>nul') or ('mkdir -p "' .. tmp_root .. '"')
    os.execute(cmd)
    local tmp_lua = tmp_root .. "/main.lua"
    local tmp_cfg = tmp_root .. "/ShadowConfig.txt"
    write_file(tmp_lua, read_file(lua_path))
    write_file(tmp_cfg, "# invalid\nAutoShadow=2\nShadowSeconds=3\n")
    local env, logs = new_env(true, {
        FindAllOf = function() return {} end, StaticFindObject = function() return nil end,
        LoadAsset = function() return nil end, NotifyOnNewObject = function() return true end,
        RegisterLoadMapPreHook = function() return true end, RegisterLoadMapPostHook = function() return true end,
        LoopAsync = function() return true end, ExecuteInGameThread = function() return true end,
        RegisterConsoleCommandHandler = function() return true end,
    })
    local ok, err = load_script(tmp_lua, env)
    check(ok, "main.lua loads with invalid config (" .. tostring(err) .. ")")
    check(contains_line(logs, "SHADOW_CONFIG_INVALID auto disabled"), "invalid config detected")
    check(contains_line(logs, "SHADOW_CONFIG auto=false seconds=3 diagnostics=false"),
        "invalid config forces auto=false")
    os.remove(tmp_lua)
    os.remove(tmp_cfg)
end

print("== Test 4: valid custom config (AutoShadow=0, ShadowSeconds=5, Diagnostics=1) ==")
do
    local tmp_root = (os.getenv("TEMP") or os.getenv("TMPDIR") or "/tmp") .. "/pda_ready_lua_tests"
    local cmd = is_windows() and ('mkdir "' .. tmp_root .. '" 2>nul') or ('mkdir -p "' .. tmp_root .. '"')
    os.execute(cmd)
    local tmp_lua = tmp_root .. "/main.lua"
    local tmp_cfg = tmp_root .. "/ShadowConfig.txt"
    write_file(tmp_lua, read_file(lua_path))
    write_file(tmp_cfg, "# custom\nAutoShadow=0\nShadowSeconds=5\nDiagnostics=1\n")
    local env, logs = new_env(false, nil)
    local ok, err = load_script(tmp_lua, env)
    check(ok, "main.lua loads with custom config (" .. tostring(err) .. ")")
    check(contains_line(logs, "SHADOW_CONFIG auto=false seconds=5 diagnostics=true"),
        "custom config parsed: auto=false seconds=5 diagnostics=true")
    os.remove(tmp_lua)
    os.remove(tmp_cfg)
end

print("== Test 5: unexpected FindAllOf return type is handled safely in snapshot ==")
do
    local reg = { loops = {}, hooks = {} }
    local api = {
        FindAllOf = function(name)
            if name == "UIManagerEx" then return function() end end -- unexpected type
            return {}
        end,
        StaticFindObject = function() return nil end,
        LoadAsset = function() return nil end,
        NotifyOnNewObject = function() return true end,
        RegisterLoadMapPreHook = function(cb) reg.hooks.pre = cb; return true end,
        RegisterLoadMapPostHook = function(cb) reg.hooks.post = cb; return true end,
        LoopAsync = function(ms, cb) reg.loops[#reg.loops + 1] = { ms = ms, cb = cb }; return true end,
        ExecuteInGameThread = function(cb) return pcall(cb) end,
        RegisterConsoleCommandHandler = function() return true end,
    }
    local env, logs = new_env(true, api)
    local ok, err = load_script(lua_path, env)
    check(ok, "main.lua loads with odd FindAllOf (" .. tostring(err) .. ")")
    if reg.hooks.pre and reg.hooks.post then
        reg.hooks.pre()
        reg.hooks.post()
        local poll
        for _, l in ipairs(reg.loops) do if l.ms == 1000 then poll = l.cb end end
        local pok, perr = pcall(poll)
        check(pok, "snapshot handles non-table FindAllOf result without error")
        check(contains_line(logs, "OPENVIEWS managers=0 readable=0 pda=") and
            contains_line(logs, "error=unexpected result"),
            "unexpected FindAllOf result converted to safe error string")
    else
        check(false, "hooks captured in odd FindAllOf test")
    end
end

print("== Test 6: 1.2 thin Lua main.lua only invokes PDABootstrap and bridges native commands ==")
do
    local thin = root .. "/source/native/ue4ss_main.lua"
    local calls = {}
    local env, logs = new_env(false, nil)
    env.require = function(name) calls[#calls + 1] = name; return true end
    local invokes = {}
    local loaded_paths = {}
    env.debug = { getinfo = function() return { source = "@C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua" } end }
    env.package = {
        loadlib = function(path, symbol)
            loaded_paths[#loaded_paths + 1] = path
            if symbol:match("^PDA_LuaShadow") then
                return function()
                    invokes[symbol] = (invokes[symbol] or 0) + 1
                end
            end
            return nil, "missing symbol"
        end,
    }
    local commands = {}
    env.RegisterConsoleCommandHandler = function(name, cb) commands[name] = cb; return true end
    local chunk, cerr = loadfile(thin, "t", env)
    check(chunk ~= nil, "thin main.lua loads (" .. tostring(cerr) .. ")")
    if chunk then
        local ok, err = pcall(chunk)
        check(ok, "thin main.lua runs without Lua error (" .. tostring(err) .. ")")
        check(#calls == 1 and calls[1] == "PDABootstrap", "thin main.lua requires PDABootstrap once")
        check(#loaded_paths == 3 and loaded_paths[1] == "C:/Game/Stalker2/Binaries/Win64\\PDANativeCore.dll",
            "thin main.lua loads core only from absolute script-relative Win64 path")
        check(contains_line(logs, "Native bootstrap invoked (not a readiness check)"),
            "thin main.lua logs bootstrap invocation without claiming readiness")
        check(not contains_line(logs, "LoopAsync"), "thin main.lua has no Lua loop logic")
        check(type(commands.PDAShadowTest) == "function", "thin main.lua registers PDAShadowTest bridge")
        check(type(commands.PDAShadowTest5) == "function", "thin main.lua registers PDAShadowTest5 bridge")
        check(type(commands.PDAShadowAbort) == "function", "thin main.lua registers PDAShadowAbort bridge")
        local cok, cres = pcall(commands.PDAShadowTest)
        check(cok and cres == true and invokes.PDA_LuaShadowTest3 == 1,
            "PDAShadowTest bridge calls native export and returns true")
        cok, cres = pcall(commands.PDAShadowTest5)
        check(cok and cres == true and invokes.PDA_LuaShadowTest5 == 1,
            "PDAShadowTest5 bridge calls native export and returns true")
        cok, cres = pcall(commands.PDAShadowAbort)
        check(cok and cres == true and invokes.PDA_LuaShadowAbort == 1,
            "PDAShadowAbort bridge calls native export and returns true")
        check(contains_line(logs, "Native console command bridged: PDAShadowAbort"),
            "thin main.lua logs bridged command name")
    end

    -- Relative/logical source path: derive absolute core path from the already
    -- resolved PDABootstrap.dll location in UE4SS package.cpath (never bare DLL search).
    local env_cpath, logs_cpath = new_env(false, nil)
    env_cpath.require = function() return true end
    env_cpath.debug = { getinfo = function() return { source = "@PDALifecycleProbe/Scripts/main.lua" } end }
    local cpath_loaded = {}
    local cpath_invokes = {}
    env_cpath.package = {
        cpath = ";C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/?.dll",
        searchpath = function(name, path)
            if name == "PDABootstrap" then
                return "C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDABootstrap.dll"
            end
            return nil
        end,
        loadlib = function(path, symbol)
            cpath_loaded[#cpath_loaded + 1] = path
            if symbol:match("^PDA_LuaShadow") then
                return function() cpath_invokes[symbol] = (cpath_invokes[symbol] or 0) + 1; return 0 end
            end
            return nil, "missing symbol"
        end,
    }
    local reg_cpath = {}
    env_cpath.RegisterConsoleCommandHandler = function(name, cb) reg_cpath[name] = cb; return true end
    local chunk_cpath = assert(loadfile(thin, "t", env_cpath))
    local ok_cpath = pcall(chunk_cpath)
    check(ok_cpath and #cpath_loaded == 3 and cpath_loaded[1] == "C:/Game/Stalker2/Binaries/Win64\\PDANativeCore.dll",
        "thin main.lua resolves core path from PDABootstrap package.cpath when source is logical")
    local cok_cpath, cres_cpath = pcall(reg_cpath.PDAShadowTest)
    check(cok_cpath and cres_cpath == true and cpath_invokes.PDA_LuaShadowTest3 == 1,
        "thin main.lua cpath-resolved bridge invokes native export")

    -- Non-canonical resolved bootstrap path: must be rejected without any
    -- traversal fallback, bare DLL lookup or console bridge registration.
    local env_fb, logs_fb = new_env(false, nil)
    env_fb.require = function() return true end
    env_fb.debug = { getinfo = function() return { source = "@PDALifecycleProbe/Scripts/main.lua" } end }
    local fb_loaded = {}
    env_fb.package = {
        cpath = ";D:/CustomLayout/Anything/?.dll",
        searchpath = function(name, path)
            if name == "PDABootstrap" then
                return "D:/CustomLayout/Anything/PDABootstrap.dll"
            end
            return nil
        end,
        loadlib = function(path, symbol)
            fb_loaded[#fb_loaded + 1] = path
            return nil, "must not be called"
        end,
    }
    local reg_fb = {}
    env_fb.RegisterConsoleCommandHandler = function(name, cb) reg_fb[name] = cb; return true end
    local chunk_fb = assert(loadfile(thin, "t", env_fb))
    local ok_fb = pcall(chunk_fb)
    check(ok_fb and #fb_loaded == 0 and next(reg_fb) == nil,
        "thin main.lua rejects non-canonical bootstrap path without loading core or commands")
    check(contains_line(logs_fb, "Native core path unavailable"),
        "thin main.lua reports unavailable native core for non-canonical bootstrap path")

    -- Traversal inside a structure that otherwise resembles canonical layout
    -- must also be rejected (parent components are never normalized away).
    local env_trav, logs_trav = new_env(false, nil)
    env_trav.require = function() return true end
    env_trav.debug = { getinfo = function() return { source = "@PDALifecycleProbe/Scripts/main.lua" } end }
    local trav_loaded = 0
    env_trav.package = {
        cpath = ";C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/?.dll",
        searchpath = function(name, path)
            if name == "PDABootstrap" then
                return "C:/Game/Stalker2/Binaries/Win64/../Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDABootstrap.dll"
            end
            return nil
        end,
        loadlib = function(path, symbol)
            trav_loaded = trav_loaded + 1
            return nil, "must not be called"
        end,
    }
    local reg_trav = {}
    env_trav.RegisterConsoleCommandHandler = function(name, cb) reg_trav[name] = cb; return true end
    local chunk_trav = assert(loadfile(thin, "t", env_trav))
    local ok_trav = pcall(chunk_trav)
    check(ok_trav and trav_loaded == 0 and next(reg_trav) == nil,
        "thin main.lua rejects parent-directory traversal in resolved bootstrap path")
    check(contains_line(logs_trav, "Native core path unavailable"),
        "thin main.lua reports unavailable native core for traversal path")

    -- Dot component in the <mod> segment of an otherwise canonical path.
    local env_moddot, logs_moddot = new_env(false, nil)
    env_moddot.require = function() return true end
    env_moddot.debug = { getinfo = function() return { source = "@PDALifecycleProbe/Scripts/main.lua" } end }
    local moddot_loaded = 0
    env_moddot.package = {
        cpath = ";C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/../Scripts/?.dll",
        searchpath = function(name, path)
            if name == "PDABootstrap" then
                return "C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/../Scripts/PDABootstrap.dll"
            end
            return nil
        end,
        loadlib = function(path, symbol)
            moddot_loaded = moddot_loaded + 1
            return nil, "must not be called"
        end,
    }
    local reg_moddot = {}
    env_moddot.RegisterConsoleCommandHandler = function(name, cb) reg_moddot[name] = cb; return true end
    local chunk_moddot = assert(loadfile(thin, "t", env_moddot))
    local ok_moddot = pcall(chunk_moddot)
    check(ok_moddot and moddot_loaded == 0 and next(reg_moddot) == nil,
        "thin main.lua rejects '..' in <mod> segment of bootstrap path")
    check(contains_line(logs_moddot, "Native core path unavailable"),
        "thin main.lua reports unavailable native core for <mod>='..' path")

    -- Drive-relative path (C:foo without slash) is not an absolute Windows path.
    local env_drive, logs_drive = new_env(false, nil)
    env_drive.require = function() return true end
    env_drive.debug = { getinfo = function() return { source = "@PDALifecycleProbe/Scripts/main.lua" } end }
    local drive_loaded = 0
    env_drive.package = {
        cpath = ";C:Game/ue4ss/Mods/PDALifecycleProbe/Scripts/?.dll",
        searchpath = function(name, path)
            if name == "PDABootstrap" then
                return "C:Game/ue4ss/Mods/PDALifecycleProbe/Scripts/PDABootstrap.dll"
            end
            return nil
        end,
        loadlib = function(path, symbol)
            drive_loaded = drive_loaded + 1
            return nil, "must not be called"
        end,
    }
    local reg_drive = {}
    env_drive.RegisterConsoleCommandHandler = function(name, cb) reg_drive[name] = cb; return true end
    local chunk_drive = assert(loadfile(thin, "t", env_drive))
    local ok_drive = pcall(chunk_drive)
    check(ok_drive and drive_loaded == 0 and next(reg_drive) == nil,
        "thin main.lua rejects drive-relative bootstrap path")
    check(contains_line(logs_drive, "Native core path unavailable"),
        "thin main.lua reports unavailable native core for drive-relative path")

    -- Absolute direct source with a dot component is rejected even if cpath
    -- could resolve a canonical bootstrap (no fallback after absolute path).
    local env_directdot, logs_directdot = new_env(false, nil)
    env_directdot.require = function() return true end
    env_directdot.debug = { getinfo = function() return { source = "@C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/./main.lua" } end }
    local directdot_loaded = 0
    env_directdot.package = {
        cpath = ";C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/?.dll",
        searchpath = function(name, path)
            if name == "PDABootstrap" then
                return "C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/PDABootstrap.dll"
            end
            return nil
        end,
        loadlib = function(path, symbol)
            directdot_loaded = directdot_loaded + 1
            return nil, "must not be called"
        end,
    }
    local reg_directdot = {}
    env_directdot.RegisterConsoleCommandHandler = function(name, cb) reg_directdot[name] = cb; return true end
    local chunk_directdot = assert(loadfile(thin, "t", env_directdot))
    local ok_directdot = pcall(chunk_directdot)
    check(ok_directdot and directdot_loaded == 0 and next(reg_directdot) == nil,
        "thin main.lua rejects dot-component absolute script source without fallback")
    check(contains_line(logs_directdot, "Native core path unavailable"),
        "thin main.lua reports unavailable native core for dot-component script source")

    -- Unexpected script location: never fall back to bare DLL name search.
    local env_badpath, logs_badpath = new_env(false, nil)
    env_badpath.require = function() return true end
    env_badpath.debug = { getinfo = function() return { source = "@unexpected.lua" } end }
    local badpath_loads = 0
    env_badpath.package = { loadlib = function() badpath_loads = badpath_loads + 1; return function() end end }
    local reg_badpath = {}
    env_badpath.RegisterConsoleCommandHandler = function(name, cb) reg_badpath[name] = cb; return true end
    local chunk_badpath = assert(loadfile(thin, "t", env_badpath))
    local ok_badpath = pcall(chunk_badpath)
    check(ok_badpath and badpath_loads == 0 and next(reg_badpath) == nil,
        "thin main.lua refuses unexpected path and never loads bare DLL name")
    check(contains_line(logs_badpath, "Native core path unavailable"),
        "thin main.lua reports unavailable native core path")

    -- Missing console API: load succeeds and nothing is registered.
    local env_noapi, logs_noapi = new_env(false, nil)
    env_noapi.require = function() return true end
    env_noapi.package = { loadlib = function() return function() end end }
    local chunk_noapi = assert(loadfile(thin, "t", env_noapi))
    local ok_noapi = pcall(chunk_noapi)
    check(ok_noapi, "thin main.lua handles missing console API without error")
    check(contains_line(logs_noapi, "Native console bridge unavailable"),
        "thin main.lua reports unavailable console API")

    -- Missing native symbol: only remaining commands are registered, no error.
    local env_nosym, logs_nosym = new_env(false, nil)
    env_nosym.require = function() return true end
    env_nosym.debug = { getinfo = function() return { source = "@C:/Game/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua" } end }
    env_nosym.package = {
        loadlib = function(path, symbol)
            if symbol == "PDA_LuaShadowTest5" then return nil, "missing" end
            return function() end
        end,
    }
    local reg_nosym = {}
    env_nosym.RegisterConsoleCommandHandler = function(name, cb) reg_nosym[name] = cb; return true end
    local chunk_nosym = assert(loadfile(thin, "t", env_nosym))
    local ok_nosym = pcall(chunk_nosym)
    check(ok_nosym and reg_nosym.PDAShadowTest ~= nil and reg_nosym.PDAShadowTest5 == nil
        and reg_nosym.PDAShadowAbort ~= nil,
        "thin main.lua skips a missing native command symbol")
    check(contains_line(logs_nosym, "Native command symbol missing: PDA_LuaShadowTest5"),
        "thin main.lua logs missing native symbol")

    local env2, logs2 = new_env(false, nil)
    env2.require = function() error("missing PDABootstrap") end
    env2.package = { loadlib = function() return function() end end }
    local chunk2 = assert(loadfile(thin, "t", env2))
    local ok2 = pcall(chunk2)
    check(ok2, "thin main.lua handles missing bootstrap without Lua error")
    check(contains_line(logs2, "Native bootstrap load failed"), "thin main.lua reports missing bootstrap")
end

print(string.format("LUA TESTS: %d passed, %d failed", passed, failed))
if failed > 0 then os.exit(1) end
os.exit(0)
