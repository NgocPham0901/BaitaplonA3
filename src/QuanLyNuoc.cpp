
#include "QuanLyNuoc.h"
#include "KhachHang.h"
#include "HoaDon.h"
#include "KhachHangFactory.h"
#include "BacThang.h"
#include "MotGia.h"
#include "TheoMuaKho.h"

#include <iostream>
#include <sstream>
#include <fstream>

using namespace std;

// ============================================================
// KHAI BAO DU LIEU LOAI KHACH HANG
// ============================================================

const char* MA_LOAI[4] = {"SH", "HN", "KD", "SX"};

const char* TEN_LOAI[4] = {
    "Sinh hoat",
    "Ho ngheo",
    "Kinh doanh",
    "San xuat"
};

// Ham kiem tra chuoi co phai so nguyen hop le hay khong
static bool docSo(const string& s, int& kq) {
    istringstream iss(s);
    char thua;

    return (iss >> kq) && !(iss >> thua);
}

// ============================================================
// KHOI TAO VA HUY DOI TUONG
// ============================================================

QuanLyNuoc::QuanLyNuoc() {
    soKhach = 0;

    for (int i = 0; i < MAX_KH; i++) {
        dsKhachHang[i] = NULL;
        dsHoaDon[i] = NULL;
    }
}

QuanLyNuoc::~QuanLyNuoc() {
    for (int i = 0; i < MAX_KH; i++) {
        delete dsKhachHang[i];
        delete dsHoaDon[i];
    }
}

// ============================================================
// CAC HAM TRUY CAP
// ============================================================

int QuanLyNuoc::getSoKhach() const {
    return soKhach;
}

const HoaDon* QuanLyNuoc::getHoaDon(int viTri) const {
    return dsHoaDon[viTri];
}

// ============================================================
// DOC DANH SACH KHACH HANG TU FILE
// ============================================================

int QuanLyNuoc::docTuFile(const string& duongDan) {
    ifstream file(duongDan.c_str());

    if (!file) return -1;

    string dong;
    int soDong = 0, soDoc = 0;

    while (getline(file, dong)) {
        soDong++;

        if (!dong.empty() && dong[dong.size() - 1] == '\r')
            dong.erase(dong.size() - 1);

        if (dong.empty() || dong[0] == '#')
            continue;

        // Dinh dang moi dong: LOAI|MA|TEN|CHI_SO_CU|CHI_SO_MOI
        string truong[5];
        istringstream ss(dong);

        int n = 0;
        string phan;

        while (n < 5 && getline(ss, phan, '|'))
            truong[n++] = phan;

        int cu, moi;

        if (n != 5 || !docSo(truong[3], cu) ||
            !docSo(truong[4], moi) || cu < 0 || moi < cu) {

            cout << "Bo qua dong " << soDong
                 << ": du lieu khong hop le.\n";
            continue;
        }

        if (soKhach >= MAX_KH) {
            cout << "Da du " << MAX_KH
                 << " khach hang, bo qua phan con lai.\n";
            break;
        }

        KhachHang* kh = KhachHangFactory::tao(
            truong[0], truong[1], truong[2], cu, moi
        );

        if (kh == NULL) {
            cout << "Bo qua dong " << soDong
                 << ": loai khach \"" << truong[0]
                 << "\" khong hop le.\n";
            continue;
        }

        dsKhachHang[soKhach++] = kh;
        soDoc++;
    }

    return soDoc;
}

// ============================================================
// IN DANH SACH KHACH HANG
// ============================================================

void QuanLyNuoc::inDanhSachKhachHang() const {
    cout << "\n--- DANH SACH KHACH HANG ---\n";

    for (int i = 0; i < soKhach; i++) {
        const KhachHang* kh = dsKhachHang[i];

        cout << i + 1 << ". " << kh->getMa() << " - "
             << kh->getTen() << " [" << kh->tenLoai() << "]"
             << " | Chi so cu: " << kh->getChiSoCu()
             << " | Chi so moi: " << kh->getChiSoMoi()
             << " | " << kh->getBieuGia()->ten() << "\n";
    }
}

// ============================================================
// CAP NHAT CHI SO DONG HO
// ============================================================

bool QuanLyNuoc::nhapChiSoMoi(int viTri, int chiSo, string& loi) {
    if (!dsKhachHang[viTri]->datChiSoMoi(chiSo, loi))
        return false;

    delete dsHoaDon[viTri];
    dsHoaDon[viTri] = NULL;

    return true;
}

