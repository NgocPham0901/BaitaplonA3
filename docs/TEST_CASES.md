# Bảng ca kiểm thử — Chủ đề 3: Hóa đơn nước theo bậc thang và phí môi trường

- **Môi trường biên dịch:** `g++ -std=c++11 -Wall` (không cảnh báo)
- **Tệp dữ liệu đầu vào:** `khachhang.txt` (8 khách hàng: `SH01`, `SH02`, `SH03`, `HN01`, `HN02`, `KD01`, `SX01`, `SH04`)
- **Tổng kết:** 26/26 ca kiểm thử đạt (100%)

| Mã | Nội dung | Thao tác / Dữ liệu | Kết quả mong đợi (và thực tế) | Kết quả |
| :--- | :--- | :--- | :--- | :--- |
| TC01 | Bậc thang, trong bậc 1 | Hóa đơn `SH01` (8 m³) | Nước 48.000; phí MT 4.800; VAT 2.400; tổng 55.200 | Đạt |
| TC02 | Bậc thang, đúng ngưỡng 20 m³ | Hóa đơn `SH02` (20 m³) | Nước 135.000; phí MT 13.500; VAT 6.750; tổng 155.250 | Đạt |
| TC03 | Bậc thang, vượt ngưỡng | Hóa đơn `SH03` (35 m³) | Nước 270.000; phí MT 27.000; VAT 13.500; tổng 310.500 | Đạt |
| TC04 | Tiêu thụ bằng 0 | Hóa đơn `SH04` (0 m³) | Mọi khoản bằng 0; tổng 0 | Đạt |
| TC05 | Hộ nghèo, vượt bậc 1 | Hóa đơn `HN01` (12 m³) | Nước 75.000; ưu đãi 30.000; phí MT (5%) 2.250; VAT 2.250; tổng 49.500 | Đạt |
| TC06 | Hộ nghèo, dưới bậc 1 | Hóa đơn `HN02` (5 m³) | Nước 30.000; ưu đãi 15.000; phí MT 750; VAT 750; tổng 16.500 | Đạt |
| TC07 | Kinh doanh, một giá 18.000 | Hóa đơn `KD01` (40 m³) | Nước 720.000; phí MT (15%) 108.000; VAT 36.000; tổng 864.000 | Đạt |
| TC08 | Sản xuất, một giá 12.000 | Hóa đơn `SX01` (100 m³) | Nước 1.200.000; phí MT (20%) 240.000; VAT 60.000; tổng 1.500.000 | Đạt |
| TC09 | Đổi sang biểu giá một giá (8.000) | Menu 4 -> 2, in hóa đơn `SH01` | Nước 64.000; phí MT 6.400; VAT 3.200; tổng 73.600 | Đạt |
| TC10 | Biểu giá theo mùa, tháng 1 (mùa khô) | Menu 4 -> 3, tháng 1, hóa đơn `SH01` | Nước 76.000 (9.500/m³); tổng 87.400 | Đạt |
| TC11 | Biểu giá theo mùa, tháng 7 (mùa mưa) | Menu 4 -> 3, tháng 7, hóa đơn `SH01` | Nước 60.000 (7.500/m³); tổng 69.000 | Đạt |
| TC12 | Nhập chỉ số mới hợp lệ | Menu 1: `SH01` -> 120; in hóa đơn | Tiêu thụ 20 m³, tổng 155.250 | Đạt |
| TC13 | Chỉ số mới nhỏ hơn chỉ số cũ | Menu 1: `SH01` -> 90 | Báo lỗi nghiệp vụ chỉ số mới nhỏ hơn cũ rồi quay lại menu | Đạt |
| TC14 | Nhập chữ ở menu | Nhập `abc` | Báo không phải số nguyên hợp lệ, hỏi lại | Đạt |
| TC15 | Nhập rỗng / chỉ có khoảng trắng | Nhấn Enter; nhập vài dấu cách | Báo chưa nhập gì, hỏi lại | Đạt |
| TC16 | Lựa chọn menu ngoài phạm vi | Nhập `99`, `-1` | Báo giá trị phải nằm trong khoảng 0 đến 8 | Đạt |
| TC17 | Chọn khách hàng ngoài phạm vi | Menu 2 -> 20, sau đó 0 | Báo lỗi khoảng hợp lệ; nhập 0 quay lại menu | Đạt |
| TC18 | Danh sách nợ khi chưa tính hóa đơn | Menu 5 | Thông báo không có hóa đơn nào đang nợ | Đạt |
| TC19 | Thanh toán khi chưa có hóa đơn | Menu 7 -> khách 1 | Báo khách hàng chưa có hóa đơn, cần tính trước | Đạt |
| TC20 | Thanh toán hai lần | Menu 3; 7 -> khách 1; 7 -> khách 1 | Lần 1 ghi nhận; lần 2 báo hóa đơn đã được thanh toán | Đạt |
| TC21 | Danh sách nợ và thống kê sau thanh toán | Menu 3; thanh toán `SH01`, `SH02`; menu 5, 6 | Tổng nợ 2.740.500; đã thu 210.450 (`SH`); đúng số nợ từng loại | Đạt |
| TC22 | Nhập số thực / số âm khi nhập chỉ số | Menu 1: `12.5`, rồi `-5` | `12.5` báo không phải số nguyên; `-5` báo ngoài khoảng 0-1.000.000 | Đạt |
| TC23 | Nhập hai số trên một dòng | Menu 1: `3 4` | Báo không phải số nguyên hợp lệ | Đạt |
| TC24 | Tệp dữ liệu có dòng sai | Tệp 6 dòng: loại `XX`, thiếu trường, chữ, mới < cũ | Bỏ qua 4 dòng kèm số dòng; đọc được 2 khách hợp lệ | Đạt |
| TC25 | Tệp dữ liệu không tồn tại | Chạy với tên tệp không có | Báo lỗi không mở được tệp dữ liệu, thoát mã 1 | Đạt |
| TC26 | Ghi hóa đơn ra tệp | Menu 3; menu 8 | Báo ghi thành công; tệp `hoadon.txt` chứa hóa đơn đã tính | Đạt |
