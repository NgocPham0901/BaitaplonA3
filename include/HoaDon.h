#ifndef HOADON_H
#define HOADON_H

#include <iostream>
#include <string>
using namespace std;

class KhachHang;

class HoaDon {
private:
    string maKH, tenKH, loaiKH, tenBieuGia;
    int chiSoCu, chiSoMoi, m3;
    double tienNuoc, uuDai, phiMT, vat, tong;
    bool daThanhToan;

public:
    HoaDon(const KhachHang& kh);

    const string& getMaKH() const;
    const string& getTenKH() const;
    const string& getLoaiKH() const;
    double getTong() const;
    bool isDaThanhToan() const;
    void thanhToan();

    static string dinhDangTien(double soTien);

    friend ostream& operator<<(ostream& os, const HoaDon& hd);
};

#endif


