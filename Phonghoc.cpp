#include "PhongHoc.h"

// Ham khoi tao
PhongHoc::PhongHoc(string ma, int sucChua) {
    maPhong = ma;
    soCho = sucChua;
}

// Lay ma phong
string PhongHoc::getMaPhong() const {
    return maPhong;
}

// Lay suc chua
int PhongHoc::sucChua() const {
    return soCho;
}

// Hien thi thong tin phong
void PhongHoc::hienThi() const {
    cout << "Ma phong: " << maPhong << endl;
    cout << "Suc chua: " << soCho << endl;
}
