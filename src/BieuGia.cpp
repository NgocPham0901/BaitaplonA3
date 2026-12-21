#include "BieuGia.h"
#include "BacThang.h"
#include "MotGia.h"
#include "TheoMuaKho.h"
#include <sstream>

const int NGUONG_1 = 10;
const int NGUONG_2 = 20;
const double GIA_BAC_1 = 6000;
const double GIA_BAC_2 = 7500;
const double GIA_BAC_3 = 9000;
const double GIA_MUA_KHO = 9500;
const double GIA_MUA_MUA = 7500;

BieuGia::~BieuGia() {}

double BacThang::tinhTien(int m3) const {
    if (m3 <= 0) return 0;
    double tien = 0;
    int conLai = m3;
    int bac1 = (conLai < NGUONG_1) ? conLai : NGUONG_1;
    tien += bac1 * GIA_BAC_1;
    conLai -= bac1;
    int bac2 = (conLai < NGUONG_2 - NGUONG_1) ? conLai : NGUONG_2 - NGUONG_1;
    tien += bac2 * GIA_BAC_2;
    conLai -= bac2;
    tien += conLai * GIA_BAC_3;
    return tien;
}
string BacThang::ten() const { return "Báº­c thang"; }

MotGia::MotGia(double donGia) { this->donGia = donGia; }
double MotGia::tinhTien(int m3) const {
    if (m3 <= 0) return 0;
    return m3 * donGia;
}
string MotGia::ten() const {
    ostringstream os;
    os << "Má»™t giÃ¡ (" << (long long)donGia << " Ä‘/m3)";
    return os.str();
}

TheoMuaKho::TheoMuaKho(int thang) {
    if (thang < 1 || thang > 12) thang = 1;
    this->thang = thang;
}
bool TheoMuaKho::laMuaKho() const { return thang >= 11 || thang <= 4; }
double TheoMuaKho::tinhTien(int m3) const {
    if (m3 <= 0) return 0;
    return m3 * (laMuaKho() ? GIA_MUA_KHO : GIA_MUA_MUA);
}
string TheoMuaKho::ten() const {
    ostringstream os;
    os << "Theo mÃ¹a (thÃ¡ng " << thang << (laMuaKho() ? " - mÃ¹a khÃ´)" : " - mÃ¹a mÆ°a)");
    return os.str();
}
