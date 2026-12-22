#ifndef HONGHENGHUOC_H
#define HONGHENGHUOC_H

#include "KhachHangSinhHoat.h"

class HoNgheoNuoc : public KhachHangSinhHoat {
public:
    HoNgheoNuoc(const string& ma, const string& ten, int cu, int moi,
                BieuGia* bg);

    double phiMoiTruong(double tienNuoc) const;

    double uuDai(int m3, const BieuGia& bg) const;

    string tenLoai() const;
    string maLoai() const;
};

#endif

