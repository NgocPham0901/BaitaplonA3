#ifndef THEOMUAKHO_H
#define THEOMUAKHO_H
#include "BieuGia.h"
extern const double GIA_MUA_KHO;
extern const double GIA_MUA_MUA;
class TheoMuaKho : public BieuGia {
private:
    int thang;
public:
    TheoMuaKho(int thang = 1);
    bool laMuaKho() const;
    double tinhTien(int m3) const;
    string ten() const;
};
#endif
