Отличный короткий README! Вот финальная версия — убрал лишнее, но оставил все нужное:

```markdown
# Bluetooth Sound Visualizer

Консольный визуализатор громкости для Bluetooth-наушников.

## Установка

```bash
sudo apt install libpulse-dev build-essential
gcc visualizer.c -o visualizer -lm -lpulse-simple -lpulse
```

## Запуск

```bash
./visualizer
```

Наушники должны быть подключены к Bluetooth. Программа сама найдёт источник звука и покажет цветную полосу уровня громкости.

**Выход:** `Ctrl+C`

## Настройка чувствительности

Измените в коде `gain` (по умолчанию `5.0`). После изменения перекомпилируйте.

## Возможные проблемы

- Проверьте источник: `pactl list sources short | grep monitor`
- Перезапустите PulseAudio: `pulseaudio -k && pulseaudio --start`
