# Итерация 24 — тестовый prerelease 1.2 Alpha 2 test1 (build `cc53fc7`)

Дата: 2026-12-24
Стадия: 3/7 (завершены 2/7); прогресс **81/100 (81%)** — 2 балла B7 восстановлены
после закрытия PDAR-021 по решению владельца; веса не менялись; B7 3/5.
Рекомендуемый уровень размышлений: **высокий**.

## Решение владельца и основание

- Владелец согласился: принять D04-дельта-ревизию Alpha 2 для внутреннего
  тестирования с условиями; закрыть PDAR-021; после оставшихся доступных
  hidden-проверок подготовить тестовый prerelease Alpha 2 для видимого теста;
  PDAR-024/025 и P3 PDAR-027/028/029 оставить условиями до стабильного релиза.
- **PDAR-021 CLOSED** (Issue #4 закрыт, comment
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/4#issuecomment-8039214567):
  test3 подтверждён логами GOG и владельцем; 2 B7 восстановлены.
- **D04 Alpha 2** (`3aca70d..cc53fc7`, OFF-034, Qwen4 Max, PASS WITH CONDITIONS):
  отчёт принят владельцем для внутреннего теста; P3 PDAR-027/028/029 — OPEN,
  условия до stable. Отчёт:
  `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`.

## Дополнительные игровые проверки перед публикацией

- **G-202p PASS** (`cc53fc7`, UE4SS, GOG hidden ~100 модов, `-OpenPdaOnHud`):
  реальный КПК открыт после HUD до prewarm → `PDA_DIAG_OPENVIEWS count=2`,
  `AUTO_SKIP existing_pda controller=284828:82261`; prewarm/shadow не
  запускались, 0 ошибок/конфликтов/timeout, окружение/test3 восстановлены.
  Workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-185235`.
- **G-202q PASS** (`cc53fc7`, UE4SS, `Diagnostics=0`, `-IdleAfterDoneSec 20`):
  `cycle_done_idle` 107,6 с (84,1 от ready), полный цикл + 20 с idle после
  `PDA_SHADOW_DONE`; `PDA_CONTEXT_LOST`=0, `PDA_DIAG`=0/`PDA_PERF`=0, 0 ошибок/
  конфликтов/timeout, окружение/test3 восстановлены. Оговорка: D0-лог не
  содержит `scan=0`, отдельный CPU worker не измерялся. Workdir
  `pda_matrix_UE4SS_a1_s3_d0_20261224-185428`.
- **G-202r PASS** (`cc53fc7`, ASI, GOG hidden ~100 модов, `PDA_ADAPTER=ASI`):
  `cycle_done` 104,4 с (80,4 от ready), context stable 74,7 с, prewarm 235 мс,
  shadow 3000 мс, tick reject=0, 0 ошибок/конфликтов/timeout, окружение/test3
  восстановлены. Workdir `pda_matrix_ASI_a1_s3_d1_20261224-190449`.
- **G-202s INVALID/harness timing miss** (`cc53fc7`, hidden-попытка
  `PDA_SHADOW_SKIP real_open` в prewindow): P обработан после `SHADOW_BEGIN`,
  `PDA_SHADOW_SKIP` не появился, conflict=0, окружение/test3 восстановлены.
  Ветка `PDA_SHADOW_SKIP real_open` в prewindow игрой не упражнялась (host/CI
  покрытие); нужен видимый/ручной сценарий. Не product FAIL.
- Не выполнялись (остаются условиями/видимым тестом): Steam Alpha 2,
  D0+смена мира → `PDA_CONTEXT_LOST` → новый цикл, respawn/смена контроллера
  (R-07), GOG ASI-специфичные целевые сценарии.

## Публикация тестового кандидата

- **Runtime source SHA:** `cc53fc742aa80017a68f3f98fc503bbba4311280` (`cc53fc7`).
- **Release/tag commit:** `bb1022c94c34ee0f4d9908e3bc745d0ad3e27a40` (`bb1022c`,
  CI push 51623858338 success; runtime `cc53fc7` CI 51611611562/51611757583
  success).
- **Tag:** annotated `v1.2-alpha2-test1-cc53fc7` (tag object
  `a78e869868242d6379ab6dd0aa34fb90efccf5c9` → commit `bb1022c`).
- **GitHub Release:** id `496349027`, name «PDA Ready 1.2 Alpha 2 — TEST
  CANDIDATE 1 (build cc53fc7) — NOT FINAL RELEASE», `prerelease=true`,
  `draft=false`, URL:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
- **Ассеты (5):**
  - `PDA-Ready-1.2-Alpha2-ASI-test1.zip` 33 409 Б SHA256
    `099e8f33a84708f4fc9b2c0ec445a4b77dea23dbaa11b98630edd6c1d51bc03d`;
  - `PDA-Ready-1.2-Alpha2-UE4SS-test1.zip` 36 247 Б SHA256
    `616f75ba5992901edfe7fe87887736d4aec5ab020fea727a1a261aa53726dbb1`;
  - `PDA-Ready-1.2-Alpha2-Source-cc53fc7.zip` 506 270 Б SHA256
    `5f0a3a0854c62e2c26fab5c577fc45505933bfbfc4236e235cf4ad23fb563845`;
  - `SHA256SUMS.txt` 399 Б SHA256
    `e559f5384bcab49dd6216176d915d68628cbc2c122efdf4991b1d613f760e3ce`;
  - `THIRD_PARTY_NOTICES.md` 1 687 Б SHA256
    `eb552c810b43bb8c890cf626f8b4dcb1eeb397ad04a72f27db69cf02f0688a15`.
- **Проверка:** все 5 публичных URL без авторизации — HTTP 200, размеры и
  SHA256 совпали с локальными/CI; release page HTTP 200; runtime ZIP имеют
  корень только `Stalker2/`, уникальный пустой `PDAReadyComboMarker.pak`,
  байт-идентичное ядро `PDANativeCore.dll` 63 488 Б SHA256
  `6aeaf91fae80c32a024feb1bddb0def9b9ee825bf35f40eea0ae303430ff3831`;
  Source ZIP 94 записи, без логов/сборок/больших артефактов; старые test1/test2/
  test3 и их локальные/D-копии не изменялись.
- **Локальные/D-копии (12 файлов, ассеты+README+.url+SHA256SUMS+notices):**
  - `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha2-test1-cc53fc7\`
  - `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha2-test1-cc53fc7\`

## Статус

- **Сделано:** packaged/prerelease Alpha 2 test1 (не stable, не Nexus);
  D04 принят для внутреннего теста; PDAR-021 CLOSED; GOG hidden UE4SS/ASI
  базовые циклы, AUTO_SKIP и D0-idle PASS; документация/отчёт обновлены.
- **Остаётся:** видимый тест владельца Alpha 2 на GOG/Steam (вкладки/задержка/
  FPS/стабильность; PDAR-025 A/B); целевые сценарии D0+смена мира,
  `PDA_SHADOW_SKIP real_open` prewindow, respawn/смена контроллера, Steam
  Alpha 2; PDAR-022/023/026 не CLOSED до выполнения критериев/принятия;
  PDAR-024/025 и P3 PDAR-027/028/029 — условия до стабильного релиза.
- **Баллы:** 81/100 (81%), B7 3/5, стадия 3/7 (завершены 2/7); веса не
  менялись; стабильный релиз/Nexus не одобрены.
