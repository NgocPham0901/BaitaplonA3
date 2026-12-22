#ifndef BACTHANG_H
#define BACTHANG_H
#include "BieuGia.h"

class BacThang : public BieuGia {
public:
    double tinhTien(int m3) const;
    string ten() const;
};
#endif


