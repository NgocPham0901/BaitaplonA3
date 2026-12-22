
#ifndef DONGHO_H
#define DONGHO_H

class DongHo {
private:
    int chiSo;

public:
    DongHo(int chiSo = 0);

    int getChiSo() const;

    int operator-(const DongHo& khac) const;
};

#endif



