#ifndef KHACHHANG_H
#define KHACHHANG_H
#include <string>
#include "DongHo.h"
#include "BieuGia.h"
using namespace std;
extern const double PHI_MT_SINH_HOAT;
extern const double PHI_MT_HO_NGHEO;
extern const double PHI_MT_KINH_DOANH;
extern const double PHI_MT_SAN_XUAT;
extern const int M3_UU_DAI;
extern const double TY_LE_GIAM;
class KhachHang {
protected:
    string ma, ten;
    DongHo chiSoCu, chiSoMoi;
    BieuGia* bieuGia;
public:
    KhachHang(const string& ma, const string& ten, int cu, int moi, BieuGia* bg);
    virtual ~KhachHang();
    KhachHang(const KhachHang&) = delete;
    KhachHang& operator=(const KhachHang&) = delete;
    const string& getMa() const;
    const string& getTen() const;
    int getChiSoCu() const;
    int getChiSoMoi() const;
    BieuGia* getBieuGia() const;
    int luongNuoc() const;
    bool datChiSoMoi(int chiSo, string& loi);
    bool setBieuGia(BieuGia* bg);
    virtual double phiMoiTruong(double tienNuoc) const = 0;
    virtual double uuDai(int, const BieuGia&) const;
    virtual string tenLoai() const = 0;
    virtual string maLoai() const = 0;
};
#endif
