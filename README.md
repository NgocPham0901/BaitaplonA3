# BaitaplonA3

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
using namespace std;

// 1. LOP KHACH HANG - LOP TRUU TUONG

class KhachHang {
protected :
    string maKH;
    string tenKH;
    string diaChi;

public:
    KhachHang(string ma, string ten, string dc) {
        maKH = ma;
        tenKH = ten;
        diaChi = dc;
    }

    virtual ~KhachHang() {}

    // Phuong thuc thuan ao
    virtual double phiMoiTruong(double tienNuoc) const = 0;
    virtual double uuDai(double tienBac1) const = 0;

    // Hien thi thong tin
    virtual void hienThi() const {
        cout << "Ma khach hang: " << maKH << endl;
        cout << "Ten khach hang: " << tenKH << endl;
        cout << "Dia chi: " << diaChi << endl,
    }

    string getMaKH() const {
        return maKH;
    }

    string getTenKH() const {
        return tenKH;
    }
};

// 2. LOP KHACH HANG SINH HOAT

class KhachHangSinhHoat : public KhachHang {
protected:
    double tyLePhiMoiTruong;

public:
    KhachHangSinhHoat(string ma, string ten, string dc,
                      double tyLePhi = 0.05)
        : KhachHang(ma, ten, dc) {
        tyLePhiMoiTruong = tyLePhi;
    }

    // Tinh phi moi truong
   double phiMoiTruong(double tienNuoc) const override {
    return tienNuoc * 0.05; 
}

    // Khach hang sinh hoat thong thuong khong co uu dai
    duoble uuDai(double tienBac1) const override {
        return 0;
    }

    void hienThi() const override {
        cout << "\n===== KHACH HANG SINH HOAT =====" << endl;
        KhachHang::hienThi();
    }
};

// 3. LOP HO NGHEO NUOC

class HoNgheoNuoc : public KhachHangSinhHoat {
private:
    double tyLeUuDai;

public:
    HoNgheoNuoc(string ma, string ten, string dc,
                double tyLePhi = 0.05,
                double tyLeGiam = 0.5)
        : KhachHangSinhHoat(ma, ten, dc, tyLePhi) {
        tyLeUuDai = tyLeGiam;
    }

    // Uu dai tien nuoc bac 1
   double uuDai(double tienBac1) const override {
    return tienBac1 * (1 - tyLeUuDai);
}

    void hienThi() const override {
        cout << "\n===== HO NGHEO NUOC =====" << endl;
        KhachHang::hienThi();
    }
};

// 4. LOP HO KINH DOANH

class HoKinhDoanh : public KhachHang {
private:
    double tyLePhiMoiTruong;

public:
    HoKinhDoanh(string ma, string ten, string dc, double tyLePhi = 0.05)
        : KhachHang(ma, ten, dc) {
        tyLePhiMoiTruong = tyLePhi;
    }

    double phiMoiTruong(double tienNuoc) const override {
        return tienNuoc * tyLePhiMoiTruong;
    }

    double uuDai(double tienBac1) const override {
        return 0;
    }

    void hienThi() const override {
        cout << "\n===== HO KINH DOANH =====" << endl;
        KhachHang::hienThi();
    }
};

// 5. LOP HO SAN XUAT

class HoSanXuat : public KhachHang {
private:
    double tyLePhiMoiTruong;

public:
    HoSanXuat(string ma, string ten, string dc,
              double tyLePhi = 0.05)
        : KhachHang(ma, ten, dc) {
        tyLePhiMoiTruong = tyLePhi;
    }

    double phiMoiTruong(double tienNuoc) const override {
        return tienNuoc * tyLePhiMoiTruong;
    }

    double uuDai(double tienBac1) const override {
        return 0;
    }

   void hienThi() const override {
    cout << "\n===== HO KINH DOANH =====" << endl;
    KhachHang::hienThi();
}
};

// 6. LOP KHACH HANG FACTORY

class KhachHangFactory {
public:
    static unique_ptr<KhachHang> taoKhachHang(
        int loai,
        string ma,
        string ten,
        string dc
    ) {
        switch (loai) {
            case 1:
                return make_unique<KhachHangSinhHoat>(
                    ma, ten, dc
                );

            case 2:
                return make_unique<HoNgheoNuoc>(
                    ma, ten, dc
                );

            case 3:
                return make_unique<HoSanXuat>(ma, ten, dc);

            case 4:
               return make_unique<HoKinhDoanh>(ma, ten, dc);

            default:
                return nullptr;
        }
    }
};

