-- PDA Shadow Open 1.1 RC1 | 1Hels | background-capable release candidate
-- One attempt per verified player controller identity; no retained UObject references.
local PREFIX = "[PDA-LIFE 1.1RC1] "
local function log(s) print(PREFIX .. s .. "\n") end
local function safe(f, ...)
    if type(f) ~= "function" then return nil end
    local ok, a = pcall(f, ...); if ok then return a end
    return nil
end
local function valid(o)
    return o ~= nil and safe(function() return o:IsValid() end) == true
end
local function full(o)
    if valid(o) then return safe(function() return o:GetFullName() end) or "?" end
    return "-"
end
local function live(o)
    if not valid(o) then return false end
    local n = full(o)
    if n == "?" or n:find("Default__",1,true) then return false end
    -- CDO, archetype, BeginDestroyed, FinishDestroyed
    return safe(function() return o:HasAnyFlags(0x18030) end) == false
end
local function id(o)
    if not valid(o) then return "-" end
    local a = safe(function() return o:GetAddress() end)
    return (type(a)=="number" and string.format("0x%X",a) or "?") .. " " .. full(o)
end
local function cls(o) return full(safe(function() return o:GetClass() end)) end
local function isPda(o) return live(o) and cls(o):match("[%.:]W_PDABookView_C$") ~= nil end
local function prop(o,k)
    if not live(o) then return nil end
    return safe(function() return o[k] end)
end
local function unwrap(x)
    local o=safe(function() return x:get() end)
    if valid(o) then return o end
    if valid(x) then return x end
    return nil
