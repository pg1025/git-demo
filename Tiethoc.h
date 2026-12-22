#ifndef TIETHOC_H
#define TIETHOC_H
#include <iostream>
#include <string>
using namespace std;

// Chuan hoa chuoi ngay hoc
string chuyenChuThuong(string s);

class TietHoc {
private:
    string ngayHoc;
    int tietBatDau;
    int tietKetThuc;

public:
    TietHoc(string ngay = "", int batDau = 1, int ketThuc = 1);

    string getNgayHoc() const;
    int getTietBatDau() const;
    int getTietKetThuc() const;

    void nhap();
    void hienThi() const;

    int operator-(const TietHoc& other) const;
    bool operator<(const TietHoc& other) const;
    bool operator==(const TietHoc& other) const;
    bool trungTiet(const TietHoc& other) const;
};

#endif

