
#ifndef QUANLYNUOC_H
#define QUANLYNUOC_H

#include "KhachHang.h"
#include "HoaDon.h"
#include "CauHinh.h"

#include <string>

using namespace std;

class QuanLyNuoc {
private:
    KhachHang* dsKhachHang[MAX_KH];
    HoaDon* dsHoaDon[MAX_KH];
    int soKhach;

public:
    QuanLyNuoc();
    ~QuanLyNuoc();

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

private:
    QuanLyNuoc(const QuanLyNuoc&);
    QuanLyNuoc& operator=(const QuanLyNuoc&);
};

#endif
