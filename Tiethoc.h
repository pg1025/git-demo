#ifndef TIETHOC_H
#define TIETHOC_H

#include <iostream>
#include <string>
using namespace std;

class TietHoc {
private:
    string ngayHoc;
    int tietBatDau;
    int tietKetThuc;

public:
    // Ham khoi tao
    TietHoc(string ngay = "", int batDau = 1, int ketThuc = 1);

    // Cac ham lay thong tin
    string getNgayHoc() const;
    int getTietBatDau() const;
    int getTietKetThuc() const;
	
	// Ham nhap va hien thi
	void nhap();
	void hienThi() const;
		
    // Nap chong toan tu
    int operator-(const TietHoc& other) const;
    bool operator<(const TietHoc& other) const;

    // Kiem tra hai tiet hoc co trung nhau khong
    bool trungTiet(const TietHoc& other) const;
};

#endif
