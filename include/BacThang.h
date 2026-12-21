#ifndef BACTHANG_H
#define BACTHANG_H
#include "BieuGia.h"
extern const int NGUONG_1;
extern const int NGUONG_2;
extern const double GIA_BAC_1;
extern const double GIA_BAC_2;
extern const double GIA_BAC_3;
class BacThang : public BieuGia {
public:
    double tinhTien(int m3) const;
    string ten() const;
};
#endif
