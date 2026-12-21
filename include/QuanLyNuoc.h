#ifndef QUANLYNUOC_H
#define QUANLYNUOC_H
#include <string>
#include "KhachHang.h"
#include "HoaDon.h"
using namespace std;
class QuanLyNuoc {
private:
    KhachHang* dsKhachHang[100];
    HoaDon* dsHoaDon[100];
    int soKhach;
public:
    QuanLyNuoc();
    ~QuanLyNuoc();
    QuanLyNuoc(const QuanLyNuoc&) = delete;
    QuanLyNuoc& operator=(const QuanLyNuoc&) = delete;
    int getSoKhach() const;
    const HoaDon* getHoaDon(int viTri) const;
    int docTuFile(const string& duongDan);
    void inDanhSachKhachHang() const;
    bool nhapChiSoMoi(int viTri, int chiSo, string& loi);
    void tinhHoaDon(int viTri);
    void tinhHoaDon();
    void doiBieuGia(int kieu, int thang = 1);
    void inDanhSachNo() const;
    void thongKeTongThu() const;
    bool thanhToan(int viTri, string& loi);
    bool ghiHoaDonRaFile(const string& duongDan) const;
};
#endif


