
#include "KhachHang.h"
#include "KhachHangSinhHoat.h"
#include "HoNgheoNuoc.h"
#include "HoKinhDoanh.h"
#include "HoSanXuat.h"

#include <sstream>
using namespace std;

// ============================================================
// PHAN 3 - KHACH HANG
// ============================================================

// -------------------- LOP KhachHang --------------------

KhachHang::KhachHang(const string& ma, const string& ten, int cu, int moi,
                     BieuGia* bg)
    : chiSoCu(cu), chiSoMoi(moi) {
    this->ma = ma;
    this->ten = ten;
    this->bieuGia = bg;
}

KhachHang::~KhachHang() {
    delete bieuGia;
}

const string& KhachHang::getMa() const {
    return ma;
}

const string& KhachHang::getTen() const {
    return ten;
}

int KhachHang::getChiSoCu() const {
    return chiSoCu.getChiSo();
}

int KhachHang::getChiSoMoi() const {
    return chiSoMoi.getChiSo();
}

BieuGia* KhachHang::getBieuGia() const {
    return bieuGia;
}

int KhachHang::luongNuoc() const {
    return chiSoMoi - chiSoCu;
}

bool KhachHang::datChiSoMoi(int chiSo, string& loi) {
    if (chiSo < 0) {
        loi = "Chi so dong ho khong duoc am.";
        return false;
    }

    DongHo moi(chiSo);
    if (moi - chiSoCu < 0) {
        ostringstream os;
        os << "Chi so moi (" << chiSo
           << ") nho hon chi so cu (" << chiSoCu.getChiSo() << ").";
        loi = os.str();
        return false;
    }

    chiSoMoi = moi;
    return true;
}

bool KhachHang::setBieuGia(BieuGia* bg) {
    if (bg == NULL) return false;
    delete bieuGia;
    bieuGia = bg;
    return true;
}


// -------------------- LOP KhachHangSinhHoat --------------------

KhachHangSinhHoat::KhachHangSinhHoat(
    const string& ma, const string& ten, int cu, int moi,
    BieuGia* bg)
    : KhachHang(ma, ten, cu, moi, bg) {}

double KhachHangSinhHoat::phiMoiTruong(double tienNuoc) const {
    return tienNuoc * PHI_MT_SINH_HOAT;
}

string KhachHangSinhHoat::tenLoai() const {
    return "Sinh hoat";
}

string KhachHangSinhHoat::maLoai() const {
    return "SH";
}


// -------------------- LOP HoNgheoNuoc --------------------

HoNgheoNuoc::HoNgheoNuoc(
    const string& ma, const string& ten, int cu, int moi,
    BieuGia* bg)
    : KhachHangSinhHoat(ma, ten, cu, moi, bg) {}

double HoNgheoNuoc::phiMoiTruong(double tienNuoc) const {
    return tienNuoc * PHI_MT_HO_NGHEO;
}

double HoNgheoNuoc::uuDai(int m3, const BieuGia& bg) const {
    int m3Bac1 = (m3 < M3_UU_DAI) ? m3 : M3_UU_DAI;
    return bg.tinhTien(m3Bac1) * TY_LE_GIAM;
}

string HoNgheoNuoc::tenLoai() const {
    return "Ho ngheo";
}

string HoNgheoNuoc::maLoai() const {
    return "HN";
}


// -------------------- LOP HoKinhDoanh --------------------

HoKinhDoanh::HoKinhDoanh(
    const string& ma, const string& ten, int cu, int moi,
    BieuGia* bg)
    : KhachHang(ma, ten, cu, moi, bg) {}

double HoKinhDoanh::phiMoiTruong(double tienNuoc) const {
    return tienNuoc * PHI_MT_KINH_DOANH;
}

string HoKinhDoanh::tenLoai() const {
    return "Kinh doanh";
}

string HoKinhDoanh::maLoai() const {
    return "KD";
}


// -------------------- LOP HoSanXuat --------------------

HoSanXuat::HoSanXuat(
    const string& ma, const string& ten, int cu, int moi,
    BieuGia* bg)
    : KhachHang(ma, ten, cu, moi, bg) {}

double HoSanXuat::phiMoiTruong(double tienNuoc) const {
    return tienNuoc * PHI_MT_SAN_XUAT;
}

string HoSanXuat::tenLoai() const {
    return "San xuat";
}

string HoSanXuat::maLoai() const {
    return "SX";
}





   

