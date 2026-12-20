# Khủng long băng rừng trên ESP32

Cần Docker Desktop đang chạy Linux containers, Chrome hoặc Edge trên máy tính, bo DOIT ESP32 DevKit V1 4 MB và cáp USB truyền dữ liệu.

## Chạy Docker

Giải nén, mở terminal trong thư mục `Esp32_Docker_Ex1` có `Dockerfile` và chạy lần lượt hai lệnh dưới đây. Lần build đầu tiên cần Internet để Docker tải công cụ biên dịch.

```sh
docker build -t game_khung_long:demo .
docker run --rm -p 127.0.0.1:8080:80 game_khung_long:demo
```

Giữ terminal mở và truy cập [trang nạp game](http://localhost:8080) trên cùng máy tính.

## Nạp và chơi

1. Cắm bo và đóng Serial Monitor. Bấm **Nạp game qua USB** rồi chọn cổng của ESP32. Thao tác này ghi đè chương trình cũ trên bo.
2. Thả BOOT nếu đang giữ và chờ trang nạp báo `ESP32 đã báo Ready`. Nếu trang xác nhận đã ghi đúng firmware nhưng chưa nhận được `Ready`, thả BOOT, nhấn rồi thả EN một lần và tìm Wi-Fi ở bước 3. Bạn có thể nhấn `Ctrl+C` trong terminal để dừng container sau khi trang nạp kiểm tra xong.
3. Kết nối Wi-Fi `Dino-ESP32` với mật khẩu `choikhunglong`. Mở [game trên ESP32](http://192.168.4.1).
4. Giữ BOOT 2 giây để bắt đầu, thả ra rồi nhấn mỗi lần cần nhảy. Khi va chạm, đợi LED D2 nháy xong rồi giữ BOOT 2 giây để chơi lại.

Các lần chơi sau chỉ cần cấp nguồn cho bo và thực hiện từ bước 3.