// 7. HAM NHAP THONG TIN KHACH HANG

void nhapKhachHang(vector<unique_ptr<KhachHang>>& ds) {
    int loai;
    string ma, ten, dc,

    cout << "\n===== NHAP KHACH HANG =====" << endl;
    cout << "1. Khach hang sinh hoat" << endl;
    cout << "2. Ho ngheo nuoc" << endl;
    cout << "3. Ho kinh doanh" << endl;
    cout << "4. Ho san xuat" << endl;
    cout << "Chon loai khach hang: ";

    if (!(cin >> loai)) {
        cout << "Du lieu nhap khong hop le!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    if (loai < 1 || loai > 4) {
        cout << "Loai khach hang khong ton tai!" << endl;
        return;
    }

    cin.ignore(10000, '\n');

    cout << "Nhap ma khach hang: ";
    getline(cin, ma);

    cout << "Nhap ten khach hang: ";
    getline(cin, ten);

    cout << "Nhap dia chi: ";
    getline(cin, dc)

    if (ma.empty() || ten.empty() || dc.empty()) {
        cout << "Thong tin khong duoc de trong!" << endl;
        return;
    }

    // Kiem tra ma khach hang trung
    for (int i = 0; i < ds.size() - 1; i++) {
    if (ds[i]->getMaKH() == ma) {
        cout << "Ma khach hang da ton tai!" << endl;
        return;
    }
}

    unique_ptr<KhachHang> kh =
        KhachHangFactory::taoKhachHang(loai, ma, ten, dc);

    if (kh != nullptr) {
        ds.push_back(move(kh));
        cout << "Them khach hang thanh cong!" << endl;
    }
}

// 8. HAM HIEN THI DANH SACH KHACH HANG

void hienThiDanhSach(const vector<unique_ptr<KhachHang>>& ds) {
    if (ds.empty()) {
        cout << "Danh sach khach hang dang rong!" << endl;
        return;
    }

    cout << "\n========== DANH SACH KHACH HANG ==========" << endl;

    for (int i = 0; i < ds.size(); i++) {
        cout << "\nKhach hang thu " << i + 1 << endl;
        ds[i]->hienThi();
        cout << "----------------------------------" << endl;
    }
}

// 9. HAM KIEM TRA PHI MOI TRUONG VA UU DAI

void kiemTraPhiVaUuDai(
    const vector<unique_ptr<KhachHang>>& ds
) {
    if (ds.empty()) {
        cout << "Chua co khach hang!" << endl;
        return;
    }

    double tienNuoc, tienBac1;

    cout << "Nhap tong tien nuoc: ";
    if (!(cin >> tienNuoc) || tienNuoc < 0) {
        cout << "Tien nuoc khong hop le!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cout << "Nhap tien nuoc bac 1: ";
    if (!(cin >> tienBac1) ||
    tienBac1 < 0 || tienBac1 >= tienNuoc) {
    cout << "Tien bac 1 khong hop le!" << endl;
    cin.clear();
    cin.ignore(10000, '\n');
    return;
}

    cout << fixed << setprecision(0);

    cout << "\n========== KET QUA TINH PHI ==========" << endl;

    for (int i = 0; i < ds.size(); i++) {
        cout << "\nMa khach hang: " << ds[i]->getMaKH() << endl;
        cout << "Ten khach hang: " << ds[i]->getTenKH() << endl;

        cout << "Phi moi truong: "
             << ds[i]->phiMoiTruong(tienNuoc)
             << " dong" << endl;

        cout << "Tien uu dai bac 1: "
             << ds[i]->uuDai(tienBac1)
             << " dong" << endl;
    }
}

// 10. MENU CHUONG TRINH

void menu() {
    vector<unique_ptr<KhachHang>> ds;

    int chon;

    do {
        cout << "\n========== QUAN LY KHACH HANG ==========" << endl;
        cout << "1. Nhap khach hang" << endl;
        cout << "2. Hien thi danh sach khach hang" << endl;
        cout << "3. Kiem tra phi moi truong va uu dai" << endl;
        cout << "0. Thoat" << endl;
        cout << "Nhap lua chon: ";

        if (!(cin >> chon)) {
            cout << "Vui long nhap so!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (chon) {
            case 1:
                nhapKhachHang(ds);
                break;

            case 2:
                hienThiDanhSach(ds);
                break;

            case 3:
                kiemTraPhiVaUuDai(ds);
                break;

            case 0:
                cout << "Ket thuc chuong trinh!" << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (chon == 0);
}

// 11. HAM MAIN

int main() {
    menu();
    return 0;
}
