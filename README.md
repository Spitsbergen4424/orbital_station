# Orbital Station

Консольная программа на C++17 - управление космической станцией. Модули, энергия, кислород, события, сохранение в файл.

## Сборка

```bash
cmake -S . -B build
cmake --build build
./build/orbital_station
```

На винде exe лежит в `build\Debug\` (или Release, смотря как собирали).

## Команды

Полный список выводит `help`. Основное:

- `build <тип> "<имя>"` - построить модуль (crew, medical, solar, reactor, biology, physics)
- `activate / deactivate <индекс>`
- `damage / repair <индекс>`
- `move <откуда> <куда>`
- `energy <индекс> <процент>`
- `research <индекс>`
- `status [индекс]`
- `save <файл>` / `load <файл>`
- `trigger event <solar_storm|meteor_shower|cargo_container|space_anomaly>`
- `set_logger <console|file|null> [файл]`, `set_format <text|json|csv>`
- `exit`

## Сохранение

Файл текстовый (UTF-8), первая строка `STATION_SAVE_V1`, в конце считается CRC32 по телу файла. При `load` файл сначала проверяется целиком, и только если всё ок - старая станция заменяется новой. Если файл битый, текущее состояние не трогается.

Остальное - в `REPORT.md`, `UML.md` и `TESTING.md`.
