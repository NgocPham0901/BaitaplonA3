#include "KhachHang.h"
#include "KhachHangSinhHoat.h"
#include "HoNgheoNuoc.h"
#include "HoKinhDoanh.h"
#include "HoSanXuat.h"
#include <sstream>

const double PHI_MT_SINH_HOAT = 0.10;
const double PHI_MT_HO_NGHEO = 0.05;
const double PHI_MT_KINH_DOANH = 0.15;
const double PHI_MT_SAN_XUAT = 0.20;
const int M3_UU_DAI = 10;
const double TY_LE_GIAM = 0.5;

KhachHang::KhachHang(const string& ma, const string& ten, int cu, int moi, BieuGia* bg)
    : chiSoCu(cu), chiSoMoi(moi) {
    this->ma = ma; this->ten = ten; this->bieuGia = bg;
}
KhachHang::~KhachHang() { delete bieuGia; }
const string& KhachHang::getMa() const { return ma; }
const string& KhachHang::getTen() const { return ten; }
int KhachHang::getChiSoCu() const { return chiSoCu.getChiSo(); }
int KhachHang::getChiSoMoi() const { return chiSoMoi.getChiSo(); }
BieuGia* KhachHang::getBieuGia() const { return bieuGia; }
int KhachHang::luongNuoc() const { return chiSoMoi - chiSoCu; }
bool KhachHang::datChiSoMoi(int chiSo, string& loi) {
    if (chiSo < 0) { loi = "Chá»‰ sá»‘ Ä‘á»“ng há»“ khĂ´ng Ä‘Æ°á»£c Ă¢m."; return false; }
    DongHo moi(chiSo);
    if (moi - chiSoCu < 0) {
        ostringstream os;
        os << "Chá»‰ sá»‘ má»›i (" << chiSo << ") nhá» hÆ¡n chá»‰ sá»‘ cÅ© (" << chiSoCu.getChiSo() << ").";
        loi = os.str(); return false;
    }
    chiSoMoi = moi; return true;
}
bool KhachHang::setBieuGia(BieuGia* bg) {
    if (bg == NULL) return false;
    delete this->bieuGia; this->bieuGia = bg; return true;
}
double KhachHang::uuDai(int, const BieuGia&) const { return 0; }

KhachHangSinhHoat::KhachHangSinhHoat(const string& ma, const string& ten, int cu, int moi, BieuGia* bg)
    : KhachHang(ma, ten, cu, moi, bg) {}
double KhachHangSinhHoat::phiMoiTruong(double tienNuoc) const { return tienNuoc * PHI_MT_SINH_HOAT; }
string KhachHangSinhHoat::tenLoai() const { return "Sinh hoáº¡t"; }
string KhachHangSinhHoat::maLoai() const { return "SH"; }

HoNgheoNuoc::HoNgheoNuoc(const string& ma, const string& ten, int cu, int moi, BieuGia* bg)
    : KhachHangSinhHoat(ma, ten, cu, moi, bg) {}
double HoNgheoNuoc::phiMoiTruong(double tienNuoc) const { return tienNuoc * PHI_MT_HO_NGHEO; }
double HoNgheoNuoc::uuDai(int m3, const BieuGia& bg) const {
    int m3Bac1 = (m3 < M3_UU_DAI) ? m3 : M3_UU_DAI;
    return bg.tinhTien(m3Bac1) * TY_LE_GIAM;
}
string HoNgheoNuoc::tenLoai() const { return "Há»™ nghĂ¨o"; }
string HoNgheoNuoc::maLoai() const { return "HN"; }

HoKinhDoanh::HoKinhDoanh(const string& ma, const string& ten, int cu, int moi, BieuGia* bg)
    : KhachHang(ma, ten, cu, moi, bg) {}
double HoKinhDoanh::phiMoiTruong(double tienNuoc) const { return tienNuoc * PHI_MT_KINH_DOANH; }
string HoKinhDoanh::tenLoai() const { return "Kinh doanh"; }
string HoKinhDoanh::maLoai() const { return "KD"; }

HoSanXuat::HoSanXuat(const string& ma, const string& ten, int cu, int moi, BieuGia* bg)
    : KhachHang(ma, ten, cu, moi, bg) {}
double HoSanXuat::phiMoiTruong(double tienNuoc) const { return tienNuoc * PHI_MT_SAN_XUAT; }
string HoSanXuat::tenLoai() const { return "Sáº£n xuáº¥t"; }
string HoSanXuat::maLoai() const { return "SX"; }
