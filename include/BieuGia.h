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
#endif