end
local function arr(o,k)
    local a=prop(o,k); local n=safe(function() return #a end)
    if type(n)~="number" or n<0 or n>64 then return nil end
    local out={}; for i=1,n do local v=unwrap(safe(function() return a[i] end)); if not valid(v) then return nil end; if live(v) then out[#out+1]=v end end
    return out
end
local function find(name)
    if type(FindAllOf)~="function" then return nil,"API missing" end
    local ok,a=pcall(FindAllOf,name)
    if not ok then return nil,tostring(a) end
    if a==nil then return {},nil end
    if type(a)~="table" or #a>128 then return nil,"unexpected result" end
    return a,nil
end
local function children(o)
    if not live(o) then return "unavailable" end
    local n=safe(function() return o:GetChildrenCount() end)
    if type(n)~="number" or n<0 then return "count unavailable" end
    local a={}; for i=0,math.min(n,128)-1 do
        local w=safe(function() return o:GetChildAt(i) end)
        local name=live(w) and (safe(function() return w:GetFName():ToString() end) or full(w)) or "?"
        local vis=live(w) and safe(function() return w:GetVisibility() end) or nil
        a[#a+1]=i..":"..name.."(vis="..tostring(vis)..")"
    end
    return tostring(n).." ["..table.concat(a,", ")..(n>128 and ", ..." or "").."]"
end
local function activePage(sw)
    if not live(sw) then return "unavailable" end
    local i=safe(function() return sw:GetActiveWidgetIndex() end)
    if type(i)~="number" or i<0 or i%1~=0 then return "index unavailable" end
    local n=safe(function() return sw:GetChildrenCount() end)
    if type(n)~="number" or i>=n then return "index="..i.." child unavailable" end
    local w=safe(function() return sw:GetChildAt(i) end)
    return "index="..i.." page="..(live(w) and (safe(function() return w:GetFName():ToString() end) or "?") or "?")
end
local previous={}; local snapshots=0; local stopped=false; local pending=nil
local function changed(key,value)
    if previous[key]~=value then previous[key]=value;log(key.." "..value) end
end
-- Native module. Status exports select supplied arguments by suffix length.
local warm=nil; local warmRequested=nil; local warming=false
local consumed={}; local consumedCount=0; local MAX_CONTEXTS=64
local mapEpoch=0; local mapReady=false; local mapPreSeen=false;local mapHooksOK=false
local STABLE_SAMPLES=12
-- Keep twelve independent observations and all original guards. Accelerate
-- only the preparation period after paired map hooks. A slow fallback remains.
local fastPrepare=false;local fastBudget=0
local FAST_PREPARE_MS=100;local FAST_PREPARE_TICKS=600
local function endFastPrepare(reason)
    if fastPrepare then fastPrepare=false;log("FAST_PREPARE_END "..reason.." epoch="..mapEpoch) end
end
local warmStableKey=nil;local warmStableCount=0;local travel=false;local warmArmed=false
local function loadWarm()
    if type(package)~="table" or type(package.loadlib)~="function" then log("PREWARM_NO_LOADLIB");return end
    local paths={}
    if type(debug)=="table" and type(debug.getinfo)=="function" then
        local info=safe(debug.getinfo,loadWarm,"S");local src=info and info.source
        if type(src)=="string" and src:sub(1,1)=="@" then local dir=src:sub(2):match("^(.*[/\\])");if dir then paths[#paths+1]=dir.."PDAWarm.dll" end end
    end
    paths[#paths+1]="Mods/PDALifecycleProbe/Scripts/PDAWarm.dll"
    paths[#paths+1]="ue4ss/Mods/PDALifecycleProbe/Scripts/PDAWarm.dll"
    for _,path in ipairs(paths) do
        local w={};local good=true
        for _,name in ipairs({"Verify","ProfileStatus","Arm","Begin","Commit"}) do
            w[name]=safe(package.loadlib,path,"PDAWarm"..name);if type(w[name])~="function" then good=false;break end
        end
        if good then
            for c in ("0123456789ABCDEF"):gmatch(".") do w[c]=safe(package.loadlib,path,"PDAWarmDigit"..c);if type(w[c])~="function" then good=false;break end end
        end
        if good then
            local ok,err=pcall(w.Verify)
            if ok then
                local got,status=pcall(w.ProfileStatus,"supported","unsupported")
                if not got or status~="supported" then
                    log("PROFILE_UNSUPPORTED: disabled; exact EXE profile required; see native log")
                    return
                end
                for _,name in ipairs({"ShadowStart3","ShadowStart5","ShadowStartAuto3","ShadowStartAuto5","ShadowPoll","ShadowAbort","ShadowStatus","ShadowFallback"}) do w[name]=safe(package.loadlib,path,"PDAWarm"..name) end
                warm=w;log("PREWARM_NATIVE_LOADED "..path.."; see native log for profile result");return end
            log("PREWARM_VERIFY_ERROR "..tostring(err))
        end
    end
    log("PREWARM_NATIVE_UNAVAILABLE")
end
local function address(o)
    local a=safe(function() return o:GetAddress() end)
    if type(a)~="number" or a<65536 or a>0x7fffffffffff or a%1~=0 then return nil end
    return a
end
local function prewarmContext(managers,pcs,allowUnreadableViews)
    local m,pc,pawn,mc,pcn=nil,nil,nil,0,0
    for _,x in ipairs(managers or {}) do if live(x) then mc=mc+1;m=x end end
    for _,x in ipairs(pcs or {}) do if live(x) then local p=prop(x,"Pawn");if live(p) then pcn=pcn+1;pc=x;pawn=p end end end
    if travel or mc~=1 or pcn~=1 then return nil,"travel_or_nonunique_context" end
    if cls(m)~="Class /Script/Stalker2.UIManagerEx" then return nil,"manager_class" end
    if not cls(pc):match("[%.:]BP_Stalker2PlayerContoller_C$") or not cls(pawn):match("[%.:]BP_Stalker2Character_C$") then return nil,"player_class" end
    local ma,ca,pa,wa=address(m),address(safe(function() return m:GetClass() end)),address(pc),address(pawn)
    if not ma or not ca or not pa or not wa then return nil,"invalid_address" end
    local av=arr(m,"OpenViews");if not av and not allowUnreadableViews then return nil,"openviews_unreadable" end
    local pdaOpen=false
    for _,v in ipairs(av or {}) do if isPda(v) then pdaOpen=true end end
    return {ma,ca,pa,wa,key=id(m).."|"..id(pc).."|"..id(pawn), controllerKey=id(pc),pdaOpen=pdaOpen}
end
-- Only use documented UE4SS APIs for asset loading. Never fabricate a soft
-- object pointer, patch the descriptor, pin objects or invoke the open delegate.
local PDA_ASSET="/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView"
local PDA_CLASS=PDA_ASSET.."_C"
local PDA_CLASS_FULL="WidgetBlueprintGeneratedClass "..PDA_CLASS
local function classLookup()
    if type(StaticFindObject)~="function" then return nil,"lookup_api_missing" end
    local ok,o=pcall(StaticFindObject,PDA_CLASS)
    if not ok then return nil,"lookup_error "..tostring(o) end
    if not valid(o) then return nil,"missing" end
    if full(o)~=PDA_CLASS_FULL or not address(o) or not live(o) then
        return nil,"unexpected_class "..id(o)
    end
    return id(o),"ready"
end
local function assetLoad(path,label)
    if type(LoadAsset)~="function" then log("ASSET_LOAD_UNAVAILABLE");return false end
    log("ASSET_LOAD_BEGIN "..label.." path="..path)
    local ok,o,found,loaded=pcall(LoadAsset,path)
    if not ok then log("ASSET_LOAD_ERROR "..label.." "..tostring(o));return false end
    -- Some UE4SS versions return an object plus two booleans; others return
    -- nothing. The subsequent exact lookup, not these values, is authoritative.
    log("ASSET_LOAD_RETURN "..label.." object="..(valid(o) and id(o) or "-").." found="..tostring(found).." loaded="..tostring(loaded))
    return true
end
-- Only auto-arm after a witnessed map transition and a stable, readable gameplay context.
-- A controller already observed with a PDA or consumed by any attempt is never retried.
local function consume(key,why)
    if consumed[key] or consumedCount>=MAX_CONTEXTS then return false end
    consumed[key]=why;consumedCount=consumedCount+1;return true
end
-- RC1: automatic, background-capable pre-initialization. No page count or mod-name gates.
-- Configuration is data, never executed. Only 3/5 second native windows are supported.
local autoShadow,shadowSeconds,diagnostics=false,3,false
local function readShadowConfig()
    local paths={}
    if type(debug)=="table" and type(debug.getinfo)=="function" then
        local info=safe(debug.getinfo,readShadowConfig,"S")
        local src=info and info.source
        local dir=type(src)=="string" and src:sub(1,1)=="@" and src:sub(2):match("^(.*[/\\])")
        if dir then paths[#paths+1]=dir.."ShadowConfig.txt" end
    end
    paths[#paths+1]="Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt"
    paths[#paths+1]="ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt"
    for _,path in ipairs(paths) do
        local f=safe(io.open,path,"r")
        if f then
            local contents=safe(function() return f:read(4096) end)
            local extra=safe(function() return f:read(1) end);safe(function() f:close() end)
            local a,d,diag,invalid=nil,nil,nil,false
            if type(contents)~="string" or extra then invalid=true else
                for line in contents:gmatch("[^\r\n]+") do
                    line=line:match("^%s*(.-)%s*$")
                    if line~="" and line:sub(1,1)~="#" then
                        local k,v=line:match("^(%w+)%s*=%s*(%d+)$")
                        if k=="AutoShadow" and a==nil and (v=="0" or v=="1") then a=v
                        elseif k=="ShadowSeconds" and d==nil and (v=="3" or v=="5") then d=tonumber(v)
                        elseif k=="Diagnostics" and diag==nil and (v=="0" or v=="1") then diag=v
                        else invalid=true end
                    end
                end
            end
            if invalid then autoShadow=false;log("SHADOW_CONFIG_INVALID auto disabled")
            else if a~=nil then autoShadow=a=="1" end;if d then shadowSeconds=d end;diagnostics=diag=="1" end
            break
        end
    end
    log("SHADOW_CONFIG auto="..tostring(autoShadow).." seconds="..shadowSeconds.." diagnostics="..tostring(diagnostics))
end
if type(io)=="table" and type(io.open)=="function" then readShadowConfig() else autoShadow=false;log("SHADOW_CONFIG_IO_UNAVAILABLE auto disabled") end
-- Native log is authoritative; Lua never treats a zero-result C export as success.
local shadowWarmView=nil; local shadowWarmContext=nil; local shadowWarmEpoch=nil
local shadowCandidate=nil; local shadowPending=nil; local shadowRun=nil; local shadowJob=nil;local shadowPollReady=false
local shadowSeenRealOpen=false; local shadowUsed=false
-- Read actual native state; pcall success alone does not mean success.
local function shadowStatus(r)
    local ok,state=pcall(warm.ShadowStatus,"conflict","active","waiting","idle")
    if not ok or (state~="conflict" and state~="active" and state~="waiting" and state~="idle") then
        changed("SHADOW_STATUS_ERROR",tostring(state));return nil
    end
    if r.state~=state then log("SHADOW_NATIVE_STATE "..state.." epoch="..r.epoch);r.state=state end
    if state=="idle" or state=="conflict" then
        if shadowRun==r then shadowRun=nil;shadowJob=nil end
        log("SHADOW_MONITOR_END native="..state.." polls="..r.polls.." orphan_requeues="..(r.orphanRequeues or 0))
    end
    return state
end
local function shadowAbortRun(r,label)
    r.cancelled=true
    local ok,err=pcall(warm.ShadowAbort)
    if not r.abortLogged then log(label.." returned="..tostring(ok)..(not ok and " "..tostring(err) or ""));r.abortLogged=true end
    shadowStatus(r)
end
local function shadowMapAbort()
    shadowPending=nil;shadowCandidate=nil;shadowWarmView=nil;shadowWarmContext=nil;shadowWarmEpoch=nil
    shadowSeenRealOpen=false;shadowUsed=false;shadowJob=nil
    if shadowRun then shadowAbortRun(shadowRun,"SHADOW_MAP_ABORT_REQUEST") end
end
-- Runs on the established game thread, independently of fast queue delivery.
local function shadowWatchdog()
    local r=shadowRun;if not r then return end
    local state=shadowStatus(r);if shadowRun~=r then return end
    if r.cancelled then shadowAbortRun(r,"SHADOW_CONTEXT_ABORT_REQUEST");return end
    if r.lastWatchPolls==r.polls then
        if not r.watchdog then log("SHADOW_WATCHDOG_FAST_POLL_STALLED epoch="..r.epoch);r.watchdog=true end
        -- Invalidate an orphaned queued callback. Old callback cannot touch new run.
        shadowJob=nil
        local ok,err=pcall(warm.ShadowFallback)
        if not ok then changed("SHADOW_WATCHDOG_ERROR",tostring(err)) end
        shadowStatus(r)
    else
        if r.watchdog then log("SHADOW_WATCHDOG_FAST_POLL_RESUMED epoch="..r.epoch);r.watchdog=false end
    end
    r.lastWatchPolls=r.polls
end
local function shadowTick(managers,pcs,present,views,opens,discoveryOK)
    -- While a native request is monitored, native guards own OpenViews validation.
    -- A temporary unreadable HUD member must not masquerade as a context change.
    local ctx=prewarmContext(managers,pcs,shadowRun~=nil)
    if not shadowRun and shadowWarmView and opens[shadowWarmView] then shadowSeenRealOpen=true end
    shadowCandidate=nil
    if shadowPollReady and mapHooksOK and mapReady and not travel and discoveryOK and ctx and #present==1 and not ctx.pdaOpen and not shadowRun and not shadowSeenRealOpen and not shadowUsed and shadowWarmView==present[1] and shadowWarmContext==ctx.key and shadowWarmEpoch==mapEpoch and warm and warm.ShadowStart3 and warm.ShadowStart5 and warm.ShadowStartAuto3 and warm.ShadowStartAuto5 and warm.ShadowPoll and warm.ShadowAbort and warm.ShadowStatus and warm.ShadowFallback then
        local v=views[present[1]]
        local owner=safe(function() return v:GetOwningPlayer() end)
        local sw,nav=prop(v,"Switcher"),prop(v,"NavigationPanel")
        if address(owner)==ctx[3] and live(sw) and live(prop(nav,"SlotContainer")) then
            shadowCandidate={key=ctx.key,view=present[1],epoch=mapEpoch}
        end
    end
    if shadowRun and ((ctx and ctx.key~=shadowRun.key) or shadowRun.epoch~=mapEpoch or travel) then
        shadowAbortRun(shadowRun,"SHADOW_CONTEXT_ABORT_REQUEST")
    end
    -- Native checks the real weak identity and registry. Temporary Lua discovery
    -- failures are not evidence of a changed context.
    if not shadowPending then
        if autoShadow and shadowCandidate then
            local c=shadowCandidate
            shadowPending={key=c.key,view=c.view,epoch=c.epoch,seconds=shadowSeconds,remaining=1,automatic=true}
            log("SHADOW_AUTO_QUEUED epoch="..c.epoch.." seconds="..shadowSeconds.." view="..c.view)
        end
        if not shadowPending then return end
    end
    local req=shadowPending
    if not shadowCandidate or req.key~=shadowCandidate.key or req.view~=shadowCandidate.view or req.epoch~=mapEpoch then
        shadowPending=nil;shadowUsed=true;log("SHADOW_CANCEL context_or_view_changed");return
    end
    req.remaining=req.remaining-1;if req.remaining>0 then return end
    shadowPending=nil;shadowUsed=true
    shadowRun={polls=0,lastWatchPolls=0,epoch=mapEpoch,view=req.view,key=req.key}
    log("SHADOW_REQUEST_START automatic="..tostring(req.automatic==true).." seconds="..req.seconds.." view="..req.view)
    local start=req.automatic and (req.seconds==5 and warm.ShadowStartAuto5 or warm.ShadowStartAuto3) or (req.seconds==5 and warm.ShadowStart5 or warm.ShadowStart3)
    local ok,err=pcall(start)
    log("SHADOW_REQUEST_RETURN returned="..tostring(ok)..(not ok and " "..tostring(err) or "").."; native log authoritative")
    if shadowRun then shadowStatus(shadowRun) end
end
local function shadowQueue(primary)
    if not shadowRun or shadowJob then return end
    local r=shadowRun;local job={};shadowJob=job
    local ok,err=pcall(ExecuteInGameThread,function()
        if shadowJob~=job then return end
        shadowJob=nil
        if shadowRun~=r then return end
        if r.cancelled then shadowAbortRun(r,"SHADOW_CONTEXT_ABORT_REQUEST");return end
        local good,why=pcall(warm.ShadowPoll);r.polls=r.polls+1
        if primary then r.primaryPolls=(r.primaryPolls or 0)+1 end
        if not good then log("SHADOW_POLL_ERROR "..tostring(why));shadowAbortRun(r,"SHADOW_POLL_ABORT_REQUEST")
        else shadowStatus(r) end
    end)
    if not ok then if shadowJob==job then shadowJob=nil end;log("SHADOW_POLL_QUEUE_ERROR "..tostring(err)) end
end
-- The existing burst timer is a second fast service source, only when primary
-- polling stops advancing. It does not create concurrent jobs.
local function shadowBackup()
    local r=shadowRun;if not r then return end
    if r.backupPolls==(r.primaryPolls or 0) then r.backupMiss=(r.backupMiss or 0)+1
    else r.backupPolls=r.primaryPolls or 0;r.backupMiss=0 end
    -- Recover a queued callback that never executes, without allowing an old
    -- closure to poll a new run. Only replace after repeated observations of
    -- the SAME token. The original 1s watchdog is still the fail-safe.
    if shadowJob and shadowJob==r.backupJob then r.backupJobTicks=(r.backupJobTicks or 0)+1
    else r.backupJob=shadowJob;r.backupJobTicks=0 end
    if r.backupMiss>=4 then
        if shadowJob and r.backupJobTicks>=4 then
            shadowJob=nil;r.backupJob=nil;r.backupJobTicks=0
            r.orphanRequeues=(r.orphanRequeues or 0)+1
            if diagnostics or r.orphanRequeues==1 or r.orphanRequeues%100==0 then
                log("SHADOW_BACKUP_REQUEUE_ORPHAN epoch="..r.epoch.." total="..r.orphanRequeues)
            end
        end
        shadowQueue()
    end
end
local function shadowCommand(seconds)
    return function(...)
        if not shadowCandidate or shadowPending or shadowRun or shadowUsed then log("SHADOW_REFUSE_LUA no eligible closed prewarmed view; wait or reload");return true end
        local c=shadowCandidate
        shadowPending={key=c.key,view=c.view,epoch=c.epoch,seconds=seconds,remaining=3}
        log("SHADOW_QUEUED seconds="..seconds.."; close console and DO NOT open any UI until test ends")
        return true
    end
end
local function registerShadowCommands()
    if type(RegisterConsoleCommandHandler)~="function" then log("SHADOW_CONSOLE_UNAVAILABLE");return end
    for _,v in ipairs({{"PDAShadowTest",3},{"PDAShadowTest5",5}}) do
        local ok,err=pcall(RegisterConsoleCommandHandler,v[1],shadowCommand(v[2]));log("SHADOW_COMMAND "..v[1].." registered="..tostring(ok)..(not ok and " "..tostring(err) or ""))
    end
    local ok,err=pcall(RegisterConsoleCommandHandler,"PDAShadowAbort",function(...)
        shadowPending=nil
        if shadowWarmView then shadowUsed=true end
        if shadowRun and warm and warm.ShadowAbort then
            shadowRun.cancelled=true
            local r=shadowRun
            local ok2,err2=pcall(ExecuteInGameThread,function() if shadowRun~=r then return end;shadowAbortRun(r,"SHADOW_MANUAL_ABORT_REQUEST") end)
            if not ok2 then log("SHADOW_ABORT_QUEUE_ERROR "..tostring(err2)) end
        end
        return true
    end);log("SHADOW_COMMAND PDAShadowAbort registered="..tostring(ok)..(not ok and " "..tostring(err) or ""))
end

local function prewarmTick(managers,pcs,discoveryOK,viewCount,fast)
    local ctx,reason=prewarmContext(managers,pcs)
    local key=ctx and ctx.key or nil
    local eligible=mapHooksOK and mapReady and not travel and discoveryOK and ctx~=nil and viewCount==0 and not ctx.pdaOpen
    if ctx and discoveryOK and (viewCount~=0 or ctx.pdaOpen) and mapReady and not travel then
        if consume(ctx.controllerKey,"existing_pda") then log("AUTO_SKIP existing_pda controller="..ctx.controllerKey) end
    end
    if fastPrepare and ctx and consumed[ctx.controllerKey] and not warmRequested and
       (not shadowWarmView or not autoShadow or shadowUsed or shadowSeenRealOpen or shadowWarmContext~=ctx.key) then
        endFastPrepare("context_consumed")
    end
    if eligible and key==warmStableKey then warmStableCount=math.min(warmStableCount+1,STABLE_SAMPLES)
    else warmStableKey=eligible and key or nil;warmStableCount=eligible and 1 or 0 end
    if warm and not warmArmed and warmStableCount>=5 then
        local ok,err=pcall(warm.Arm);warmArmed=ok;log("PREWARM_ARM_REQUEST returned="..tostring(ok)..(not ok and " "..tostring(err) or ""))
    end
    if warmRequested and (not eligible or warmRequested.key~=key or warmRequested.epoch~=mapEpoch or warmStableCount<STABLE_SAMPLES) then
        warmRequested=nil;log("PREWARM_CANCEL "..tostring(reason or "context_changed_or_pda_exists_or_not_ready"));return
    end
    if not warmRequested then
        if not eligible or not warm or not warmArmed or warmStableCount<STABLE_SAMPLES then return end
        if not consume(ctx.controllerKey,"queued") then return end
        warmRequested={key=key,epoch=mapEpoch,remaining=1,stage="initial",fast=fast==true}
        log("AUTO_QUEUED epoch="..mapEpoch.." stable="..warmStableCount.." controller="..ctx.controllerKey)
        return
    end
    local req=warmRequested
    req.remaining=req.remaining-1
    if req.remaining>0 then return end
    local classKey,status=classLookup()
    log("ASSET_CLASS_CHECK stage="..req.stage.." status="..status.." class="..tostring(classKey))
    if not classKey and status~="missing" then
        warmRequested=nil;log("PREWARM_CANCEL class_lookup_failed");return
    end
    if req.stage=="initial" then
        -- Controller was consumed at queue time, including failed attempts.
        if classKey then
            req.stage="verified";req.classKey=classKey;return
        end
        req.stage="class_path"
        if not assetLoad(PDA_CLASS,"generated_class") then
            warmRequested=nil;log("PREWARM_CANCEL asset_load_failed")
        end
        return
    end
    -- A successful synchronous LoadAsset may precede visibility in the
    -- reflected class registry. Fast checks must not exhaust the old two
    -- load attempts in consecutive 100ms ticks. Never retain the object.
    if req.fast and not classKey and (req.stage=="class_path" or req.stage=="asset_path") then
        req.missingChecks=(req.missingChecks or 0)+1
        local maxChecks=req.stage=="class_path" and 5 or 20
        if req.missingChecks<maxChecks then return end
    end
    if req.stage=="class_path" and not classKey then
        req.stage="asset_path";req.missingChecks=0
        if not assetLoad(PDA_ASSET,"blueprint_asset") then
            warmRequested=nil;log("PREWARM_CANCEL asset_load_failed")
        end
        return
    end
    if not classKey or (req.classKey and req.classKey~=classKey) then
        warmRequested=nil;log("PREWARM_CANCEL class_unavailable_or_changed");return
    end
    -- The current snapshot is a separate game-thread job after the loading
    -- operation. Context, open views and discovery have been reacquired above.
    -- No Lua UObject references survive between jobs.
    if warmRequested~=req or travel or req.epoch~=mapEpoch then return end
    log("ASSET_CLASS_CONFIRMED "..classKey)
    warmRequested=nil;warming=true
    shadowWarmContext=ctx.key;shadowWarmEpoch=mapEpoch;shadowWarmView=nil;shadowSeenRealOpen=false;shadowUsed=false
    log("PREWARM_CALL_REQUEST manager="..string.format("0x%X",ctx[1]).." player="..string.format("0x%X",ctx[3]))
    local ok,err=pcall(function()
        warm.Begin()
        for i=1,4 do for c in string.format("%016X",ctx[i]):gmatch(".") do warm[c]() end end
        warm.Commit()
    end)
    warming=false
    log("PREWARM_CALL_REQUEST_END returned="..tostring(ok)..(not ok and " "..tostring(err) or "").."; native log is authoritative")
end

-- Bounded high-resolution burst. Store strings only; reacquire on game thread.
local burst=nil; local burstPending=false; local generation=0
local function inspectBurst(b)
    local a,err=find("W_PDABookView_C")
    local v=nil
    for _,x in ipairs(a or {}) do if isPda(x) and id(x)==b.key then v=x;break end end
    if not v then log("BURST_SAMPLE gen="..b.gen.." seq="..b.seq.." found=0"..(err and " error="..err or ""));return end
    local tree,nav,sw=prop(v,"WidgetTree"),prop(v,"NavigationPanel"),prop(v,"Switcher")
    local root,slot=prop(tree,"RootWidget"),prop(nav,"SlotContainer")
    local pages,buttons=children(sw),children(slot)
    local owner=safe(function() return v:GetOwningPlayer() end)
    local state=" owner="..id(owner).." tree="..id(tree).." root="..id(root).." nav="..id(nav).." switcher="..id(sw).." slot="..id(slot)
    local managers=find("UIManagerEx");local open,readable,count=false,0,0
    for _,m in ipairs(managers or {}) do if live(m) then
        count=count+1;local av=arr(m,"OpenViews")
        if av then readable=readable+1;for _,p in ipairs(av) do if id(p)==b.key then open=true end end end
    end end
    local os=open and "true" or (readable==0 or readable~=count) and "unknown" or "false"
    log("BURST_SAMPLE gen="..b.gen.." seq="..b.seq.." found=1 open="..os.." active="..activePage(sw).." pages="..pages.." buttons="..buttons)
    if state~=b.last then log("BURST_COMPONENTS gen="..b.gen.." seq="..b.seq..state);b.last=state end
end
local function burstQueue()
    if burstPending or not burst then return end
    local b=burst
    burstPending=true
    local ok,err=pcall(ExecuteInGameThread,function()
        if burst==b then
            b.seq=b.seq+1
            local good,why=pcall(inspectBurst,b)
            if not good then log("BURST_ERROR gen="..b.gen.." "..tostring(why)) end
            if b.seq>=24 then log("BURST_END gen="..b.gen.." samples="..b.seq);burst=nil end
        end
        burstPending=false
    end)
    if not ok then burstPending=false;log("BURST_QUEUE_ERROR "..tostring(err));burst=nil end
end
local function startBurst(key)
    generation=generation+1
    burst={key=key,gen=generation,seq=0}
    log("BURST_START gen="..generation.." target="..key)
    -- Do not dereference a constructing widget here. Timer queues first sample.
end

local settledKey=nil
local function snapshot(fast)
    snapshots=snapshots+1
    -- The 1s watchdog must not run at the 100ms preparation cadence.
    if not fast then shadowWatchdog() end
    if not diagnostics and (travel or not mapReady or not mapHooksOK) and not shadowRun then return end
    local managers,e=find("UIManagerEx"); local opens={};local mcount,readable=0,0
    for _,m in ipairs(managers or {}) do if live(m) then
        mcount=mcount+1; local a=arr(m,"OpenViews")
        if a then readable=readable+1; for _,v in ipairs(a) do if isPda(v) then opens[id(v)]=true end end end
    end end
    local keys={}; for k in pairs(opens) do keys[#keys+1]=k end;table.sort(keys)
    changed("OPENVIEWS", "managers="..mcount.." readable="..readable.." pda="..table.concat(keys," | ")..(e and " error="..e or ""))
    local pcs,pe=find("PlayerController"); local players={}
    for _,pc in ipairs(pcs or {}) do if live(pc) then local pawn=prop(pc,"Pawn");if live(pawn) then players[#players+1]=id(pc).." pawn="..id(pawn) end end end
    table.sort(players);changed("PLAYER_CONTEXT",#players.." "..table.concat(players," | ")..(pe and " error="..pe or ""))
    if not diagnostics and settledKey and not shadowRun and not shadowPending and not warmRequested and not fastPrepare then
        local ctx=not e and not pe and prewarmContext(managers,pcs)
        if ctx and ctx.key==settledKey then return end
        settledKey=nil
    end
    local a,ea=find("W_PDABookView_C"); local b,eb=find("PDAView");local views={};local rejected={}
    for _,list in ipairs({a or {},b or {}}) do for _,v in ipairs(list) do
        if isPda(v) then views[id(v)]=v
        elseif diagnostics and valid(v) then rejected[id(v)] = "class="..cls(v).." blockedFlags="..tostring(safe(function() return v:HasAnyFlags(0x18030) end)) end
    end end
    if diagnostics then
        local rejs={};for k,why in pairs(rejected) do rejs[#rejs+1]=k.." "..why end;table.sort(rejs)
        changed("PDA_FILTERED", table.concat(rejs," | "))
    end
    local present={};for k in pairs(views) do present[#present+1]=k end;table.sort(present)
    changed("PDA_DISCOVERY", "concrete="..(a and #a or "unavailable").." base="..(b and #b or "unavailable").." live="..#present.." "..table.concat(present," | ")..(ea and " concrete_error="..ea or "")..(eb and " base_error="..eb or ""))
    if diagnostics then
    local seen={}
    for _,k in ipairs(present) do
        local v=views[k];seen[k]=true
        local tree,nav,sw=prop(v,"WidgetTree"),prop(v,"NavigationPanel"),prop(v,"Switcher")
        local slot=prop(nav,"SlotContainer");local root=prop(tree,"RootWidget")
        local owner=safe(function() return v:GetOwningPlayer() end)
        local state="view="..k.." open="..(opens[k] and "true" or (readable==0 or readable~=mcount) and "unknown" or "false").." owningPlayer="..id(owner).." tree="..id(tree).." root="..id(root).." nav="..id(nav).." switcher="..id(sw).." slot="..id(slot)
        changed("VIEW:"..k,state)
        changed("PAGES:"..k,children(sw));changed("BUTTONS:"..k,children(slot))
        if opens[k] then changed("ACTIVE_PAGE:"..k,activePage(sw)) else previous["ACTIVE_PAGE:"..k]=nil end
    end
    -- Absence from search is not proof of destruction. Log transitions only.
    for k in pairs(previous) do
        local prefix=k:match("^(VIEW:)") or k:match("^(PAGES:)") or k:match("^(BUTTONS:)") or k:match("^(ACTIVE_PAGE:)")
        if prefix and not seen[k:sub(#prefix+1)] then previous[k]=nil end
    end
    end
    shadowTick(managers,pcs,present,views,opens,not e and not pe and not ea and not eb)
    prewarmTick(managers,pcs,not e and not pe and not ea and not eb,#present,fast)
    if shadowUsed or shadowRun or shadowSeenRealOpen then endFastPrepare("shadow_dispatched_or_real_open") end
    if not diagnostics and not shadowRun and not shadowPending and not warmRequested and not fastPrepare and (shadowUsed or shadowSeenRealOpen) then
        local ctx=not e and not pe and not ea and not eb and prewarmContext(managers,pcs)
        if ctx and ctx.key==shadowWarmContext and shadowWarmEpoch==mapEpoch then settledKey=ctx.key;log("IDLE_LIGHTWEIGHT epoch="..mapEpoch) end
    end
    if diagnostics and snapshots%15==1 then log("HEARTBEAT snapshot="..snapshots.." live="..#present) end
end
local function queue(fast)
    if stopped or (fast and not fastPrepare) then return end
    -- Optional diagnostic sampling must not delay auto preparation of a fully validated
    -- prewarmed view. Do not start from the constructor callback itself.
    if burst and not shadowRun and not (autoShadow and shadowWarmView and not shadowUsed) then return end
    if pending then
        if fast or pending.running then return end
        -- A slow tick can supersede an orphaned fast/slow snapshot job. The
        -- token prevents a delayed old closure from running or clearing it.
        pending=nil;log("SNAPSHOT_REQUEUE_ORPHAN epoch="..mapEpoch)
    end
    local job={epoch=mapEpoch};pending=job
    local ok,err=pcall(ExecuteInGameThread,function()
        if pending~=job then return end
        if job.epoch~=mapEpoch then pending=nil;return end
        job.running=true
        local success,why=pcall(snapshot,fast)
        if pending==job then pending=nil end
        if not success then changed("SNAPSHOT_ERROR",tostring(why)) end
    end)
    if not ok then if pending==job then pending=nil end;changed("QUEUE_ERROR",tostring(err)) end
end
local function fastPrepareTick()
    if not fastPrepare then return end
    if travel or not mapReady or not mapHooksOK then endFastPrepare("map_not_ready");return end
    if fastBudget<=0 then endFastPrepare("budget_exhausted_slow_fallback");return end
    fastBudget=fastBudget-1;queue(true)
end
loadWarm()
if not warm then log("DISABLED no verified native profile");return end
-- Exact native class path observed in supplied FactionMatrix library.
-- Notification may be deferred by UE4SS; timestamp is observation, not exact allocation.
if type(NotifyOnNewObject)=="function" then
    local ok,err=pcall(NotifyOnNewObject,"/Script/Stalker2.PDAView",function(o)
        local good,why=pcall(function()
            local key=id(o);if diagnostics then log("NEW_OBJECT_CALLBACK "..key.." class="..cls(o)) end
            if isPda(o) then
                if warming then shadowWarmView=key;log("PREWARM_NEW_OBJECT "..key) end
                if diagnostics then startBurst(key) end
            end
        end)
        if not good then changed("NEW_CALLBACK_ERROR",tostring(why)) end
    end)
    log("NOTIFY_REGISTER "..tostring(ok)..(not ok and " "..tostring(err) or ""))
else log("NOTIFY_UNAVAILABLE") end
local function mapHook(api,label)
    if type(api)~="function" then log(label.."_UNAVAILABLE");return false end
    local ok,err=pcall(api,function(...)
        travel=(label=="LOADMAP_PRE");warmStableKey=nil;warmStableCount=0
        endFastPrepare("map_event");pending=nil;settledKey=nil
        if travel then shadowMapAbort();mapEpoch=mapEpoch+1;mapPreSeen=true;mapReady=false;burst=nil
        else
            mapReady=mapPreSeen;mapPreSeen=false
            if mapReady and warm then fastPrepare=true;fastBudget=FAST_PREPARE_TICKS;log("FAST_PREPARE_BEGIN epoch="..mapEpoch.." interval_ms="..FAST_PREPARE_MS) end
        end
        if warmRequested then warmRequested=nil;log("PREWARM_CANCEL map_event") end
        log(label.." (map event; not necessarily save event)")
    end)
    log(label.."_REGISTER "..tostring(ok)..(not ok and " "..tostring(err) or ""));return ok
end
local preOK=mapHook(RegisterLoadMapPreHook,"LOADMAP_PRE")
local postOK=mapHook(RegisterLoadMapPostHook,"LOADMAP_POST")
mapHooksOK=preOK and postOK
if type(LoopAsync)=="function" and type(ExecuteInGameThread)=="function" then
    local ok,err=pcall(LoopAsync,1000,function() queue();return stopped end)
    log("POLL_REGISTER "..tostring(ok)..(not ok and " "..tostring(err) or ""))
else log("POLL_UNAVAILABLE") end
if type(LoopAsync)=="function" and type(ExecuteInGameThread)=="function" then
    local ok,err=pcall(LoopAsync,25,function() burstQueue();shadowBackup();return stopped end)
    log("BURST_POLL_REGISTER "..tostring(ok)..(not ok and " "..tostring(err) or ""))
end
if type(LoopAsync)=="function" and type(ExecuteInGameThread)=="function" then
    local ok,err=pcall(LoopAsync,20,function() shadowQueue(true);return stopped end)
    shadowPollReady=ok
    log("SHADOW_POLL_REGISTER "..tostring(ok)..(not ok and " "..tostring(err) or ""))
end
if type(LoopAsync)=="function" and type(ExecuteInGameThread)=="function" then
    local ok,err=pcall(LoopAsync,FAST_PREPARE_MS,function() fastPrepareTick();return stopped end)
    log("FAST_PREPARE_REGISTER "..tostring(ok)..(not ok and " "..tostring(err) or ""))
end
registerShadowCommands()
log("START 1.1 RC1; exact verified EXE profile; fast preparation 100ms; native shadow guard retained; diagnostic page detail opt-in; lightweight idle lane; 20ms primary, 25ms backup, 1000ms watchdog")
