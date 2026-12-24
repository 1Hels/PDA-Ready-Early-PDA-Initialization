# Отчёт итерации 22 — уникальный combo-маркер `PDAReadyComboMarker.pak` (test3), без конфликта с ESR Bridge

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный runtime-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492` (runtime-код не менялся)
**Новый test candidate:** тег/release `v1.2-alpha1-test3-3aca70d` → commit `88cc6961d5ae5e2ec61ea971d3c16ccba900550f` (CI [51593017312](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51593017312) success); release id `496143394`, https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test3-3aca70d
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **79/100 (79%)** — 2 балла B7 за упаковку/prerelease остаются приостановленными до подтверждения исправленной установки владельцем; веса не менялись
**Рекомендуемый уровень размышлений:** high

## 1. Запрос владельца

- Владелец увидел в Vortex безобидный конфликт одного файла между
  `PDA-Ready-1.2-Alpha1-UE4SS-test2.zip` и
  `ESR-ZoneRanking-Bridge-0.5.1-runtime.zip` и спросил, зачем нужен
  `.pak`-маркер, а затем попросил дать маркеру уникальное имя по названию мода.
- Причина конфликта: в test2 комбо-маркер назывался `VortexComboMarker.pak` —
  так же, как маркер `ESR-ZoneRanking-Bridge`; оба файла пустые (0 Б) и
  идентичные, но Vortex видит совпадение пути и показывает правило конфликта.
- Маркер не нужен игре/моду: он нужен только расширению Vortex Stalker 2, чтобы
  выбрать `stalker2heartofchornobyl-ue4sscombo` и сохранить `Stalker2/...`-пути
  (иначе `scripts`-установщик отбрасывает `PDANativeCore.dll`, PDAR-021).

## 2. Изменение

- `tools/package_native_vortex.py`: маркер переименован в уникальный
  `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б); проверка условий
  combo-установщика по-прежнему проходит (`.lua`/`Binaries` + `.pak` +
  `Stalker2`); runtime-файлы/хэши не менялись.
- Собран и опубликован **новый** prerelease `v1.2-alpha1-test3-3aca70d`
  (test candidate, not final release; release id `496143394`, `prerelease=true`,
  `draft=false`; старые test1/test2 сохранены как история):

| Файл | Размер | SHA256 |
|---|---:|---|
| `PDA-Ready-1.2-Alpha1-UE4SS-test3.zip` | 35 137 | `bd6e2d9fcc15399a03ce071f25e913eae68571a9470651971e339bfaa0d9b2b3` |
| `PDA-Ready-1.2-Alpha1-ASI-test3.zip` | 32 299 | `4527d62eb52186fd36e6991dcb3c6f4122a46800b5d9bf1f6d2820c91e8ea4fc` |
| `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` | 441 214 | `334331cd42a086d64d2cdc872be9772fac9f31080c7e33c6f6d6ae57b7a7a95b` |
| `SHA256SUMS.txt` | 400 | `361c419cd056fb9c57f94924353983e4598cdd4112ab7ee818ba3c95ada8bd95` |
| `THIRD_PARTY_NOTICES.md` | 1 687 | `eb552c810b43bb8c890cf626f8b4dcb1eeb397ad04a72f27db69cf02f0688a15` |

- Внутри runtime ZIP только `Stalker2/...`, ядро `PDANativeCore.dll` 60 928 Б
  `790a64ab…` одинаково в ASI/UE4SS; добавлен только пустой
  `PDAReadyComboMarker.pak`; `VortexComboMarker.pak` в test3 отсутствует
  (пересечения с ESR Bridge нет).
- Все 5 публичных URL проверены без авторизации: HTTP 200, размеры и SHA256
  совпали; страница релиза HTTP 200.
- Локальные/D-копии из публичных URL + `README.md` RU/EN + `.url`:
  `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha1-test3-3aca70d\` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test3-3aca70d\`;
  SHA256SUMS проверены. Папки/ассеты test1/test2 (`2bf5cd2` ранее) не изменялись.
- По логу Vortex test2 ранее установился корректно как
  `stalker2heartofchornobyl-ue4sscombo` (`instructions=6`) и развернул
  `PDANativeCore.dll` в GOG; test3 заменяет его ради устранения лишнего
  конфликта правила Vortex. Перед установкой test3 нужно удалить/отключить
  test1 и test2 в Vortex.

## 3. Статус и следующий шаг

- **PDAR-021:** исправление упаковки подтверждено для test2/test3 (combo-режим
  Vortex, публичные URL), но **не CLOSED** — требуется GOG-проверка владельцем
  (`PDA_DISCOVERY_BEGIN` → `PDA_DISCOVERY_OK` → `PDA_READY`/`PDA_PREWARM_OK`,
  без `CORE_LOAD`).
- **Баллы:** без изменений — **79/100 (79%)** (2 B7 приостановлены), B7 1/5;
  веса прежние; стадия 3/7, завершены 2/7. Стабильный релиз/Nexus не
  публиковались; ограничения/waiver прежние.
- **Следующий шаг:** владелец закрывает игру, удаляет/отключает в Vortex
  test1/test2, устанавливает `PDA-Ready-1.2-Alpha1-UE4SS-test3.zip` (или
  ASI-test3), выполняет Deploy и проверяет GOG 10–15 минут; прислать вердикт и
  `PDAReady.log`/`UE4SS.log` при необходимости.
