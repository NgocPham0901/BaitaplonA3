# BaitaplonA3 — Hệ thống Hóa đơn nước theo bậc thang và phí môi trường (OOP C++)

Bài tập lớn môn Lập trình Hướng đối tượng (LTHDT) — Nhóm A3. Chương trình quản lý khách hàng cấp nước, tính tiền nước theo biểu giá có thể đổi lúc chạy (Strategy), phí bảo vệ môi trường, ưu đãi hộ nghèo, thuế VAT, in hóa đơn, thống kê hộ nợ và tổng thu[cite: 1, 2, 3].

## Bảng phân công thành viên

| Thành viên | Họ và tên | Nhiệm vụ chính |
| :--- | :--- | :--- |
| Thành viên 1 | Lê Diễm Quỳnh | Phân tích bài toán, thiết kế hệ thống khách hàng, xây dựng các lớp khách hàng và Factory, vẽ sơ đồ UML |
| Thành viên 2 | Nguyễn Thị Bích Ngọc | Xây dựng hệ thống biểu giá nước theo mẫu thiết kế Strategy, cài đặt các phương thức tính tiền nước |
| Thành viên 3 | Trần Thảo Nhi | Xây dựng lớp đồng hồ nước, lớp hóa đơn, tính lượng nước tiêu thụ, phí môi trường, VAT và ưu đãi |
| Thành viên 4 | Nguyễn Thảo Nhi | Xây dựng lớp quản lý nước, menu chương trình, các chức năng nghiệp vụ, nhập xuất dữ liệu và thống kê |
| Thành viên 5 | Phạm Trần Thái Ngọc | Kiểm thử chương trình, xây dựng bảng ca kiểm thử, chụp ảnh minh chứng, tổng hợp và hoàn thiện báo cáo, quản lý GitHub[cite: 3] |

## Kiến trúc & yêu cầu OOP

- **Hệ phân cấp khách hàng:** `KhachHang` (lớp trừu tượng) → `KhachHangSinhHoat` → `HoNgheoNuoc`; các nhánh `HoKinhDoanh`, `HoSanXuat`. Đa hình qua `phiMoiTruong()` và `uuDai()`.
- **Biểu giá (Strategy):** `BieuGia` (trừu tượng) với `tinhTien(int m3)`, các lớp con `BacThang`, `MotGia`, `TheoMuaKho`; hỗ trợ đổi biểu giá lúc chạy.
- **Lớp hỗ trợ & điều phối:** `DongHo` (nạp chồng `operator-`), `HoaDon`, `QuanLyNuoc`, `KhachHangFactory`.
- **Menu & kiểm tra dữ liệu:** Vòng lặp menu có `0. Thoát`, tách mỗi lựa chọn thành hàm riêng, xử lý nhập chữ/rỗng/ngoài phạm vi bằng `getline()` hoặc `cin.fail()` / `cin.clear()` / `cin.ignore()`, báo lỗi nghiệp vụ rõ ràng và quay lại menu.

## Cấu trúc thư mục

```text
BaitaplonA3/
├── docs/          # Tài liệu, sơ đồ UML, bảng ca kiểm thử, ảnh minh chứng
├── include/       # Các file header (.h)
├── src/           # Các file cài đặt (.cpp) và main.cpp
└── README.md
