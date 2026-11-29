## Собрать и запустить контейнер

```docker build -t greenhouse-builder .```

```docker run -it --rm -v "$(pwd):/project" greenhouse-builder```

## Cобрать образ системы:

```cd /work/buildroot-2026.08.2```

```make BR2_EXTERNAL=/project greenhouse_defconfig```

```make```

## Сохранить образ для Raspberry PI 4

```cp ./output/images/sdcard.img /project/```

## Подключение датчика температуры и сервопривода 

DHT11:
- VCC - 1 pin (3.3V)
- GND - 6 pin
- DATA - 11 pin (GPIO17)

MG90S: 
- VCC - 2 pin (5v)
- GND - 9 pin
- Signal - 12 pin (GPIO18)

## Программа

Читает температуру каждые 2 секунды.

- До 20°C - створка закрыта.
- От 20 до 30°C - открывается на 10% за каждый градус выше 20°C.
- От 30°C - полностью открыта.

Выводит температуру и процент открытия в консоль.
При ошибке чтения датчика сохраняет последнее положение.