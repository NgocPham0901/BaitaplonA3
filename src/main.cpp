
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <string>
#include "QuanLyNuoc.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ============================================================
// PHAN 7 - MENU CHUONG TRINH
// ============================================================

string docDong(const string& loiNhac) {
    cout << loiNhac;
    string s;

    if (!getline(cin, s)) {
        cout << "\nKhong con du lieu nhap. Thoat chuong trinh.\n";
        exit(0);
    }

    return s;
}

int docSoNguyen(const string& loiNhac, int nho, int lon) {
    while (true) {
        string s = docDong(loiNhac);

        if (s.find_first_not_of(" \t") == string::npos) {
            cout << "Loi: Ban chua nhap gi. Vui long nhap lai.\n";
            continue;
        }

        istringstream iss(s);
        int giaTri;
        char thua;

        if (!(iss >> giaTri) || (iss >> thua)) {
            cout << "Loi: \"" << s
                 << "\" khong phai la so nguyen hop le.\n";
            continue;
        }

        if (giaTri < nho || giaTri > lon) {
            cout << "Loi: Gia tri phai nam trong khoang "
                 << nho << " den " << lon << ".\n";
            continue;
        }

        return giaTri;
    }
}

int chonKhachHang(QuanLyNuoc& ql) {
    ql.inDanhSachKhachHang();

    int chon = docSoNguyen(
        "Chon so thu tu khach hang (0 = quay lai): ",
        0, ql.getSoKhach());

    return chon - 1;
}

inline void inTieuDe(const string& tieuDe) {
    cout << "\n=============== " << tieuDe << " ===============\n";
}

void hienMenu() {
    inTieuDe("QUAN LY HOA DON NUOC");

    cout << "1. Nhap chi so dong ho ky moi\n"
         << "2. Tinh va in hoa don mot khach hang\n"
         << "3. Tinh hoa don toan bo khach hang\n"
         << "4. Doi bieu gia\n"
         << "5. Danh sach ho no\n"
         << "6. Thong ke tong thu\n"
         << "7. Thanh toan hoa don\n"
         << "8. Ghi toan bo hoa don ra tep\n"
         << "0. Thoat\n";
}

void chucNangNhapChiSo(QuanLyNuoc& ql) {
    int vt = chonKhachHang(ql);
    if (vt < 0) return;

    int moi = docSoNguyen("Nhap chi so dong ho moi: ", 0, 1000000);
    string loi;

    if (ql.nhapChiSoMoi(vt, moi, loi))
        cout << "Da cap nhat chi so moi. Hay tinh lai hoa don.\n";
    else
        cout << "Loi nghiep vu: " << loi << "\n";
}

void chucNangInMotHoaDon(QuanLyNuoc& ql) {
    int vt = chonKhachHang(ql);
    if (vt < 0) return;

    ql.tinhHoaDon(vt);
    cout << *ql.getHoaDon(vt);
}

void chucNangTinhTatCa(QuanLyNuoc& ql) {
    ql.tinhHoaDon();
    cout << "Da tinh xong " << ql.getSoKhach() << " hoa don.\n";
}

void chucNangDoiBieuGia(QuanLyNuoc& ql) {
    cout << "\n1. Bac thang\n"
         << "2. Mot gia (8.000 dong/m3)\n"
         << "3. Theo mua\n"
         << "0. Quay lai\n";

    int chon = docSoNguyen("Chon bieu gia moi: ", 0, 3);
    if (chon == 0) return;

    int thang = 1;
    if (chon == 3)
        thang = docSoNguyen("Nhap thang tinh hoa don (1-12): ", 1, 12);

    ql.doiBieuGia(chon, thang);
    cout << "Da doi bieu gia cho tat ca khach hang. "
         << "Hay tinh lai hoa don de ap dung.\n";
}

void chucNangDanhSachNo(QuanLyNuoc& ql) {
    ql.inDanhSachNo();
}

void chucNangThongKe(QuanLyNuoc& ql) {
    ql.thongKeTongThu();
}

void chucNangThanhToan(QuanLyNuoc& ql) {
    int vt = chonKhachHang(ql);
    if (vt < 0) return;

    string loi;
    if (ql.thanhToan(vt, loi))
        cout << "Da ghi nhan thanh toan.\n";
    else
        cout << "Loi nghiep vu: " << loi << "\n";
}

void chucNangGhiFile(QuanLyNuoc& ql) {
    const string tep = "hoadon.txt";

    if (ql.ghiHoaDonRaFile(tep))
        cout << "Da ghi cac hoa don da tinh vao tep " << tep << "\n";
    else
        cout << "Loi: Khong ghi duoc tep " << tep << ".\n";
}

// ============================================================
// HAM MAIN
// ============================================================

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    string tep = (argc > 1) ? argv[1] : "khachhang.txt";

    QuanLyNuoc ql;
    int n = ql.docTuFile(tep);

    if (n < 0) {
        cout << "Loi: Khong mo duoc tep du lieu " << tep << "\n";
        return 1;
    }

    cout << "Da doc " << n << " khach hang tu tep " << tep << "\n";

    int chon;
    do {
        hienMenu();
        chon = docSoNguyen("Nhap lua chon cua ban: ", 0, 8);

        switch (chon) {
            case 1: chucNangNhapChiSo(ql); break;
            case 2: chucNangInMotHoaDon(ql); break;
            case 3: chucNangTinhTatCa(ql); break;
            case 4: chucNangDoiBieuGia(ql); break;
            case 5: chucNangDanhSachNo(ql); break;
            case 6: chucNangThongKe(ql); break;
            case 7: chucNangThanhToan(ql); break;
            case 8: chucNangGhiFile(ql); break;
            case 0: cout << "Tam biet!\n"; break;
        }
    } while (chon != 0);

    return 0;
}

