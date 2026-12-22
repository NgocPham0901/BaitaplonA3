
#include <iostream>
#include <cstdlib>
#include <sstream>
#include "../include/NhapLieu.h"

using namespace std;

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
