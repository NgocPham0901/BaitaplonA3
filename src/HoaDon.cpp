#include "HoaDon.h"
#include "KhachHang.h"
#include "BieuGia.h"

#include <sstream>

const double TY_LE_VAT = 0.05;

HoaDon::HoaDon(const KhachHang& kh) {
    maKH = kh.getMa();
    tenKH = kh.getTen();
    loaiKH = kh.tenLoai();
    chiSoCu = kh.getChiSoCu();
    chiSoMoi = kh.getChiSoMoi();
    m3 = kh.luongNuoc();
    daThanhToan = false;

    const BieuGia& bg = *kh.getBieuGia();
    tenBieuGia = bg.ten();

    tienNuoc = bg.tinhTien(m3);
    uuDai = kh.uuDai(m3, bg);
    double tienSau = tienNuoc - uuDai;
    phiMT = kh.phiMoiTruong(tienSau);
    vat = tienSau * TY_LE_VAT;
    tong = tienSau + phiMT + vat;
}

const string& HoaDon::getMaKH() const {
    return maKH;
}

const string& HoaDon::getTenKH() const {
    return tenKH;
}

const string& HoaDon::getLoaiKH() const {
    return loaiKH;
}

double HoaDon::getTong() const {
    return tong;
}

bool HoaDon::isDaThanhToan() const {
    return daThanhToan;
}

void HoaDon::thanhToan() {
    daThanhToan = true;
}

string HoaDon::dinhDangTien(double soTien) {
    long long v = (long long)(soTien + 0.5);
    ostringstream os;
    os << v;

    string so = os.str(), s;
    int dem = 0;
    for (int i = (int)so.size() - 1; i >= 0; i--) {
        s = so[i] + s;
        dem++;
        if (dem % 3 == 0 && i > 0) s = "." + s;
    }
    return s;
}

ostream& operator<<(ostream& os, const HoaDon& hd) {
    os << "\n==================== HOA DON TIEN NUOC ====================\n"
       << "Khach hang   : " << hd.tenKH << " (" << hd.maKH << ")\n"
       << "Loai khach   : " << hd.loaiKH << "\n"
       << "Bieu gia     : " << hd.tenBieuGia << "\n"
       << "Chi so cu    : " << hd.chiSoCu
       << "    Chi so moi: " << hd.chiSoMoi << "\n"
       << "Tieu thu     : " << hd.m3 << " m3\n"
       << "-----------------------------------------------------------\n"
       << "Tien nuoc             : " << HoaDon::dinhDangTien(hd.tienNuoc) << " dong\n"
       << "Uu dai (giam)         : -" << HoaDon::dinhDangTien(hd.uuDai) << " dong\n"
       << "Phi bao ve moi truong : " << HoaDon::dinhDangTien(hd.phiMT) << " dong\n"
       << "Thue VAT (5%)         : " << HoaDon::dinhDangTien(hd.vat) << " dong\n"
       << "-----------------------------------------------------------\n"
       << "TONG THANH TOAN       : " << HoaDon::dinhDangTien(hd.tong) << " dong\n"
       << "Trang thai            : "
       << (hd.daThanhToan ? "Da thanh toan" : "Chua thanh toan") << "\n"
       << "===========================================================\n";
    return os;
}


