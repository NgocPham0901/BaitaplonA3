#ifndef MOTGIA_H
#define MOTGIA_H
#include "BieuGia.h"
class MotGia : public BieuGia {
private:
    double donGia;
public:
    MotGia(double donGia = 8000);
    double tinhTien(int m3) const;
    string ten() const;
};
#endif


