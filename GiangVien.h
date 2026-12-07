#ifndef GIANGVIEN_H
#define GIANGVIEN_H

#include <iostream>
#include <string>
using namespace std;

class GiangVien {
private:
    string maGV;
    string hoTen;

public:
    // Ham khoi tao
    GiangVien(string ma = "", string ten = "");

    // Cac ham lay thong tin
    string getMaGV() const;
    string getHoTen() const;

    // Ham cap nhat thong tin
    void setMaGV(string ma);
    void setHoTen(string ten);

    // Ham xuat thong tin
    void hienThi() const;
};

#endif
