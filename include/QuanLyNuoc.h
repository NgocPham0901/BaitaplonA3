
#ifndef QUANLYNUOC_H
#define QUANLYNUOC_H

#include <string>

using namespace std;

// ============================================================
// PHAN 6 - QUAN LY NUOC
// ============================================================

const int MAX_KH = 100;

extern const char* MA_LOAI[4];
extern const char* TEN_LOAI[4];

class KhachHang;
class HoaDon;

class QuanLyNuoc {
private:
    KhachHang* dsKhachHang[MAX_KH];
    HoaDon* dsHoaDon[MAX_KH];
    int soKhach;

public:
    // Khoi tao va huy doi tuong
    QuanLyNuoc();
    ~QuanLyNuoc();

    // Cac ham truy cap
    int getSoKhach() const;
    const HoaDon* getHoaDon(int viTri) const;

    // Doc danh sach khach hang tu file
    int docTuFile(const string& duongDan);

    // In danh sach khach hang
    void inDanhSachKhachHang() const;

    // Cap nhat chi so dong ho
    bool nhapChiSoMoi(int viTri, int chiSo, string& loi);

    // Tinh hoa don
    void tinhHoaDon(int viTri);
    void tinhHoaDon();

    // Doi bieu gia
    void doiBieuGia(int kieu, int thang = 1);

    // In danh sach hoa don no
    void inDanhSachNo() const;

    // Thong ke tong thu
    void thongKeTongThu() const;

    // Thanh toan hoa don
    bool thanhToan(int viTri, string& loi);

    // Ghi hoa don ra file
    bool ghiHoaDonRaFile(const string& duongDan) const;

private:
    QuanLyNuoc(const QuanLyNuoc&);
    QuanLyNuoc& operator=(const QuanLyNuoc&);
};

#endif
