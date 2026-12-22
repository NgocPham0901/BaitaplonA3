#ifndef KHACHHANGSINHHOAT_H
#define KHACHHANGSINHHOAT_H

#include "KhachHang.h"

class KhachHangSinhHoat : public KhachHang {
public:
    KhachHangSinhHoat(const string& ma, const string& ten, int cu, int moi,
                      BieuGia* bg);

    double phiMoiTruong(double tienNuoc) const;

    string tenLoai() const;
    string maLoai() const;
};

#endif


