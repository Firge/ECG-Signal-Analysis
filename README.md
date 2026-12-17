# ECG Studio

Сбор, просмотр и сравнение одноканального сигнала AD8232 с помощью M5Stick S3 или ESP32-C3 SuperMini. Плата передаёт отсчёты с номинальной частотой 250 Гц по Bluetooth, Wi-Fi или USB. Веб-интерфейс показывает график, записывает CSV и сравнивает записи с локальной базой.

## Подключение датчика

| AD8232 | M5Stick S3 (Hat2) | ESP32-C3 SuperMini |
| --- | --- | --- |
| OUTPUT | G1 | GPIO4 |
| 3.3V | 3V3 | 3V3 |
| GND | GND | GND |

LO+ и LO− не подключены: отрыв электродов программа не обнаруживает. Проверьте маркировку своей платы по [распиновке StickS3](https://docs.m5stack.com/en/core/StickS3) или [даташиту ESP32-C3](https://documentation.espressif.com/ESP32-C3_Datasheet_en.pdf).

**При подключении USB или зарядки снимите электроды с тела.** Для измерения отключите USB и используйте автономное питание. У SuperMini нет встроенного аккумулятора: вход `3V3` требует стабилизированных 3,3 В, литиевый аккумулятор напрямую к нему подключать нельзя. Прототип не сертифицирован и не предназначен для медицинской диагностики.

## Запуск приложения

Нужны Python 3.12+, Chrome и [uv](https://docs.astral.sh/uv/):

```sh
uv venv --python 3.12 .venv-analysis
uv pip install --python .venv-analysis/bin/python 'numpy>=2,<3' 'scipy>=1.12,<2' 'torch>=2.6,<3'
.venv-analysis/bin/python analysis_studio.py
```

Откройте `http://localhost:8766/?ble=1` и подключите `ECG-StickS3` или `ECG-C3` через кнопку Bluetooth. Порт приложения можно изменить аргументом `--listen 8768`.

Запись начинается и останавливается в браузере; на M5Stick также работает передняя кнопка. Данные хранятся во вкладке до скачивания или добавления в базу. CSV содержит номер отсчёта, время платы, относительное время и исходное 12-битное значение АЦП. Значения не откалиброваны в милливольтах. Время платы переполняется примерно через 71 минуту.

## База и сравнение

База по умолчанию — `~/ECG-Studio-Database`. Другую папку можно подключить на странице или указать при запуске через `--database /полный/путь`. В ней хранятся исходные CSV, признаки и `people.json`; для переноса копируйте папку целиком. Файлы не зашифрованы.

Для добавления записи выберите человека или создайте нового. Для сравнения нужна отдельная запись длительностью не менее 10 секунд. Результат — косинусное сходство, а не вероятность личности. Без проверенного порога приложение показывает кандидатов, но не определяет, есть ли человек в базе. Порог нужно подбирать отдельно для каждой модели и устройства на независимых записях. После смены модели порог очищается. Записи, обработанные другой моделью, пересчитываются из исходного CSV.

В разделе графиков можно выбрать запись из базы и наложить текущий сигнал, CSV или запись другого человека. Фильтры и сдвиг синего сигнала на ±2 секунды меняют только отображение; графики масштабируются независимо. Видимый интервал — 10 секунд.

## Модели

По умолчанию используется CNN сокомандника, обученная на Heartprint. Для неё нужны `ecg-demo-cnn/model.pt` и `training.json`. CNN обрабатывает сигнал на 250 Гц с фильтром 0,5–40 Гц и усредняет признаки четырёхсекундных окон. Архитектура соответствует [исследовательскому проекту](https://github.com/PerryThePlatipuse/signal_analysis_project/blob/main/ecg/neural.py).

Для модели [ECGFounder](https://huggingface.co/PKUDigitalHealth/ECGFounder) скачайте веса:

```sh
mkdir -p models
curl -L --fail -o models/ecgfounder-1lead.pth https://huggingface.co/PKUDigitalHealth/ECGFounder/resolve/6edba00d47b9600b04413d0cda4823309fe17002/1_lead_ECGFounder.pth
shasum -a 256 models/ecgfounder-1lead.pth
```

SHA-256: `f863a38897fb49a27fec7e44008ea3c7bdbd29c77fa4a02ecbb8c56df4f37603`. Загрузка — около 353 МиБ. ECGFounder использует 500 Гц, фильтр 1–30 Гц и десятисекундные окна. Адаптированная AAM-проекция для ECGFounder в проект не входит. Код модели и лицензия находятся в `vendor/ecgfounder/`.

Пульс — приблизительная оценка по последним восьми секундам. Фильтры графика не меняют CSV и могут изменять форму сигнала. Визуальное совпадение графиков не подтверждает личность; точность идентификации на используемом устройстве нужно проверять отдельно.

## Прошивка

Требуются Arduino CLI и ESP32 Arduino core 3.x. Для M5Stick также нужны M5Unified и M5GFX. Перед загрузкой проверьте порт и тип платы: прошивка заменяет установленную программу.

**ESP32-C3 SuperMini:**

```sh
arduino-cli compile --fqbn esp32:esp32:nologo_esp32c3_super_mini:PartitionScheme=huge_app,CDCOnBoot=cdc firmware/ECG_StickS3
arduino-cli upload -p /dev/cu.usbmodem2101 --fqbn esp32:esp32:nologo_esp32c3_super_mini:PartitionScheme=huge_app,CDCOnBoot=cdc firmware/ECG_StickS3
```

**M5Stick S3** с 8 МБ flash и octal PSRAM:

```sh
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PartitionScheme=default_8MB,PSRAM=opi,USBMode=hwcdc,CDCOnBoot=cdc firmware/ECG_StickS3
arduino-cli upload -p /dev/cu.usbmodem2101 --fqbn esp32:esp32:esp32s3:FlashSize=8M,PartitionScheme=default_8MB,PSRAM=opi,USBMode=hwcdc,CDCOnBoot=cdc firmware/ECG_StickS3
```

Для входа StickS3 в режим прошивки удерживайте кнопку питания при подключённом USB до мигания зелёного индикатора.

## Другие способы подключения

**Wi-Fi.** Подключитесь к точке доступа `ECG-StickS3` или `ECG-C3` и откройте `http://192.168.4.1`. Данные сети 2,4 ГГц можно сохранить на странице платы. Затем подключите ноутбук к той же сети и откройте LAN-адрес платы. Сети с изоляцией клиентов, WPA-Enterprise и captive portal могут не работать. Доступ по локальной сети не защищён HTTPS или авторизацией.

M5Stick показывает пароль точки доступа и LAN-адрес на экране. Для C3 откройте последовательный монитор при снятых электродах: `arduino-cli monitor -p /dev/cu.usbmodem2101 --config 115200`, отправьте `?` и найдите строки `INFO,AP` и `INFO,LAN`. Закройте монитор перед запуском USB-моста.

**USB.** При снятых электродах запустите `python3 usb_studio.py` и откройте `http://127.0.0.1:8765`. Порт можно указать аргументом `--port /dev/cu.usbmodem2101`. USB-режим предназначен для отладки и безопасного источника сигнала.

**Только Bluetooth без базы.** Запустите `python3 bluetooth_studio.py` и откройте `http://localhost:8766/?ble=1` в Chrome. BLE-передача не защищена на уровне приложения.

## Структура

- `analysis_studio.py` — локальный HTTP-сервер и операции с базой.
- `ecg_studio/` — обработка сигнала, модели и загрузка страницы прошивки.
- `studio_analysis.html`, `studio_analysis.js` — интерфейс базы и графиков.
- `firmware/ECG_StickS3/` — прошивка и общая страница для обеих плат.
- `usb_studio.py`, `bluetooth_studio.py` — отдельные мосты без анализа.
- `tests/` — проверки модели и базы.

Запуск проверок: `.venv-analysis/bin/python -m unittest discover -s tests -v`.
