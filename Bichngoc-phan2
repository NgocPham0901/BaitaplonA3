
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class BieuGia {
public:
    virtual double tinhTien(int m3) const = 0;
    virtual double donGiaBac1() const = 0;
    virtual string ten() const = 0;
    virtual void capNhatThang(int thang) = 0;
    virtual ~BieuGia() {}
};

class BacThang : public BieuGia {
private:
    vector<int> moc;
    vector<double> gia;
public:
    BacThang(vector<int> m, vector<double> g) {
        moc = m;
        gia = g;
    }
    double tinhTien(int m3) const override {
        double tien = 0;
        int truoc = 0;
        for (int i = 0; i < gia.size(); i++) {
            int soNuoc;
            if (i == gia.size() - 1)
                soNuoc = m3 - truoc;
            else
                soNuoc = min(m3 - truoc, moc[i] - truoc);
            if (soNuoc <= 0) break;
            tien += soNuoc * gia[i];
            truoc += soNuoc;
        }
        return tien;
    }
    double donGiaBac1() const override {
        return gia[0];
    }
    string ten() const override {
        return "Bieu gia bac thang";
    }
    void capNhatThang(int thang) override {
    }
};

class MotGia : public BieuGia {
private:
    double donGia;
public:
    MotGia(double gia) {
        donGia = gia;
    }
    double tinhTien(int m3) const override {
        return m3 * donGia;
    }
    double donGiaBac1() const override {
        return donGia;
    }
    string ten() const override {
        return "Bieu gia mot gia";
    }
    void capNhatThang(int thang) override {
    }
};

class TheoMuaKho : public BieuGia {
private:
    BacThang giaGoc;
    int thang;
    double heSo;
public:
    TheoMuaKho(BacThang bg, double hs = 1.2)
        : giaGoc(bg) {
        thang = 1;
        heSo = hs;
    }
    double tinhTien(int m3) const override {
        double tien = giaGoc.tinhTien(m3);
        if (thang >= 1 && thang <= 4)
            tien = tien * heSo;
        return tien;
    }
    double donGiaBac1() const override {
        if (thang >= 1 && thang <= 4)
            return giaGoc.donGiaBac1() * heSo;
        return giaGoc.donGiaBac1();
    }
    string ten() const override {
        return "Bieu gia mua kho";
    }
    void capNhatThang(int thang) override {
        this->thang = thang;
    }
};
