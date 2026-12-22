#ifndef KHACHHANG_H
#define KHACHHANG_H

#include <string>
#include "DongHo.h"
#include "BieuGia.h"

using namespace std;

// Cac hang so phi moi truong va uu dai
const double PHI_MT_SINH_HOAT = 0.10;
const double PHI_MT_HO_NGHEO = 0.05;
const double PHI_MT_KINH_DOANH = 0.15;
const double PHI_MT_SAN_XUAT = 0.20;
const int M3_UU_DAI = 10;
const double TY_LE_GIAM = 0.5;

class KhachHang {
protected:
    string ma, ten;
    DongHo chiSoCu, chiSoMoi;
    BieuGia* bieuGia;

public:
    KhachHang(const string& ma, const string& ten, int cu, int moi,
              BieuGia* bg);

    virtual ~KhachHang();

    const string& getMa() const;
    const string& getTen() const;
    int getChiSoCu() const;
    int getChiSoMoi() const;
    BieuGia* getBieuGia() const;

    int luongNuoc() const;

    bool datChiSoMoi(int chiSo, string& loi);

    bool setBieuGia(BieuGia* bg);

    virtual double phiMoiTruong(double tienNuoc) const = 0;
    virtual double uuDai(int, const BieuGia&) const { return 0; }
    virtual string tenLoai() const = 0;
    virtual string maLoai() const = 0;

private:
    KhachHang(const KhachHang&);
    KhachHang& operator=(const KhachHang&);
};

#endif



   
