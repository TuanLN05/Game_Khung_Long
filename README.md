# Game_Khung_Long
Sử dụng ESP32 làm WebServer
# Cách chạy chương trình
cd Game_Khung_Long/Esp32_Docker_Ex1

- docker build -t game_khung_long:demo .
- docker run --rm -p 127.0.0.1:8080:80 game_khung_long:demo

Sau đó truy cập vào đường dẫn này để nạp firmware cho esp32: http://127.0.0.1:8080/