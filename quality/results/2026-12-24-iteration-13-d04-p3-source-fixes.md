# Отчёт итерации 13 — исправление остаточных P3 D04 в исходниках нового dev-SHA

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Новый проверяемый dev-SHA:** `173ef9fb3a48edf0baf119f88a006dbf49e0a79b`
(коммиты `994e4a5d5a4994c3176fb946be76f0000d73a8c9`,
`a9b7de79a567752c6683150db44bc10fefc3dfdf`, `173ef9f`).
**Проверенный игровой runtime-артефакт:** `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`
(не изменялся; все прежние игровые доказательства относятся к нему).
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **78/100 (78%) — без изменения**; веса не менялись.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-009` (D04-остаток `PDAR-011/015/016`, без новых баллов),
`PDA-WI-007b` (Lua/negative-проверки, без новых баллов).

## 1. Постановка итерации

- **Ожидаемое поведение:** (1) диагностические строки лога пишутся в
  `PDAReady.log` атомарно целиком, без перемешивания фрагментов между
  worker/game/loader-потоками; (2) Lua-мост UE4SS загружает ядро только из
  канонической раскладки `...\ue4ss\Mods\<mod>\Scripts`, отклоняя
  неканонические/traversal-пути и никогда не используя голое имя DLL;
  (3) freestanding-сборка использует stack protector с self-contained
  проверкой cookie и случайной cookie на модуль.
- **Допустимые изменения:** `source/native/*`, `tests/lua/run_tests.lua`,
  `source/native/README.md`, `quality/*`, `quality/results/*`.
  Runtime-артефакты `2bf5cd2`, релизные теги/Release и игровые установки не
  изменялись.
- **Критерии проверки:** сборка и верификация PE в CI на точном SHA; зелёные
  host/Lua-тесты; проверка вставки SSP; проверка artifact layout/SHA256;
  Windows host-load smoke без падения; независимая D04-дельта-ревизия нового
  SHA и игровая проверка — отдельные незакрытые ворота.

## 2. Что сделано

### 2.1. `PDAR-015` — атомарная построчная запись лога (D04-05 / N-03)

- В `source/native/pda_core.c` добавлен per-thread буфер строки
  (`LOG_LINE_SLOTS=16`, `LOG_LINE_CAP=1024`, слоты выдаются по
  `GetCurrentThreadId` под коротким `log_slot_lock`).
- `log_raw` собирает фрагменты строки в слоте потока без удержания
  `log_lock`; на `\n` завершённая строка пишется **одним** `WriteFile` под
  `log_lock` (`log_write_line`).
- Переполнение буфера не приводит к частичной записи под локом: лишние байты
  отбрасываются до перевода строки (реальные строки существенно короче
  лимита). `names_ok` уже был переведён на атомики в `2bf5cd2`.
- **Проверка:** CI 89 host / 65 Lua / native verify PASS; Windows host-load
  smoke `173ef9f` создал `PDAReady.log` с корректными стартовыми строками;
  отсутствуют разрывы/перемешивание. Независимая ревизия и игровой прогон
  нового SHA — NOT RUN.

### 2.2. `PDAR-016` — канонический Lua fallback без traversal (D04-08 / дельта)

- В `source/native/ue4ss_main.lua` удалена ветка
  `Scripts\..\..\..\..\PDANativeCore.dll`; добавлены
  `has_parent_component`/`core_path_from_win64`.
- Принимается только каноническая раскладка
  `...\ue4ss\Mods\<mod>\Scripts\main.lua` (direct source) или
  `...\ue4ss\Mods\<mod>\Scripts\PDABootstrap.dll` (через
  `package.searchpath("PDABootstrap", package.cpath)`), после чего путь ядра
  строится как `<Win64>\PDANativeCore.dll`.
- Неканонические пути и любые компоненты `..` отклоняются до
  `package.loadlib`; голое имя DLL не используется; мост не регистрирует
  команды при отказе.
- В `tests/lua/run_tests.lua` две fallback-проверки заменены четырьмя
  negative-проверками (неканонический путь; отсутствие загрузки/регистрации +
  сообщение; traversal внутри канонически выглядящего префикса; сообщение).
- **Проверка:** CI **65 Lua passed, 0 failed**; ранее реальный UE4SS-мост
  проверялся на `2bf5cd2` (G-106e/G-106h) — на новый SHA игровой проверки
  ещё не было.

### 2.3. `PDAR-011` — stack protector и self-contained canary (D04-09)

- `source/native/build.sh`: вместо `-fno-stack-protector` включён
  `-fstack-protector-strong`; сборка `pda_security.c` — с
  `-fno-stack-protector`; добавлена сборка `pda_core.c` в ассемблер и
  проверка `grep` наличия обращений к `__security_cookie` и
  `__security_check_cookie` (CI успешно прошёл эти проверки).
- `source/native/win_support.s`: определены `__security_cookie` (стартовое
  значение) и `__security_check_cookie` (Win64 fastcall: cookie в RCX;
  сравнение с `__security_cookie`; при несовпадении `int 0x29` с кодом 2 —
  fail-fast).
- `source/native/pda_security.c`: `__security_init_cookie` смешивает
  `GetTickCount64`, PID/TID, `QueryPerformanceCounter`, адрес локальной
  переменной и адрес cookie; вызывается из `DllMain` каждого модуля
  (`PDANativeCore.dll`, `PDAReadyASI.asi`, `PDABootstrap.dll`) при
  `DLL_PROCESS_ATTACH` до запуска защищённого кода. `DllMain` помечен
  `__attribute__((no_stack_protector))`; функция инициализации также.
- `source/native/kernel32.def`: добавлен импорт `QueryPerformanceCounter`.
- **Проверка:** CI native build/verify PASS (все три DLL собраны, PE x64,
  exports/imports/layout корректны); Windows host-load smoke загрузил
  `PDANativeCore.dll`, `PDAReadyASI.asi`, `PDABootstrap.dll` без fastfail.
  Независимая ревизия реализации SSP и игровой прогон — NOT RUN.

## 3. CI, артефакты и локальные проверки

- **CI runs (success):**
  - [51540573270](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51540573270) — push `994e4a5`;
  - [51541002104](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51541002104) — push `a9b7de7`;
  - [51541357061](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51541357061) — push `173ef9f`: **89 host, 65 Lua, `NATIVE BUILD OK`, `NATIVE BUILD VERIFY: PASS`** (логи job'ов проверены через API);
  - [51541657978](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51541657978) — `workflow_dispatch` на `173ef9f`: success (Offline verify, Native build/verify, Package).
- **Внутренние CI-артефакты dispatch (не публичный релиз):**
  - ASI stage ZIP (Actions artifact): 33 107 Б, SHA256
    `d96775feebc0a29e7bf4fea4ff0874627edc682843c301fbe36b9b6d43877916`
    (artifact id 17749668562);
  - UE4SS stage ZIP (Actions artifact): 35 208 Б, SHA256
    `9707a6c6180b4be3d7feb5cc0025d66d9e4fb5a9af2e3b65afd9d156319df882`
    (artifact id 17750075910);
  - корень архивов — `Stalker2/`; `PDANativeCore.dll` 61 440 Б SHA256
    `53e20d4ae53c4a42ea06a6051963e21b7d95bfa5bd532036f03317425b519d14`
    (байт-идентичен в ASI и UE4SS);
    `PDAReadyASI.asi` 4 096 Б
    `f2aa6ea0bc6a9b14fabd08113ba0a8620f535184ae81bca8d62f80d3e46caa70`;
    `PDABootstrap.dll` 4 608 Б
    `f1f1ea849c1e61e229aa79b37ee634296d703aed812673ba9618ff2bdcfc84a3`;
    `main.lua` 3 714 Б
    `3f447e48254a9c0b625aa0f8fe366ecd93fae029efa5921079172c844b91fb02`.
- **Windows host-load smoke (не GAME-PASS):** изолированные временные копии
  файлов артефакта `173ef9f`, Python 3.15 ctypes (без запуска игры):
  - `PDANativeCore.dll`: загрузка OK; `PDA_Status()` до старта = 0;
    `PDA_StartWithEdition(2)` = 1; далее статус 3 (ожидаемый fail-closed вне
    игры: PE Python не подходит); создан `PDAReady.log` из 3 стартовых
    строк; процесс не завершился аварийно;
  - `PDAReadyASI.asi`: загрузка OK; `PDA_ADAPTER=ASI`, worker/лог созданы,
    процесс жив;
  - `PDABootstrap.dll`: загрузка OK, процесс жив;
  - событий Application Error / Windows Error Reporting для python нет.
  - Ограничение: это проверяет только DllMain/инициализацию cookie/старт
    worker/лог; игровая логика, shadow-цикл и совместимость с модами не
    проверялись. Игра, её сохранения, `mods.txt`, Steam/GOG-установки не
    затрагивались.

## 4. Статусы и что осталось

- `PDAR-011`, `PDAR-015`, `PDAR-016` — **FIXED-SOURCE; HOST-PASS (CI +
  Windows host-load); не CLOSED**. Для закрытия требуются:
  независимая D04-дельта-ревизия нового SHA (другим агентом/моделью, не
  участвовавшим в разработке) и реальная игровая проверка нового SHA
  (GOG/Steam, включая `AutoShadow`, `Diagnostics`, команды, soak).
- `PDAR-001` — **OPEN/P1** (исходный 101-модовый профиль ESR-076,
  собственный REPRO/root cause 1.1, Steam hidden/101-профиль/полная
  матрица/Steam soak — NOT RUN/BLOCKED). Новые исправления его не закрывают.
- `2bf5cd2` и его артефакты не менялись; игровые доказательства остаются
  привязанными к `2bf5cd2`. Новый dev-SHA **не** публиковался и **не**
  рекомендован как игровой кандидат до ревизии/игровых проверок.
- B7 остаётся 1/5; релизная упаковка RU/EN, prerelease/публичные URL,
  финальные ворота и явное одобрение владельца не выполнялись; публичный
  релиз/Nexus/prerelease не выпускались. Взвешенный прогресс — **78/100
  (78%)**, веса не менялись; стадия 3/7, полностью завершены 2/7.

## 5. Следующий шаг

1. Назначить независимую D04-дельта-ревизию изменений
   `2bf5cd2..173ef9f` (логика `PDAR-015`, Lua-путь `PDAR-016`, SSP/cookie
   `PDAR-011`); при замечаниях исправить и повторить CI.
2. После принятия ревизии — игровая проверка нового SHA на GOG 2.1.0 (и
   Steam 2.1.5 в применимом объёме) с matrix/negative/soak; только затем
   рассматривать новый runtime-кандидат.
3. Независимо от этого продолжать доступные проверки по PDAR-001 при
   появлении исходного 101-модового профиля/материалов ESR-076.
