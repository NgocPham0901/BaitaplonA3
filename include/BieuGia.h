#ifndef BIEUGIA_H
#define BIEUGIA_H
#include <string>
using namespace std;
class BieuGia {
public:
    virtual ~BieuGia();
    virtual double tinhTien(int m3) const = 0;
    virtual string ten() const = 0;
};
extern const int NGUONG_1;
extern const int NGUONG_2;
extern const double GIA_BAC_1;
extern const double GIA_BAC_2;
extern const double GIA_BAC_3;
extern const double GIA_MUA_KHO;
extern const double GIA_MUA_MUA;
#endif
