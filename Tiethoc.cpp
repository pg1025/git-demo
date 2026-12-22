#include "TietHoc.h"
#include <limits>
#include <cctype>
#include <cstdlib>
#include <sstream>
// Bo khoang trang va doi ve chu thuong de so sanh ngay hoc
string chuyenChuThuong(string s) {
    string kq;
    for (int i = 0; i < (int)s.length(); i++) {
        unsigned char c = s[i];
        if (!isspace(c)) kq += (char)tolower(c);
    }
    return kq;
}

TietHoc::TietHoc(string ngay, int batDau, int ketThuc) {
    ngayHoc = ngay;
    tietBatDau = batDau;
    tietKetThuc = ketThuc;
}

int TietHoc::operator-(const TietHoc& other) const {
    if (chuyenChuThuong(ngayHoc) != chuyenChuThuong(other.ngayHoc))
        return -999;

    return tietBatDau - other.tietBatDau;
}
string TietHoc::getNgayHoc() const {
    return ngayHoc;
}

int TietHoc::getTietBatDau() const {
    return tietBatDau;
}

int TietHoc::getTietKetThuc() const {
    return tietKetThuc;
}

bool TietHoc::operator<(const TietHoc& other) const {
    if (chuyenChuThuong(ngayHoc) != chuyenChuThuong(other.ngayHoc))
        return chuyenChuThuong(ngayHoc) < chuyenChuThuong(other.ngayHoc);

    if (tietBatDau != other.tietBatDau)
        return tietBatDau < other.tietBatDau;

    return tietKetThuc < other.tietKetThuc;
}
bool TietHoc::operator==(const TietHoc& other) const {
    return chuyenChuThuong(ngayHoc) == chuyenChuThuong(other.ngayHoc) &&
           tietBatDau == other.tietBatDau &&
           tietKetThuc == other.tietKetThuc;
}

// Chi kiem tra hai khoang tiet co giao nhau hay khong.
// Khong tu dong cam hai tiet hoc trung thoi gian.

bool TietHoc::trungTiet(const TietHoc& other) const {
    if (chuyenChuThuong(ngayHoc) != chuyenChuThuong(other.ngayHoc))
        return false;

    return !(tietKetThuc < other.tietBatDau ||
             other.tietKetThuc < tietBatDau);
}
// Doc mot dong khong rong
static string docDong(const string& nhac) {
    string s;
    while (true) {
        cout << nhac;
        if (!getline(cin, s)) exit(0);
        if (s.find_first_not_of(" \t\r") != string::npos) return s;
        cout << "Khong duoc de trong!\n";
    }
}

void TietHoc::nhap() {
    ngayHoc = docDong("Nhap ngay hoc (VD: Thu 2): ");

    while (true) {
        stringstream a(docDong("Nhap tiet bat dau: "));
        stringstream b(docDong("Nhap tiet ket thuc: "));
        string du;

        if (a >> tietBatDau && !(a >> du) && b >> tietKetThuc && !(b >> du) &&
            tietBatDau >= 1 && tietKetThuc >= tietBatDau) {
            break;
        }
        cout << "Tiet hoc khong hop le! Nhap lai.\n";
    }
}

void TietHoc::hienThi() const {
    cout << "Ngay hoc: " << ngayHoc
         << " | Tiet " << tietBatDau
         << "-" << tietKetThuc << endl;
}