// ============================================================
// TINH HOA DON
// ============================================================

void QuanLyNuoc::tinhHoaDon(int viTri) {
    delete dsHoaDon[viTri];

    dsHoaDon[viTri] = new HoaDon(*dsKhachHang[viTri]);
}

void QuanLyNuoc::tinhHoaDon() {
    for (int i = 0; i < soKhach; i++)
        tinhHoaDon(i);
}

// ============================================================
// DOI BIEU GIA
// ============================================================

void QuanLyNuoc::doiBieuGia(int kieu, int thang) {
    for (int i = 0; i < soKhach; i++) {
        BieuGia* bg = NULL;

        if (kieu == 1)
            bg = new BacThang();
        else if (kieu == 2)
            bg = new MotGia();
        else
            bg = new TheoMuaKho(thang);

        dsKhachHang[i]->setBieuGia(bg);
    }
}

// ============================================================
// IN DANH SACH HOA DON NO
// ============================================================

void QuanLyNuoc::inDanhSachNo() const {
    cout << "\n--- DANH SACH HOA DON CHUA THANH TOAN ---\n";

    int dem = 0;
    double tongNo = 0;

    for (int i = 0; i < soKhach; i++) {
        const HoaDon* hd = dsHoaDon[i];

        if (hd == NULL || hd->isDaThanhToan())
            continue;

        dem++;
        tongNo += hd->getTong();

        cout << dem << ". " << hd->getMaKH() << " - "
             << hd->getTenKH() << " [" << hd->getLoaiKH()
             << "] No: " << HoaDon::dinhDangTien(hd->getTong())
             << " dong\n";
    }

    if (dem == 0)
        cout << "Khong co hoa don nao dang no (hoac chua tinh hoa don).\n";
    else
        cout << "Tong no: "
             << HoaDon::dinhDangTien(tongNo) << " dong\n";
}

// ============================================================
// THONG KE TONG THU
// ============================================================

void QuanLyNuoc::thongKeTongThu() const {
    double thu[4] = {0, 0, 0, 0};
    double no[4] = {0, 0, 0, 0};
    int soHoaDon = 0;

    for (int i = 0; i < soKhach; i++) {
        if (dsHoaDon[i] == NULL)
            continue;

        soHoaDon++;

        for (int j = 0; j < 4; j++) {
            if (dsKhachHang[i]->maLoai() == MA_LOAI[j]) {
                if (dsHoaDon[i]->isDaThanhToan())
                    thu[j] += dsHoaDon[i]->getTong();
                else
                    no[j] += dsHoaDon[i]->getTong();
            }
        }
    }

    cout << "\n--- THONG KE TONG THU THEO LOAI KHACH ---\n";

    if (soHoaDon == 0) {
        cout << "Chua co hoa don nao.\n";
        return;
    }

    double tongThu = 0, tongNo = 0;

    for (int j = 0; j < 4; j++) {
        cout << TEN_LOAI[j] << ": Da thu "
             << HoaDon::dinhDangTien(thu[j])
             << " dong | Con no "
             << HoaDon::dinhDangTien(no[j]) << " dong\n";

        tongThu += thu[j];
        tongNo += no[j];
    }

    cout << "TONG DA THU: "
         << HoaDon::dinhDangTien(tongThu)
         << " dong | TONG CON NO: "
         << HoaDon::dinhDangTien(tongNo) << " dong\n";
}

// ============================================================
// THANH TOAN HOA DON
// ============================================================

bool QuanLyNuoc::thanhToan(int viTri, string& loi) {
    if (dsHoaDon[viTri] == NULL) {
        loi = "Khach hang chua co hoa don. Hay tinh hoa don truoc.";
        return false;
    }

    if (dsHoaDon[viTri]->isDaThanhToan()) {
        loi = "Hoa don nay da duoc thanh toan roi.";
        return false;
    }

    dsHoaDon[viTri]->thanhToan();

    return true;
}

// ============================================================
// GHI HOA DON RA FILE
// ============================================================

bool QuanLyNuoc::ghiHoaDonRaFile(const string& duongDan) const {
    ofstream file(duongDan.c_str());

    if (!file)
        return false;

    for (int i = 0; i < soKhach; i++) {
        if (dsHoaDon[i] != NULL)
            file << *dsHoaDon[i];
    }

    return true;
}
