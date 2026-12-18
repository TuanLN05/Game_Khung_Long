# Chạy trong Esp32_Docker_Ex1:
# docker build -t game_khung_long:demo .
# docker run --rm -p 127.0.0.1:8080:80 game_khung_long:demo

FROM python:3.11-slim-bookworm AS builder
RUN python -m pip install --no-cache-dir platformio==6.2.0
WORKDIR /project
COPY platformio.ini ./
RUN pio pkg install
COPY main.cpp ./
COPY app/ ./app/
COPY web/index.html ./web/index.html
RUN pio run -e esp32doit-devkit-v1

# Trình duyệt giao tiếp với ESP32 qua Web Serial.
FROM node:22-alpine AS flasher
WORKDIR /tools
RUN npm install --ignore-scripts --no-audit --no-fund esptool-js@0.7.1

FROM busybox:1.36 AS firmware
WORKDIR /www
COPY --from=builder /project/.pio/build/esp32doit-devkit-v1/*.bin ./
COPY --from=builder /root/.platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin ./
RUN md5sum *.bin > checksums.md5
RUN ln -s /www/firmware.bin /firmware.bin
COPY --from=flasher /tools/node_modules/esptool-js/bundle.js ./esptool.js
COPY --from=flasher /tools/node_modules/esptool-js/LICENSE ./licenses/esptool-js.txt
COPY --from=flasher /tools/node_modules/pako/LICENSE ./licenses/pako.txt
COPY --from=flasher /tools/node_modules/atob-lite/LICENSE.md ./licenses/atob-lite.txt
COPY web/installer.html ./index.html

EXPOSE 80
CMD ["httpd", "-f", "-p", "80", "-h", "/www"]
