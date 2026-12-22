#ifndef HOKINHDOANH_H
#define HOKINHDOANH_H

#include "KhachHang.h"

class HoKinhDoanh : public KhachHang {
public:
    HoKinhDoanh(const string& ma, const string& ten, int cu, int moi,
                BieuGia* bg);

    double phiMoiTruong(double tienNuoc) const;

    string tenLoai() const;
    string maLoai() const;
};

#endif

