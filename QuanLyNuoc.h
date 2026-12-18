
#include "Menu.h"
#include <charconv>
#include <optional>
#include <stdexcept>
#include <string>

namespace {
struct HetNhap {};
std::string docDong(std::istream& in, std::ostream& out, const char* loiNhac) {
    out << loiNhac << std::flush;
    std::string s;
    if (!std::getline(in,s)) throw HetNhap{};
    auto a=s.find_first_not_of(" \t\r\n");
    if (a==std::string::npos) return "";
    return s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);
}
int docSo(std::istream& in,std::ostream& out,const char* prompt,int min,int max) {
    while(true) {
        auto s=docDong(in,out,prompt);
        int v=0;
        auto r=std::from_chars(s.data(),s.data()+s.size(),v);
        if (s.empty() || r.ec!=std::errc{} || r.ptr!=s.data()+s.size())
            out << "Loi: can nhap so nguyen.\n";
        else if (v<min || v>max) out << "Loi: so ngoai pham vi.\n";
        else return v;
    }
}
std::string docMa(std::istream& in,std::ostream& out) {
    while(true) {
        auto s=docDong(in,out,"Ma khach hang: ");
        if(!s.empty()) return s;
        out << "Loi: ma khong duoc rong.\n";
    }
}
void nhap(QuanLyNuoc& q,std::istream& in,std::ostream& out) {
    auto ma=docMa(in,out);
    int moi=docSo(in,out,"Chi so moi: ",0,ChinhSach::GIOI_HAN_CHI_SO);
    q.nhapChiSo(ma,moi); out<<"Cap nhat thanh cong.\n";
}
void mot(QuanLyNuoc& q,std::istream& in,std::ostream& out) {
    q.tinhHoaDon(docMa(in,out)).in(out);
}
void tatCa(QuanLyNuoc& q,std::ostream& out) { q.tinhTatCa(out); }
void doiGia(QuanLyNuoc& q,std::istream& in,std::ostream& out) {
    auto ma=docMa(in,out);
    int chon=docSo(in,out,"1. Bac thang | 2. Mot gia | 3. Mua kho: ",1,3);
    q.doiBieuGia(ma,chon==1?"BT":chon==2?"MG":"MK");
    out<<"Doi bieu gia thanh cong cho ky chua lap hoa don.\n";
}
void tra(QuanLyNuoc& q,std::istream& in,std::ostream& out) {
    int id=docSo(in,out,"So hoa don: ",1,2147483647);
    q.thanhToan(id);out<<"Thanh toan thanh cong.\n";
}
}
void chayMenu(QuanLyNuoc& q,std::istream& in,std::ostream& out) {
    try {
        while (true) {
            out << "\n====== QUAN LY HOA DON NUOC ======\n"
                << "1. Nhap chi so dong ho ky moi\n2. Tinh va in hoa don mot khach\n"
                << "3. Tinh hoa don toan bo\n4. Doi bieu gia\n5. Danh sach ho no\n"
                << "6. Thong ke tong thu\n7. Thanh toan hoa don\n"
                << "8. Danh sach khach hang\n9. Lich su hoa don\n0. Thoat\n";
            int c=docSo(in,out,"Lua chon: ",0,9);
            if (!c) { out<<"Tam biet!\n"; return; }
            try {
                switch(c) {
                    case 1: nhap(q,in,out); break;
                    case 2: mot(q,in,out); break;
                    case 3: tatCa(q,out); break;
                    case 4: doiGia(q,in,out); break;
                    case 5: q.inDanhSachNo(out); break;
                    case 6: q.inThongKe(out); break;
                    case 7: tra(q,in,out); break;
                    case 8: q.inKhachHang(out); break;
                    case 9: q.inHoaDon(out); break;
                }
            } catch(const std::exception& e) { out<<"Loi: "<<e.what()<<"\n"; }
        }
    } catch(const HetNhap&) { out<<"\nKet thuc du lieu nhap. Tam biet!\n"; }
