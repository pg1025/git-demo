#include "GiangVien.h"

// Ham khoi tao
GiangVien::GiangVien(string ma, string ten) {
    maGV = ma;
    hoTen = ten;
}

// Lay ma giang vien
string GiangVien::getMaGV() const {
    return maGV;
}

// Lay ho ten giang vien
string GiangVien::getHoTen() const {
    return hoTen;
}

// Cap nhat ma giang vien
void GiangVien::setMaGV(string ma) {
    maGV = ma;
}

// Cap nhat ho ten giang vien
void GiangVien::setHoTen(string ten) {
    hoTen = ten;
}

// Hien thi thong tin giang vien
void GiangVien::hienThi() const {
    cout << "Ma giang vien: " << maGV << endl;
    cout << "Ho ten: " << hoTen << endl;
}
