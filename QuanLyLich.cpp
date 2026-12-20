#include <iostream>
#include "QuanLyLich.h"
#include "PhongHoc.h"
#include "LopHocPhan.h"

using namespace std;

// Ham khoi tao
QuanLyLich::QuanLyLich() {
    soPhong = 0;
}

// Them phong hoc
void QuanLyLich::themPhong(PhongHoc* p) {
    if (p == NULL) {
        cout << "Phong hoc khong hop le!\n";
        return;
    }

    if (soPhong >= MAX_PHONG) {
        cout << "Danh sach phong hoc da day!\n";
        return;
    }

    dsPhong[soPhong] = p;
    soPhong++;
}

// Hien thi danh sach phong
void QuanLyLich::hienThiDanhSachPhong() const {
    if (soPhong == 0) {
        cout << "Danh sach phong hoc dang rong!\n";
        return;
    }

    for (int i = 0; i < soPhong; i++) {
        cout << "\nPhong hoc thu " << i + 1 << endl;
        cout << "Ma phong: " << dsPhong[i]->getMaPhong() << endl;
        cout << "Loai phong: " << dsPhong[i]->loaiPhong() << endl;
        cout << "Suc chua: " << dsPhong[i]->sucChua() << endl;
        cout << "----------------------\n";
    }
}

// In mot dong thong tin cua lop hoc phan
void QuanLyLich::inMotLop(const LopHocPhan* lop) const {
    const TietHoc& tiet = lop->getTietHoc();

    cout << lop->getMaLop() << " | "
         << lop->getTenHocPhan() << " | "
         << tiet.getNgayHoc() << " | "
         << "Tiet " << tiet.getTietBatDau() << "-" << tiet.getTietKetThuc() << " | "
         << "GV: " << lop->getGiangVien().getHoTen() << " | ";

    if (lop->getMaPhong().empty()) {
        cout << "Chua xep phong" << endl;
    }
    else {
        cout << "Phong " << lop->getMaPhong() << endl;
    }
}

// In lich hoc cua mot phong
void QuanLyLich::inLichTheoPhong(const vector<LopHocPhan*>& dsLop,
                                 const string& maPhong) const {
    bool timThay = false;

    cout << "\n===== LICH HOC PHONG " << maPhong << " =====\n";

    for (int i = 0; i < dsLop.size(); i++) {
        if (dsLop[i]->getMaPhong() == maPhong) {
            inMotLop(dsLop[i]);
            timThay = true;
        }
    }

    if (!timThay) {
        cout << "Phong nay chua co lop nao!\n";
    }
}

// In lich hoc trong mot ngay
void QuanLyLich::inLichTheoNgay(const vector<LopHocPhan*>& dsLop,
                                const string& ngay) const {
    bool timThay = false;

    cout << "\n===== LICH HOC " << ngay << " =====\n";

    for (int i = 0; i < dsLop.size(); i++) {
        if (dsLop[i]->getTietHoc().getNgayHoc() == ngay) {
            inMotLop(dsLop[i]);
            timThay = true;
        }
    }

    if (!timThay) {
        cout << "Khong co lop nao hoc ngay nay!\n";
    }
}

// In cac lop chua xep duoc phong
void QuanLyLich::inLopChuaXep(const vector<LopHocPhan*>& dsLop) const {
    bool coLop = false;

    cout << "\n===== LOP CHUA XEP DUOC PHONG =====\n";

    for (int i = 0; i < dsLop.size(); i++) {
        if (dsLop[i]->getMaPhong().empty()) {
            inMotLop(dsLop[i]);
            coLop = true;
        }
    }

    if (!coLop) {
        cout << "Tat ca cac lop da duoc xep phong!\n";
    }
}

// Kiem tra giang vien bi trung lich day
void QuanLyLich::kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const {
    bool biTrung = false;

    for (int i = 0; i < dsLop.size(); i++) {
        for (int j = i + 1; j < dsLop.size(); j++) {
            bool cungGV = dsLop[i]->getGiangVien().getMaGV()
                       == dsLop[j]->getGiangVien().getMaGV();

            bool trungGio = dsLop[i]->getTietHoc().trungTiet(dsLop[j]->getTietHoc());

            if (cungGV && trungGio) {
                cout << "Giang vien " << dsLop[i]->getGiangVien().getHoTen()
                     << " bi trung lich: lop " << dsLop[i]->getMaLop()
                     << " va lop " << dsLop[j]->getMaLop() << endl;
                biTrung = true;
            }
        }
    }

    if (!biTrung) {
        cout << "Khong co giang vien nao bi trung lich!\n";
    }
}
