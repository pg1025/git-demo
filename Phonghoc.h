#ifndef PHONGHOC_H
#define PHONGHOC_H

#include <iostream>
#include <string>
using namespace std;

class LopHocPhan;
class PhongLyThuyet;
class PhongHoc {
protected:
    string maPhong;
    int soCho;

public:
    PhongHoc(string ma = "", int sucChua = 0);

    string getMaPhong() const;

    virtual int sucChua() const;

    virtual bool phuHopVoi(const LopHocPhan& lop) const = 0;

    virtual void hienThi() const;

    virtual ~PhongHoc() {}
};

#endif
