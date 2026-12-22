
#include "DongHo.h"

// Khoi tao dong ho
DongHo::DongHo(int chiSo) {
    this->chiSo = chiSo;
}

// Lay chi so dong ho
int DongHo::getChiSo() const {
    return chiSo;
}

// Nap chong toan tu tru de tinh luong nuoc tieu thu
int DongHo::operator-(const DongHo& khac) const {
    return chiSo - khac.chiSo;
}



