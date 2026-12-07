#include "TietHoc.h"

// Ham khoi tao
TietHoc::TietHoc(string ngay, int batDau, int ketThuc) {
    ngayHoc = ngay;
    tietBatDau = batDau;
    tietKetThuc = ketThuc;
}
// Nap chong toan tu -
int TietHoc::operator-(const TietHoc& other) const {
    if (ngayHoc != other.ngayHoc) {
        return -1;
    }

    return tietBatDau - other.tietBatDau;
}
// Lay ngay hoc
string TietHoc::getNgayHoc() const {
    return ngayHoc;
}

// Lay tiet bat dau
int TietHoc::getTietBatDau() const {
    return tietBatDau;
}

// Lay tiet ket thuc
int TietHoc::getTietKetThuc() const {
    return tietKetThuc;
}

bool TietHoc::operator<(const TietHoc& other) const {
    if (ngayHoc != other.ngayHoc)
        return ngayHoc < other.ngayHoc;

    return tietBatDau < other.tietBatDau;
}

// Kiem tra hai tiet hoc co trung nhau khong
bool TietHoc::trungTiet(const TietHoc& other) const {
    if (ngayHoc != other.ngayHoc)
        return false;

    return !(tietKetThuc < other.tietBatDau ||
             other.tietKetThuc < tietBatDau);
}
// Nhap thong tin tiet hoc
void TietHoc::nhap() {
    cout << "Nhap ngay hoc: ";
    cin >> ws;
    getline(cin, ngayHoc);

    do {
        cout << "Nhap tiet bat dau: ";
        cin >> tietBatDau;

        cout << "Nhap tiet ket thuc: ";
        cin >> tietKetThuc;

        if (tietBatDau < 1 || tietKetThuc < tietBatDau) {
            cout << "Tiet hoc khong hop le! Nhap lai." << endl;
        }

    } while (tietBatDau < 1 || tietKetThuc < tietBatDau);
}

// Hien thi thong tin tiet hoc
void TietHoc::hienThi() const {
    cout << "Ngay hoc: " << ngayHoc << endl;
    cout << "Tiet bat dau: " << tietBatDau << endl;
    cout << "Tiet ket thuc: " << tietKetThuc << endl;
}
