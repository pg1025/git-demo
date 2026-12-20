#ifndef QUANLYLICH_H
#define QUANLYLICH_H

#include <vector>
#include <string>
using namespace std;

class PhongHoc;
class LopHocPhan;

const int MAX_PHONG = 50;

class QuanLyLich {
private:
    PhongHoc* dsPhong[MAX_PHONG];
    int soPhong;

    // In mot dong thong tin cua lop hoc phan
    void inMotLop(const LopHocPhan* lop) const;

public:
    QuanLyLich();

    void themPhong(PhongHoc* p);

    void hienThiDanhSachPhong() const;

    // In lich hoc cua mot phong
    void inLichTheoPhong(const vector<LopHocPhan*>& dsLop, const string& maPhong) const;

    // In lich hoc trong mot ngay
    void inLichTheoNgay(const vector<LopHocPhan*>& dsLop, const string& ngay) const;

    // In cac lop chua xep duoc phong
    void inLopChuaXep(const vector<LopHocPhan*>& dsLop) const;

    // Kiem tra giang vien bi trung lich day
    void kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const;
};

#endif
