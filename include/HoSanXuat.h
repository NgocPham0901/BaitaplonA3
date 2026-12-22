#ifndef HOSANXUAT_H
#define HOSANXUAT_H

#include "KhachHang.h"

class HoSanXuat : public KhachHang {
public:
    HoSanXuat(const string& ma, const string& ten, int cu, int moi,
              BieuGia* bg);

    double phiMoiTruong(double tienNuoc) const;

    string tenLoai() const;
    string maLoai() const;
};

#endif
